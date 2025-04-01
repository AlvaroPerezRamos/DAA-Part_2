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
void print_help() {
  std::cout
      << "Usage:\n"
      << "  Single file processing: ./program <input_file> [-o output_prefix]\n"
      << "  Batch processing:       ./program --batch <directory>\n"
      << "  Help:                   ./program --help\n\n"
      << "Options:\n"
      << "  -o output_prefix  Specify prefix for output files\n"
      << "  --batch           Process all files in directory\n"
      << "  --help            Show this help message\n";
}

/**
 * Print demand report
 * @param zones - Collection zones
 * @param capacity_vehicle - Total capacity of the vehicle
 */
void print_demand_report(const std::vector<CollectionZone>& zones,
                         double capacity_vehicle) {
  double summary_demand = 0;
  std::cout << "\n=== Demand Report ===\n";
  std::cout << "Max capacity: " << capacity_vehicle << " kg\n";
  std::cout << "Demand per zone:\n";

  // imprimir de a 4 las zonas
  for (size_t i = 0; i < zones.size(); ++i) {
    if (i< 9 ) {
      std::cout  << "Zone 0" << zones[i].getId() << ": "
                << zones[i].getDemand() << " kg";
    } else {
      std::cout << "Zone " << zones[i].getId() << ": "
                << zones[i].getDemand() << " kg";
    }
    if ((i + 1) % 4 == 0) {
      std::cout << "\n";
    } else {
      std::cout << " | ";
    }
    summary_demand += zones[i].getDemand();
  }
  std::cout << "========================================\n";
  std::cout << "Total demand: " << summary_demand << " kg\n";
  std::cout << "Total number of zones: " << zones.size() << "\n";
  std::cout << "Total number of Subroutes expected: "
            << std::ceil(summary_demand / capacity_vehicle) << "\n";
  std::cout << "========================================\n";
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

  SummaryReporter reporter;
  auto start_time = std::chrono::high_resolution_clock::now();

  try {
    if (std::string(argv[1]) == "--batch" || std::string(argv[1]) == "-b") {
      if (argc < 3) {
        std::cerr << "Error: Please specify directory for batch processing\n";
        return 1;
      }

      std::vector<std::string> filenames;
      auto instances = ProblemReader::read_from_directory(argv[2], filenames);

      for (size_t i = 0; i < instances.size(); ++i) {
        auto instance_start = std::chrono::high_resolution_clock::now();

        const auto& instance = instances[i];
        const auto& filename = filenames[i];

        std::cout << "\n========================================\n";
        std::cout << "\nProcessing file: " << filename << "\n";
        std::cout << "========================================\n";
        print_demand_report(
            instance.CollectionZones(),
            instance.parameters().collection_vehicle.capacity());

        int instance_num = extract_instance_number(filename);
        std::string prefix = "map_data" + std::to_string(instance_num);

        DataVisualizer::generate_map_data(instance, prefix);

        // std::cout << "\nDistance Matrix:\n";
        // std::cout << "========================================\n";
        // instance.print_distance_matrix();

        CollectionRouteBuilder route_builder(
            std::make_unique<EuclideanDistanceService>());
        route_builder.build_routes(instance);
        auto routes = route_builder.get_routes();
        route_builder.print_report(instance);

        TransportRouteBuilder transport_builder(
            std::make_unique<EuclideanDistanceService>());
        transport_builder.build_routes(instance);
        transport_builder.print_report(instance);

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
      std::string output_prefix;

      if (argc > 3 && std::string(argv[2]) == "-o") {
        output_prefix = argv[3];
      } else {
        output_prefix = "map_data" + std::to_string(instance_num);
      }
      auto instance = ProblemReader::read_from_file(filename);
      // print_demand_report(instance.CollectionZones(),
      //                     instance.parameters().collection_vehicle.capacity());
      std::cout << "\nProcessing file: " << filename;

      std::cout << "\n";

      DataVisualizer::generate_map_data(instance, output_prefix);

      // std::cout << "\nDistance Matrix:\n";
      // std::cout << "========================================\n";
      // instance.print_distance_matrix();

      CollectionRouteBuilder route_builder(
          std::make_unique<EuclideanDistanceService>());
      route_builder.build_routes(instance);
      auto routes = route_builder.get_routes();
      route_builder.print_report(instance);

      TransportRouteBuilder transport_builder(
          std::make_unique<EuclideanDistanceService>());
      transport_builder.build_routes(instance);
      auto transport_routes = transport_builder.get_routes();
      transport_builder.print_report(instance);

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

  std::cout << "\nTiempo total de ejecución: " << total_time << " segundos\n";
  reporter.generate_summary_report();

  return 0;
}
