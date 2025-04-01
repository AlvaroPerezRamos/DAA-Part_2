/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file main.cc
 * @brief Implementación de la función principal del programa
 * @version 1.3
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */
// main.cpp
#include <iomanip>
#include <iostream>
#include <chrono>
#include <cmath>
#include <stdexcept>

#include "../includes/collectionRouteBuilder.h"
#include "../includes/dataVisualizer.h"
#include "../includes/problemReader.h"
#include "../includes/transportRouteBuilder.h"
#include "../includes/vehicle.h"
#include "../includes/summaryReporter.h"

/**
 * @brief Print help message
 */
void print_help(std::ostream& os = std::cout) {
  os
      << "Usage:\n"
      << "  Single file processing: ./program <input_file> [-o <output_file>]\n"
      << "  Batch processing:       ./program --batch <directory> [-o "
         "<output_file>]\n"
      << "  Help:                   ./program --help\n\n"
      << "Options:\n"
      << "  -o | --output FILE   Specify output file for results\n"
      << "  -b | --batch             Process all files in directory\n"
      << "  -h | --help              Show this help message\n";
}

/**
 * @brief Process output stream based on arguments
 */
std::pair<std::ostream*, std::unique_ptr<std::ofstream>> process_output_stream(
    int argc, char* argv[]) {
  std::ostream* output_stream = &std::cout;
  std::unique_ptr<std::ofstream> file_stream;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-o" || arg == "--output") {
      if (i + 1 >= argc) {
        throw std::runtime_error("Error: Missing filename after " + arg);
      }
      file_stream = std::make_unique<std::ofstream>(argv[i + 1]);
      if (!file_stream->is_open()) {
        throw std::runtime_error("Error: Could not open output file: " +
                                 std::string(argv[i + 1]));
      }
      output_stream = file_stream.get();
      break;
    }
  }

  return {output_stream, std::move(file_stream)};
}

/**
 * Print demand report
 * @param zones - Collection zones
 * @param capacity_vehicle - Total capacity of the vehicle
 */
void print_demand_report(const std::vector<CollectionZone>& zones,
                         double capacity_vehicle, 
                         std::ostream& os = std::cout) {
  double summary_demand = 0;
  os << "\n=== Demand Report ===\n";
  os << "Max capacity: " << capacity_vehicle << " kg\n";
  os << "Demand per zone:\n";

  // imprimir de a 4 las zonas
  for (size_t i = 0; i < zones.size(); ++i) {
    if (i< 9 ) {
      os  << "Zone 0" << zones[i].getId() << ": "
                << zones[i].getDemand() << " kg";
    } else {
      os << "Zone " << zones[i].getId() << ": "
                << zones[i].getDemand() << " kg";
    }
    if ((i + 1) % 4 == 0) {
      os << "\n";
    } else {
      os << " | ";
    }
    summary_demand += zones[i].getDemand();
  }
  os << "========================================\n";
  os << "Total demand: " << summary_demand << " kg\n";
  os << "Total number of zones: " << zones.size() << "\n";
  os << "Total number of Subroutes expected: "
            << std::ceil(summary_demand / capacity_vehicle) << "\n";
  os << "========================================\n";
}

/**
 * @brief Extract instance number from filename
 */
int extract_instance_number(const std::string& filename) {
  size_t instance_pos = filename.find("instance");
  if (instance_pos == std::string::npos) return 0;

  size_t dot_pos = filename.find(".", instance_pos);
  if (dot_pos == std::string::npos) return 0;

  std::string number_str =
      filename.substr(instance_pos + 8, dot_pos - (instance_pos + 8));
  try {
    return std::stoi(number_str);
  } catch (...) {
    return 0;
  }
}

/**
 * @brief Main function
 */
int main(int argc, char* argv[]) {
  if (argc < 2 || std::string(argv[1]) == "--help") {
    print_help();
    return 0;
  }

  // Procesar argumentos de salida
  auto [output_stream, file_stream] = process_output_stream(argc, argv);
  std::ostream& os = *output_stream;

  SummaryReporter reporter;
  auto start_time = std::chrono::high_resolution_clock::now();

  try {
    if (std::string(argv[1]) == "--batch" || std::string(argv[1]) == "-b") {
      if (argc < 3) {
        std::cerr << "Error: Please specify directory for batch processing\n";
        print_help();
        return 1;
      }

      std::vector<std::string> filenames;
      auto instances = ProblemReader::read_from_directory(argv[2], filenames);

      for (size_t i = 0; i < instances.size(); ++i) {
        auto instance_start = std::chrono::high_resolution_clock::now();

        const auto& instance = instances[i];
        const auto& filename = filenames[i];

        os << "\n========================================\n";
        os << "\nProcessing file: " << filename << "\n";
        os << "========================================\n";
        print_demand_report(
            instance.CollectionZones(),
            instance.parameters().collection_vehicle.capacity(), os);

        int instance_num = extract_instance_number(filename);
        std::string prefix = "map_data" + std::to_string(instance_num);

        DataVisualizer::generate_map_data(instance, prefix);

        // os << "\nDistance Matrix:\n";
        // os << "========================================\n";
        // instance.print_distance_matrix(os);

        CollectionRouteBuilder route_builder(
            std::make_unique<EuclideanDistanceService>());
        route_builder.build_routes(instance);
        auto routes = route_builder.get_routes();
        route_builder.print_report(instance, os);

        TransportRouteBuilder transport_builder(
            std::make_unique<EuclideanDistanceService>());
        transport_builder.build_routes(instance);
        transport_builder.print_report(instance, os);

        auto instance_end = std::chrono::high_resolution_clock::now();
        double instance_time =
            std::chrono::duration<double>(instance_end - instance_start)
                .count();

        reporter.record_instance(routes, transport_builder.get_routes(),
                                 instance_time);
      }
    } else {
      // Single file processing
      auto instance_start = std::chrono::high_resolution_clock::now();

      std::string filename = argv[1];
      int instance_num = extract_instance_number(filename);
      std::string output_prefix = "map_data" + std::to_string(instance_num);
      
      auto instance = ProblemReader::read_from_file(filename);
      // print_demand_report(instance.CollectionZones(),
      //                     instance.parameters().collection_vehicle.capacity());
      os << "\nProcessing file: " << filename;

      os << "\n";

      DataVisualizer::generate_map_data(instance, output_prefix);

      // os << "\nDistance Matrix:\n";
      // os << "========================================\n";
      // instance.print_distance_matrix(os);

      CollectionRouteBuilder route_builder(
          std::make_unique<EuclideanDistanceService>());
      route_builder.build_routes(instance);
      auto routes = route_builder.get_routes();
      route_builder.print_report(instance, os);

      TransportRouteBuilder transport_builder(
          std::make_unique<EuclideanDistanceService>());
      transport_builder.build_routes(instance);
      auto transport_routes = transport_builder.get_routes();
      transport_builder.print_report(instance, os);

      auto instance_end = std::chrono::high_resolution_clock::now();
      double instance_time =
          std::chrono::duration<double>(instance_end - instance_start).count();

      reporter.record_instance(routes, transport_builder.get_routes(),
                               instance_time);
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  auto end_time = std::chrono::high_resolution_clock::now();
  double total_time =
      std::chrono::duration<double>(end_time - start_time).count();

  os << "\nTiempo total de ejecución: " << total_time << " segundos\n";
  reporter.generate_summary_report(os);

  return 0;
}
