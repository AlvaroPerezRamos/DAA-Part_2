#include <filesystem>
#include <fstream>
#include <memory>

#include "../include/distance-matrix.h"
#include "../include/problem.h"
#include "../include/program-arguments.h"

typedef std::vector<double> Element;

typedef std::pair<std::ostream*, std::unique_ptr<std::ofstream>> coutOrFile;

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

void process_instance(const std::string& filename, std::ostream& os = std::cout,
                      bool information = false) {
  os << "\n========================================\n";

  Problem data(filename, 0);
  DistanceMatrix dist_matrix(data.getSize());
  dist_matrix.calculate_distance_matrix(data.getElements());

  if (information) {
    os << "Instance information:\n";
    os << "Size: " << data.getSize() << "\n";
    os << "Dimension: " << data.getDimension() << "\n";
    os << data << "\n";
    os << dist_matrix << "\n";
  }
}

void process_batch(const ProgramOptions& options,
                   std::ostream& os = std::cout) {
  os << "Processing batch directory: " << options.batch_directory << "\n";

  for (const auto& entry :
       std::filesystem::directory_iterator(options.batch_directory)) {
    if (entry.path().extension() == ".txt") {
      std::string filename = entry.path().string();
      os << "\nProcessing file: " << filename << "\n";

      try {
        process_instance(filename, os, options.verbose);
      } catch (const std::exception& e) {
        std::cerr << "Error processing file " << filename << ": " << e.what()
                  << "\n";
      }
    }
  }
}

void process_single(const ProgramOptions& options,
                    std::ostream& os = std::cout) {
  os << "Processing single file: " << options.input_file << "\n";

  try {
    process_instance(options.input_file, os, options.verbose);
  } catch (const std::exception& e) {
    std::cerr << "Error processing file " << options.input_file << ": "
              << e.what() << "\n";
  }
}

/**
 * @brief Muestra la ayuda del programa
 */
void print_help(const std::string& program_name = "program",
                std::ostream& os = std::cout) {
  os << "Usage: " << program_name << " [options]\n\n";

  os << "Required options (must provide one of the following):\n";
  os << "  -b, --batch <directory>       Process all files in a directory\n";
  os << "  -s, --single <input_file>      Process a single file\n\n";

  os << "Mandatory parameters:\n";
  os << "  -d, --dimension <dimension>    Set the dimension of the problem\n";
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

int main(int argc, char* argv[]) {
  try {
    ArgumentParser parser(argc, argv);
    ProgramOptions options = parser.parse();

    if (options.help) {
      print_help(argv[0]);
      return 0;
    }

    auto [output_stream, file_stream] = process_output_stream(argc, argv);
    std::ostream& os = *output_stream;

    if (options.batch_mode) {
      process_batch(options, os);
    } else if (options.single_file_mode) {
      process_single(options, os);
    } else {
      print_help(argv[0], os);
      return 1;
    }
  } catch (const std::exception& e) {
    std::cerr << "\nError: " << e.what() << "\n\n";
    print_help(argv[0], std::cerr);
    return 1;
  }

  return 0;
}
