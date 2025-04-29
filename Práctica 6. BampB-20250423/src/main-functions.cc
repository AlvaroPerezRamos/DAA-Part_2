/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file main-functions.cc
 * @brief This file contains the implementation of the main functions for the program.
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#include "../include/main-functions.h"

/**
 * @brief Processes the command line arguments and returns the output stream
 *        (cout or file).
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @return A pair containing a pointer to the output stream and a unique_ptr to
 *         the output file stream (if applicable).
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
 * @brief Processes a single instance of the problem.
 * @param filename - The name of the file containing the problem data.
 * @param sub_dim - The sub-dimension of the problem.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 * @param information - A boolean flag to indicate whether to print additional
 */
void process_instance(const std::string& filename, const int& sub_dim,
                      ResultTable& table, std::ostream& os, bool information) {
  os << "\n========================================\n";
  
  bool frist_time = true;
  for (int i = 2; i <= sub_dim; ++i) {
    Problem data(filename, i);
    DistanceMatrix dist_matrix(data.getElements());

    if (information && frist_time) {
      os << "Instance information:\n";
      os << "Size: " << data.getSize() << "\n";
      os << "Dimension: " << data.getDimension() << "\n";
      os << data << "\n";
      os << dist_matrix << "\n";
      frist_time = false;
    }
    table.add_row({filename, std::to_string(data.getSize()),
                   std::to_string(data.getDimension()),
                   std::to_string(data.getSubDimension()), "0.0", "0", "0.0"});
  }
}

/**
 * @brief Processes a batch of instances from a directory.
 * @param options - The ProgramOptions object containing the command line
 *                  arguments.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 */
void process_batch(const ProgramOptions& options, ResultTable& table,
                   std::ostream& os) {
  os << "Processing batch directory: " << options.batch_directory << "\n";

  for (const auto& entry :
       std::filesystem::directory_iterator(options.batch_directory)) {
    if (entry.path().extension() == ".txt") {
      std::string filename = entry.path().string();
      os << "\nProcessing file: " << filename << "\n";

      try {
        process_instance(filename, options.dimension, table, os,
                         options.verbose);

      } catch (const std::exception& e) {
        std::cerr << "Error processing file " << filename << ": " << e.what()
                  << "\n";
      }
    }
  }
}

/**
 * @brief Processes a single instance of the problem.
 * @param options - The ProgramOptions object containing the command line
 *                  arguments.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 */
void process_single(const ProgramOptions& options, ResultTable& table,
                    std::ostream& os) {
  os << "Processing single file: " << options.input_file << "\n";

  try {
    process_instance(options.input_file, options.dimension, table, os,
                     options.verbose);
  } catch (const std::exception& e) {
    std::cerr << "Error processing file " << options.input_file << ": "
              << e.what() << "\n";
  }
}

/**
 * @brief Muestra la ayuda del programa
 */
void print_help(const std::string& program_name, std::ostream& os) {
  os << "Usage: " << program_name << " [options]\n\n";

  os << "Required options (must provide one of the following):\n";
  os << "  -b, --batch <directory>       Process all files in a directory\n";
  os << "  -s, --single <input_file>      Process a single file\n\n";

  os << "Mandatory parameters:\n";
  os << "  -d, --dimension <dimension>    Set the max dimension of the "
        "problem\n";
  os << "  -a, --algorithm <algorithm>    Algorithm to use (see list "
        "below)\n\n";

  os << "Optional parameters:\n";
  os << "  -o, --output <output_file>     Output file name (default: "
        "salida.log)\n";
  os << "  -v, --verbose                  Show detailed execution "
        "information\n";
  os << "  -h, --help                     Show this help message\n\n";

  os << "Available algorithms:\n";
  os << "  greedy                         Greedy construction algorithm\n";
  os << "  GRASP                          Greedy Randomized Adaptive "
        "Search Procedure\n";
  os << "  LS                             Local Search\n";
  os << "  BnB                            Branch and Bound\n";
}