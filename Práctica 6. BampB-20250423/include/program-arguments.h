#ifndef __PROGRAM_ARGUMENTS_H__
#define __PROGRAM_ARGUMENTS_H__

#include <cctype>
#include <string>
#include <stdexcept>

struct ProgramOptions {
  bool batch_mode = false;
  std::string batch_directory;
  bool single_file_mode = false;
  std::string input_file;
  bool help = false;
  bool verbose = false;
  std::string output_file = "salida.log";
  int dimension = -1;
  std::string algorithm;
};

class ArgumentParser {
 public:
  ArgumentParser(int argc, char* argv[]) : argc(argc), argv(argv) {}

  ProgramOptions parse() {
    if (argc < 2) {
      options.help = true;
      return options;
    }

    for (int i = 1; i < argc; ++i) {
      std::string arg = argv[i];
      if (arg == "--batch" || arg == "-b") {
        handle_batch(i);
      } else if (arg == "--single" || arg == "-s") {
        handle_single(i);
      } else if (arg == "--dimension" || arg == "-d") {
        handle_dimension(i);
      } else if (arg == "--algorithm" || arg == "-a") {
        handle_algorithm(i);
      } else if (arg == "--output" || arg == "-o") {
        handle_output(i);
      } else if (arg == "--verbose" || arg == "-v") {
        handle_verbose();
      } else if (arg == "--help" || arg == "-h") {
        handle_help();
      } else {
        throw std::runtime_error("Error: Unknown argument: " + arg);
      }
    }

    validate_options();
    return options;
  }

 private:
  int argc;
  char** argv;
  ProgramOptions options;

  bool batch_set = false, single_set = false, dimension_set = false,
       algorithm_set = false, output_set = false, verbose_set = false,
       help_set = false;

  void handle_batch(int& i) {
    if (batch_set)
      throw std::runtime_error("Error: --batch/-b specified multiple times.");
    batch_set = true;
    options.batch_mode = true;
    options.batch_directory = read_next_arg(i, "directory after --batch/-b");
  }

  void handle_single(int& i) {
    if (single_set)
      throw std::runtime_error("Error: --single/-s specified multiple times.");
    single_set = true;
    options.single_file_mode = true;
    options.input_file = read_next_arg(i, "input file after --single/-s");
  }

  void handle_dimension(int& i) {
    if (dimension_set)
      throw std::runtime_error(
          "Error: --dimension/-d specified multiple times.");
    dimension_set = true;
    options.dimension =
        std::stoi(read_next_arg(i, "dimension after --dimension/-d"));
  }

  void handle_algorithm(int& i) {
    if (algorithm_set)
      throw std::runtime_error(
          "Error: --algorithm/-a specified multiple times.");
    algorithm_set = true;
    options.algorithm = normalize_algorithm_name(
        read_next_arg(i, "algorithm after --algorithm/-a"));
    if (options.algorithm != "greedy" && options.algorithm != "grasp" &&
        options.algorithm != "ls" && options.algorithm != "bnb") {
      throw std::runtime_error(
          "Error: Invalid algorithm. Valid options are: greedy, grasp, ls "
          "(local-search), bnb.");
    }
  }

  void handle_output(int& i) {
    if (output_set)
      throw std::runtime_error("Error: --output/-o specified multiple times.");
    output_set = true;
    options.output_file = read_next_arg(i, "output file after --output/-o");
  }

  void handle_verbose() {
    if (verbose_set)
      throw std::runtime_error("Error: --verbose/-v specified multiple times.");
    verbose_set = true;
    options.verbose = true;
  }

  void handle_help() {
    if (help_set)
      throw std::runtime_error("Error: --help/-h specified multiple times.");
    help_set = true;
    options.help = true;
  }

  std::string read_next_arg(int& i, const std::string& missing_message) {
    if (i + 1 >= argc) {
      throw std::runtime_error("Error: Missing " + missing_message);
    }
    return argv[++i];
  }

  void validate_options() {
    if (options.batch_mode && options.single_file_mode) {
      throw std::runtime_error(
          "Error: Cannot use both --batch and --single mode.");
    }
    if (!options.batch_mode && !options.single_file_mode && !options.help) {
      throw std::runtime_error(
          "Error: Either --batch or --single must be specified.");
    }
    if (!options.help) {
      if (options.dimension == -1) {
        throw std::runtime_error(
            "Error: Dimension (--dimension) must be specified.");
      }
      if (options.algorithm.empty()) {
        throw std::runtime_error(
            "Error: Algorithm (--algorithm) must be specified.");
      }
    }
  }

  std::string normalize_algorithm_name(const std::string& name) {
    std::string normalized;
    for (char c : name) {
      if (c != '-') {
        normalized += std::tolower(c);
      }
    }
    if (normalized == "localsearch") return "ls";
    return normalized;
  }
};

#endif // __PROGRAM_ARGUMENTS_H__