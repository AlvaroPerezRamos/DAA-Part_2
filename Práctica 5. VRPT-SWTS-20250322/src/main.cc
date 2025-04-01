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

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <chrono>

#include "../includes/collectionRouteBuilder.h"
#include "../includes/dataVisualizer.h"
#include "../includes/problemReader.h"
#include "../includes/transportRouteBuilder.h"
#include "../includes/vehicle.h"
#include "../includes/summaryReporter.h"

/**
 * @brief Convert minutes to "Xh Ymin" format
 * @param minutes - Total time in minutes
 * @return std::string - Formatted time string
 */
std::string format_time(double minutes) {
  int hours = static_cast<int>(minutes) / 60;
  int mins = static_cast<int>(minutes) % 60;
  return std::to_string(hours) + "h " + std::to_string(mins) + "min";
}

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
 * @brief Print the route report
 * @param routes - Vector of routes
 * @param instance - Problem instance
 */
void print_route_report(
    const std::vector<CollectionRouteBuilder::Route>& routes,
    const ProblemInstance& instance) {
  const auto& zones = instance.CollectionZones();
  const auto& params = instance.parameters();

  std::cout << "\n=== Collection Vehicle Routes Report ===\n\n";
  std::cout << "Configuration:\n";
  std::cout << "  Zones: " << zones.size() << "\n";
  std::cout << "  Collection Vehicles: " << params.max_vehicles << "\n";
  std::cout << "  Vehicle Capacity: " << params.collection_vehicle.capacity()
            << " units\n";
  std::cout << "  Max Route Duration: "
            << params.collection_vehicle.maxDuration() / 60.0 << " hours\n";
  std::cout << "  Vehicle Speed: " << params.collection_vehicle.speed()
            << " km/h\n\n";

  std::cout << std::setw(6) << "Route" << std::setw(10) << "Zones"
            << std::setw(12) << "Distance" << std::setw(10) << "Time"
            << std::setw(12) << "Demand" << std::setw(12) << "Subroutes"
            << "  Path\n";
  std::cout << std::string(70, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    std::cout << std::setw(6) << i + 1 << std::setw(10)
              << route.path.size() - 2 -
                     route.subroutes  // exclude depot and SWTS
              << std::setw(12) << std::fixed << std::setprecision(2)
              << route.total_distance << std::setw(10)
              << format_time(route.total_time) << std::setw(12)
              << std::setprecision(0) << route.total_demand << std::setw(12)
              << route.subroutes << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        std::cout << "D ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        std::cout << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        std::cout << stop + 1 << " ";  // +1 to match input file numbering
    }
    std::cout << "\n";
  }

  // Calculate summary statistics
  double total_distance = 0.0;
  double total_demand = 0.0;
  double total_time = 0.0;
  int total_subroutes = 0;

  for (const auto& route : routes) {
    total_distance += route.total_distance;
    total_demand += route.total_demand;
    total_time += route.total_time;
    total_subroutes += route.subroutes;
  }

  std::cout << "\nSummary:\n";
  std::cout << "  Total routes: " << routes.size() << "\n";
  std::cout << "  Total distance: " << total_distance << " km\n";
  std::cout << "  Total demand collected: " << total_demand << " units\n";
  std::cout << "  Total time: " << format_time(total_time) << "\n";
  std::cout << "  Total subroutes: " << total_subroutes << "\n";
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
  std::cout << "Max capacity: " << capacity_vehicle << " units\n";
  std::cout << "Demand per zone:\n";

  for (const auto& zone : zones) {
    std::cout << "Zone " << zone.getId() << ": " << zone.getDemand()
              << " units\n";
    summary_demand += zone.getDemand();
  }
  std::cout << "========================================\n";
  std::cout << "Total demand: " << summary_demand << " units\n";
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

void print_transport_report(
    const std::vector<TransportRouteBuilder::TransportRoute>& routes,
    const ProblemInstance& instance) {
  const auto& params = instance.parameters();

  std::cout << "\n=== Transport Vehicle Routes Report ===\n\n";
  std::cout << "Configuration:\n";
  std::cout << "  Transport Vehicles: " << params.max_vehicles << "\n";
  std::cout << "  Vehicle Capacity: " << params.transport_vehicle.capacity()
            << " units\n";
  std::cout << "  Max Route Duration: "
            << params.transport_vehicle.maxDuration() / 60.0 << " hours\n";
  std::cout << "  Vehicle Speed: " << params.transport_vehicle.speed()
            << " km/h\n\n";

  std::cout << std::setw(6) << "Route" << std::setw(10) << "SWTS Visits"
            << std::setw(12) << "Distance" << std::setw(10) << "Time"
            << std::setw(12) << "Waste" << "  Path\n";
  std::cout << std::string(60, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    int swts_visits =
        std::count_if(route.path.begin(), route.path.end(), [](int stop) {
          return stop <= -2;
        });  // Modificado para contar todas las SWTS

    std::cout << std::setw(6) << i + 1 << std::setw(10) << swts_visits
              << std::setw(12) << std::fixed << std::setprecision(2)
              << route.total_distance << std::setw(10)
              << format_time(route.total_time) << std::setw(12)
              << std::setprecision(0) << route.total_waste << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        std::cout << "L ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        std::cout << "T" << (-stop - 1) << " ";
    }
    std::cout << "\n";
  }

  // Calculate summary statistics
  double total_distance = 0.0;
  double total_waste = 0.0;
  double total_time = 0.0;
  int total_swts_visits = 0;

  for (const auto& route : routes) {
    total_distance += route.total_distance;
    total_waste += route.total_waste;
    total_time += route.total_time;
    total_swts_visits +=
        std::count_if(route.path.begin(), route.path.end(),
                      [](int stop) { return stop == -2 || stop == -3; });
  }

  std::cout << "\nSummary:\n";
  std::cout << "  Total routes: " << routes.size() << "\n";
  std::cout << "  Total distance: " << total_distance << " km\n";
  std::cout << "  Total waste transported: " << total_waste << " units\n";
  std::cout << "  Total time: " << format_time(total_time) << "\n";
  std::cout << "  Total SWTS visits: " << total_swts_visits << "\n";
}

/**
 * @brief Main function
 */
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
        // print_demand_report(
        //     instance.CollectionZones(),
        //     instance.parameters().collection_vehicle.capacity());

        int instance_num = extract_instance_number(filename);
        std::string prefix = "map_data" + std::to_string(instance_num);

        DataVisualizer::generate_map_data(instance, prefix);

        // std::cout << "\nDistance Matrix:\n";
        // std::cout << "========================================\n";
        // instance.print_distance_matrix();

        auto routes = CollectionRouteBuilder::build_routes(instance);
        print_route_report(routes, instance);

        auto transport_routes =
            TransportRouteBuilder::construct_transport_routes(routes,
                                                              instances[i]);
        print_transport_report(transport_routes, instances[i]);

        auto instance_end = std::chrono::high_resolution_clock::now();
        double instance_time =
            std::chrono::duration<double>(instance_end - instance_start)
                .count();

        reporter.record_instance(routes, transport_routes,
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

      auto routes = CollectionRouteBuilder::build_routes(instance);
      print_route_report(routes, instance);

      auto transport_routes =
          TransportRouteBuilder::construct_transport_routes(routes, instance);
      print_transport_report(transport_routes, instance);

      auto instance_end = std::chrono::high_resolution_clock::now();
      double instance_time =
          std::chrono::duration<double>(instance_end - instance_start).count();

      reporter.record_instance(routes, transport_routes,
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
