/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file mainFunctions.cc
 * @brief Implementation of main functions for the VRPT-SWTS problem
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */
#include "../includes/mainFunctions.h"

/**
 * @brief Print help message
 */
void print_help(std::ostream& os) {
  os << "Usage:\n"
     << "  Single file processing: ./program -s <input_file> [options]\n"
     << "  Batch processing:       ./program --batch <directory> [options]\n\n"
     << "  Help:                   ./program --help\n"
     << "Options:\n"
     << "  -b | --batch             Process all files in directory\n"
     << " -s | --single            Process a single file\n"
     << "  -h | --help              Show this help message\n"
     << "  Optional arguments:\n"
     << "    -o | --output FILE   Specify output file for results\n"
     << "    -i | --information  Show detailed information during processing\n"
     << "  No implementado aun: \n"
     << "    -l | --limit <int>  Limit the number of iterations for GRASP\n"
     << "    -r | --random <int> Number of zones to randomly select for "
        "GRASP\n";
}

/**
 * @brief Process output stream based on arguments
 */
coutOrFile process_output_stream(int argc, char* argv[]) {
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
                         double capacity_vehicle, std::ostream& os) {
  double summary_demand = 0;
  os << "\n=== Demand Report ===\n";
  os << "Max capacity: " << capacity_vehicle << " kg\n";
  os << "Demand per zone:\n";

  // imprimir de a 4 las zonas
  for (size_t i = 0; i < zones.size(); ++i) {
    if (i < 9) {
      os << "Zone 0" << zones[i].getId() << ": " << zones[i].getDemand()
         << " kg";
    } else {
      os << "Zone " << zones[i].getId() << ": " << zones[i].getDemand()
         << " kg";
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

GraspResult execute_grasp(const ProblemInstance& instance, std::ostream& os,
                          bool information, bool use_greedy) {
  GraspResult best_result;
  best_result.best_routes.clear();
  best_result.best_distance = std::numeric_limits<double>::max();
  best_result.best_time = std::numeric_limits<double>::max();

  os << "\n=== " << (use_greedy ? "Greedy" : "GRASP") << " Routes Report ===\n";

  int iterations = use_greedy ? 1 : DEFAULT_GRASP_ITERATIONS;
  int lrc_size = use_greedy ? 1 : DEFAULT_LRC_SIZE;
  int randomness = use_greedy ? 0 : 1;

  // Vector para almacenar las líneas de la tabla
  std::vector<std::string> table_lines;

  // Cabecera de la tabla (solo para GRASP)
  if (!use_greedy) {
    table_lines.push_back("\nIteration Summary Table:");
    table_lines.push_back(
        "+-----------+------------+--------------+-------------------+---------"
        "-----+");
    table_lines.push_back(
        "| Iteration | Num Trucks | Num Subroutes| Total Time        | Total "
        "Demand |");
    table_lines.push_back(
        "+-----------+------------+--------------+-------------------+---------"
        "-----+");
  }

  for (int i = 0; i < iterations; ++i) {
    GraspConstructor grasp_builder(std::make_unique<EuclideanDistanceService>(),
                                   lrc_size, randomness);
    grasp_builder.build_routes(instance);
    auto current_routes = grasp_builder.get_routes();

    double current_distance = 0.0;
    double current_time = 0.0;
    int total_subroutes = 0;
    double total_demand = 0.0;

    for (const auto& route : current_routes) {
      current_distance += route.total_distance;
      current_time += route.total_time;
      total_subroutes += route.subroutes;
      total_demand += route.total_demand;
    }

    if (current_distance < best_result.best_distance &&
        current_time < best_result.best_time) {
      best_result.best_distance = current_distance;
      best_result.best_time = current_time;
      best_result.best_routes = current_routes;
      best_result.best_time_str =
          grasp_builder.get_time_string(best_result.best_time);
    }

    // Guardar línea de la tabla para esta iteración (solo GRASP)
    if (!use_greedy) {
      std::ostringstream line;
      line << "| " << std::setw(9) << i + 1 << " | " << std::setw(10)
           << current_routes.size() << " | " << std::setw(12) << total_subroutes
           << " | " << std::setw(17)
           << grasp_builder.get_time_string(current_time) << " | "
           << std::setw(12) << total_demand << " |";
      table_lines.push_back(line.str());
    }

    if (information) {
      os << (use_greedy
                 ? "\nGreedy Routes Report: \n"
                 : "\nGRASP Iteration " + std::to_string(i + 1) + ": \n");
      os << "========================================\n";
      grasp_builder.print_report(instance, os);
    } else {
      use_greedy ? grasp_builder.print_statistics(best_result.best_routes, os)
                 : void();
    }
  }

  // Imprimir la tabla completa al final (solo GRASP)
  if (!use_greedy) {
    table_lines.push_back(
        "+-----------+------------+--------------+-------------------+---------"
        "-----+");
    for (const auto& line : table_lines) {
      os << line << "\n";
    }
  }

  return best_result;
}
void process_batch(const std::string& directory, SummaryReporter& reporter,
                   std::ostream& os, bool information) {
  std::vector<std::string> filenames;
  auto instances = ProblemReader::read_from_directory(directory, filenames);

  for (size_t i = 0; i < instances.size(); ++i) {
    auto instance_start = std::chrono::high_resolution_clock::now();

    const auto& instance = instances[i];
    const auto& filename = filenames[i];

    os << "\n========================================\n";
    os << "\nProcessing file: " << filename << "\n";
    os << "========================================\n";

    print_demand_report(instance.CollectionZones(),
                        instance.parameters().collection_vehicle.capacity(),
                        os);

    int instance_num = extract_instance_number(filename);
    std::string prefix = "map_data" + std::to_string(instance_num);
    DataVisualizer::generate_map_data(instance, prefix);

    if (information) {
      // Matriz de distancias
      os << "\n========================================\n";
      os << "Distance Matrix:\n";
      instance.print_distance_matrix(os);
      os << "========================================\n";
    }

    auto greedy_result = execute_grasp(instance, os, information, true);
    TransportRouteBuilder transport_builder(
        std::make_unique<EuclideanDistanceService>());
    transport_builder.build_routes(instance);
    auto transport_routes = transport_builder.get_routes();

    if (information) {
      os << "\n========================================\n";
      os << "Transport Routes Report:\n";
      transport_builder.print_report(instance, os);
    } else {
      os << "\n========================================\n";
      os << "Transport Routes Report:\n";
      transport_builder.print_statistics(transport_routes, os);
    }

    auto best_grasp = execute_grasp(instance, os, information);
    if (best_grasp.best_routes.empty()) {
      throw std::runtime_error("Error: No routes found in GRASP");
    }
    os << "\nBest GRASP Routes Report:\n";
    os << "========================================\n";
    os << "Best GRASP Distance: " << best_grasp.best_distance << "\n";
    os << "Best GRASP Time: " << best_grasp.best_time_str << "\n";
    os << "Best GRASP Routes:\n";
    for (const auto& route : best_grasp.best_routes) {
      os << "Route: ";
      for (int stop : route.path) {
        if (stop == -1)
          os << "D ";
        else if (stop <= -2)
          os << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
        else
          os << stop + 1 << " ";  // +1 to match input file numbering
      }
      os << "\n";
    }

    MultistartSearch local_search(std::make_unique<EuclideanDistanceService>(),
                                  DEFAULT_GRASP_ITERATIONS,
                                  DEFAULT_GRASP_ITERATIONS);
    auto local_search_result = local_search.solve(instance);
    os << "\nLocal Search Result:\n";
    os << "========================================\n";
    os << "Best Local Search Distance: "
       << local_search_result.back().total_distance << "\n";
    os << "Best Local Search Routes:\n";
    for (const auto& route : local_search_result) {
      os << "Route: ";
      for (int stop : route.path) {
        if (stop == -1)
          os << "D ";
        else if (stop <= -2)
          os << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
        else
          os << stop + 1 << " ";  // +1 to match input file numbering
      }
      os << route.total_distance << " km\n";
    }
    os << "========================================\n";
    os << "Local Search Execution Time: "
       << std::floor(local_search_result.back().total_time / 60) << "h "
       << static_cast<int>(local_search_result.back().total_time) % 60
       << " min\n";
    os << "========================================\n";

    auto instance_end = std::chrono::high_resolution_clock::now();
    double instance_time =
        std::chrono::duration<double>(instance_end - instance_start).count();

    reporter.record_instance(greedy_result.best_routes, transport_routes,
                             instance_time);
  }
}

void process_single_file(const std::string& filename, SummaryReporter& reporter,
                         std::ostream& os, bool information) {
  auto instance_start = std::chrono::high_resolution_clock::now();

  int instance_num = extract_instance_number(filename);
  std::string output_prefix = "map_data" + std::to_string(instance_num);

  auto instance = ProblemReader::read_from_file(filename);
  os << "\nProcessing file: " << filename << "\n";

  print_demand_report(instance.CollectionZones(),
                      instance.parameters().collection_vehicle.capacity(), os);

  DataVisualizer::generate_map_data(instance, output_prefix);

  if (information) {
    // Matriz de distancias
    os << "\n========================================\n";
    os << "Distance Matrix:\n";
    instance.print_distance_matrix(os);
    os << "========================================\n";
  }

  auto greedy_result = execute_grasp(instance, os, information, true);

  TransportRouteBuilder transport_builder(
      std::make_unique<EuclideanDistanceService>());
  transport_builder.build_routes(instance);
  auto transport_routes = transport_builder.get_routes();
  if (information) {
    os << "\n========================================\n";
    os << "Transport Routes Report:\n";
    transport_builder.print_report(instance, os);
  } else {
    os << "\n========================================\n";
    os << "Transport Routes Report:\n";
    transport_builder.print_statistics(transport_routes, os);
  }

  auto best_grasp = execute_grasp(instance, os, information);
  if (best_grasp.best_routes.empty()) {
    throw std::runtime_error("Error: No routes found in GRASP");
  }

  os << "\nBest GRASP Routes Report:\n";
  os << "========================================\n";
  os << "Best GRASP Distance: " << best_grasp.best_distance << "\n";
  os << "Best GRASP Time: " << best_grasp.best_time_str << "\n";
  os << "Best GRASP Routes:\n";
  for (const auto& route : best_grasp.best_routes) {
    os << "Route: ";
    for (int stop : route.path) {
      if (stop == -1)
        os << "D ";
      else if (stop <= -2)
        os << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        os << stop + 1 << " ";  // +1 to match input file numbering
    }
    os << "\n";
  }

  MultistartSearch local_search(std::make_unique<EuclideanDistanceService>(),
                                DEFAULT_GRASP_ITERATIONS,
                                DEFAULT_GRASP_ITERATIONS);
  auto local_search_result = local_search.solve(instance);
  os << "\nLocal Search Result:\n";
  os << "========================================\n";
  os << "Best Local Search Distance: "
     << local_search_result.back().total_distance << "\n";
  os << "Best Local Search Routes:\n";
  for (const auto& route : local_search_result) {
    os << "Route: ";
    for (int stop : route.path) {
      if (stop == -1)
        os << "D ";
      else if (stop <= -2)
        os << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        os << stop + 1 << " ";  // +1 to match input file numbering
    }
    os << route.total_distance << " km\n";
  }
  os << "========================================\n";
  os << "Local Search Execution Time: "
     << std::floor(local_search_result.back().total_time / 60) << "h "
     << static_cast<int>(local_search_result.back().total_time) % 60
     << " min\n";
  os << "========================================\n";

  auto instance_end = std::chrono::high_resolution_clock::now();
  double instance_time =
      std::chrono::duration<double>(instance_end - instance_start).count();

  reporter.record_instance(greedy_result.best_routes, transport_routes,
                           instance_time);
}

program_options process_arguments(int argc, char* argv[]) {
  program_options options;

  if (argc < 2) {
    options.help = true;
    throw std::runtime_error("Error: No input file specified");
  }

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--batch" || arg == "-b") {
      options.batch_mode = true;
      if (i + 1 < argc) {
        options.batch_directory = argv[++i];
      } else {
        throw std::runtime_error("Error: Missing directory after " + arg);
      }
    } else if (arg == "--output" || arg == "-o") {
      if (i + 1 < argc) {
        options.output_file = argv[++i];
      } else {
        throw std::runtime_error("Error: Missing filename after " + arg);
      }
    } else if (arg == "--single" || arg == "-s") {
      options.single_file_mode = true;
      if (i + 1 < argc) {
        options.input_file = argv[++i];
      } else {
        throw std::runtime_error("Error: Missing filename after " + arg);
      }
    } else if (arg == "--help" || arg == "-h") {
      options.help = true;
    } else if (arg == "--information" || arg == "-i") {
      options.information = true;
    } else {
      throw std::runtime_error("Error: Unknown argument: " + arg);
    }
  }

  if (options.batch_mode && options.single_file_mode) {
    throw std::runtime_error(
        "Error: Cannot use both batch and single file mode");
  }

  return options;
}
