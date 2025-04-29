#include "../include/distance-matrix.h"

#include <cmath>
#include <iomanip>

DistanceMatrix::DistanceMatrix(const std::map<std::string, Element>& elements) {
  calculate_distance_matrix(elements);
}

/**
 * @brief Calcula la matriz de distancias
 * @param elements - Mapa de elementos
 */
void DistanceMatrix::calculate_distance_matrix(
    const std::map<std::string, Element>& elements) {
  size_ = elements.size();
  matrix_.resize(size_, std::vector<double>(size_, 0.0));

  // Store point names in order
  for (const auto& [point_name, _] : elements) {
    point_names_.push_back(point_name);
  }

  // Calculate distances
  int i = 0;
  for (const auto& [point1, elem1] : elements) {
    int j = 0;
    for (const auto& [point2, elem2] : elements) {
      if (i < j) {
        double distance = 0.0;
        for (size_t k = 0; k < elem1.size(); k++) {
          distance += std::pow(elem1[k] - elem2[k], 2);
        }
        distance = std::sqrt(distance);
        matrix_[i][j] = matrix_[j][i] = distance;
        named_matrix_[point1][point2] = named_matrix_[point2][point1] =
            distance;
      } else if (i == j) {
        matrix_[i][j] = 0.0;
        named_matrix_[point1][point1] = 0.0;
      }
      j++;
    }
    i++;
  }
}

/**
 * @brief Imprime la matriz de distancias con formato
 * @param os - Flujo de salida
 */
void DistanceMatrix::print_distance_matrix(std::ostream& os) const {
  os << "\nDistance Matrix:\n";
  print_divisor_lines(size_, os);
  os << "| " << std::setw(10) << " " << " |";
  for (const auto& point_name : point_names_) {
    os << std::setw(10) << point_name << " |";
  }
  os << "\n";
  print_divisor_lines(size_, os);

  for (size_t i = 0; i < size_; ++i) {
    os << "| " << std::setw(10) << point_names_[i] << " |";
    for (size_t j = 0; j < size_; ++j) {
      os << std::setw(10) << std::fixed << std::setprecision(4)
         << get_distance(i, j) << " |";
    }
    os << "\n";
    print_divisor_lines(size_, os);
  }
}

/**
 * @brief Imprime una línea divisoria en la matriz de distancias
 * @param n - Tamaño de la matriz
 * @param os - Flujo de salida
 */
void DistanceMatrix::print_divisor_lines(size_t n, std::ostream& os) const {
  // Línea divisoria
  os << "+" << std::string(12, '-') << "+";
  for (size_t j = 0; j < n; ++j) {
    os << std::string(11, '-') << "+";
  }
  os << "\n";
}


#include "../include/problem.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

Problem::Problem(const std::string& filename, const int& sub_dimension)
    : sub_dimension_(sub_dimension) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Error: file not found.");
  }

  int size, dim;
  std::string number;
  std::string line;

  // Read the first line to get the size and dimension
  file >> size >> dim;
  size_ = size;
  dimension_ = dim;

  // Read the elements from the file
  for (int i = 0; i < size; i++) {
    std::stringstream point_name;
    if (i < 9) {
      point_name << "Point_0" << i + 1;
    } else {
      point_name << "Point_" << i + 1;
    }

    Element element(dim);
    for (int j = 0; j < dim; j++) {
      if (!(file >> number)) {
        throw std::runtime_error("Error reading element " + std::to_string(i) +
                                 " dimension " + std::to_string(j));
      }

      // Replace comma with dot if necessary
      if (number.find(',') != std::string::npos) {
        number.replace(number.find(','), 1, ".");
      }

      element[j] = std::stod(number);
    }
    elements_[point_name.str()] = element;
  }
  file.close();

  // Calculate the centroid of the elements
  Element centroid = calculate_centroid(elements_);
  elements_["Centroid"] = centroid;
}

Element Problem::calculate_centroid(ElementMap& elements) {
  Element centroid(elements.begin()->second.size(), 0.0);
  for (const auto& [point_name, element] : elements) {
    for (size_t i = 0; i < element.size(); ++i) {
      centroid[i] += element[i];
    }
  }
  for (size_t i = 0; i < centroid.size(); ++i) {
    centroid[i] /= elements.size();
  }
  return centroid;
}

std::ostream& operator<<(std::ostream& os, const Problem& problem) {
  os << "\nElements: " << std::endl;
  for (const auto& [point_name, element] : problem.elements_) {
    os << point_name << ": { ";
    for (size_t j = 0; j < element.size(); ++j) {
      
      os << std::fixed << std::setprecision(2) << element[j];
      if (j < element.size() - 1) {
        os << ", ";
      }
    }
    os << " }" << std::endl;
  }
  return os;
}

#include "../include/result-table.h"

void ResultTable::add_row(const std::vector<std::string>& row) {
  if (row.size() != headers_.size()) {
    throw std::invalid_argument("Row size " + std::to_string(row.size()) +
                                " doesn't match header size " +
                                std::to_string(headers_.size()));
  }
  rows_.push_back(row);
  update_column_widths(row);
}

void ResultTable::remove_row(std::string row) {
  auto it = std::remove_if(
      rows_.begin(), rows_.end(),
      [&row](const std::vector<std::string>& r) { return r[0] == row; });
  if (it != rows_.end()) {
    rows_.erase(it, rows_.end());
  } else {
    throw std::invalid_argument("Row not found: " + row);
  }
}

std::string ResultTable::to_string() const {
  auto sorted_rows = get_sorted_rows();
  std::stringstream ss;
  print_table(ss, sorted_rows);
  return ss.str();
}

void ResultTable::update_column_widths(const std::vector<std::string>& row) {
  for (size_t i = 0; i < row.size(); ++i) {
    column_widths_[i] = std::max(column_widths_[i], row[i].length());
  }
}

std::vector<std::vector<std::string>> ResultTable::get_sorted_rows() const {
  auto sorted_rows = rows_;

  // Encontrar el índice de la columna [LRC] si existe
  int lrc_index = -1;
  for (size_t i = 0; i < headers_.size(); ++i) {
    if (headers_[i] == "[LRC]" || headers_[i] == "sub_dim") {
      lrc_index = i;
      break;
    }
  }

  std::sort(sorted_rows.begin(), sorted_rows.end(),
            [lrc_index, this](const auto& a, const auto& b) {
              // Primero ordenar por Instance (columna 0)
              try {
                int instance_a = std::stoi(a[0]);
                int instance_b = std::stoi(b[0]);
                if (instance_a != instance_b) {
                  return instance_a < instance_b;
                }
              } catch (const std::exception&) {
                if (a[0] != b[0]) {
                  return a[0] < b[0];
                }
              }

              // Si hay columna [LRC], ordenar por ella como segundo criterio
              if (lrc_index != -1 && lrc_index < static_cast<int>(a.size())) {
                try {
                  int lrc_a = std::stoi(a[lrc_index]);
                  int lrc_b = std::stoi(b[lrc_index]);
                  if (lrc_a != lrc_b) {
                    return lrc_a < lrc_b;
                  }
                } catch (const std::exception&) {
                  if (a[lrc_index] != b[lrc_index]) {
                    return a[lrc_index] < b[lrc_index];
                  }
                }
              }

              // Si todo es igual, mantener el orden original
              return false;
            });

  return sorted_rows;
}

void ResultTable::print_table(
    std::ostream& os, const std::vector<std::vector<std::string>>& rows) const {
  print_divider(os);
  print_row(os, headers_);
  print_divider(os);

  for (const auto& row : rows) {
    print_row(os, row);
  }

  print_divider(os);
}

void ResultTable::print_divider(std::ostream& os) const {
  os << "+";
  for (size_t width : column_widths_) {
    os << std::string(width + 2, '-') << "+";
  }
  os << "\n";
}

void ResultTable::print_row(std::ostream& os,
                            const std::vector<std::string>& row) const {
  os << "|";
  for (size_t i = 0; i < row.size(); ++i) {
    os << " " << std::setw(column_widths_[i]) << row[i] << " |";
  }
  os << "\n";
}

#include "../include/program-arguments.h"

ProgramOptions ArgumentParser::parse() {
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

void ArgumentParser::handle_batch(int& i) {
  if (batch_set)
    throw std::runtime_error("Error: --batch/-b specified multiple times.");
  batch_set = true;
  options.batch_mode = true;
  options.batch_directory = read_next_arg(i, "directory after --batch/-b");
}

void ArgumentParser::handle_single(int& i) {
  if (single_set)
    throw std::runtime_error("Error: --single/-s specified multiple times.");
  single_set = true;
  options.single_file_mode = true;
  options.input_file = read_next_arg(i, "input file after --single/-s");
}

void ArgumentParser::handle_dimension(int& i) {
  if (dimension_set)
    throw std::runtime_error("Error: --dimension/-d specified multiple times.");
  dimension_set = true;
  options.dimension =
      std::stoi(read_next_arg(i, "dimension after --dimension/-d"));
}

void ArgumentParser::handle_algorithm(int& i) {
  if (algorithm_set)
    throw std::runtime_error("Error: --algorithm/-a specified multiple times.");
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

void ArgumentParser::handle_output(int& i) {
  if (output_set)
    throw std::runtime_error("Error: --output/-o specified multiple times.");
  output_set = true;
  options.output_file = read_next_arg(i, "output file after --output/-o");
}

void ArgumentParser::handle_verbose() {
  if (verbose_set)
    throw std::runtime_error("Error: --verbose/-v specified multiple times.");
  verbose_set = true;
  options.verbose = true;
}

void ArgumentParser::handle_help() {
  if (help_set)
    throw std::runtime_error("Error: --help/-h specified multiple times.");
  help_set = true;
  options.help = true;
}

std::string ArgumentParser::read_next_arg(int& i,
                                          const std::string& missing_message) {
  if (i + 1 >= argc) {
    throw std::runtime_error("Error: Missing " + missing_message);
  }
  return argv[++i];
}

void ArgumentParser::validate_options() {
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

std::string ArgumentParser::normalize_algorithm_name(const std::string& name) {
  std::string normalized;
  for (char c : name) {
    if (c != '-') {
      normalized += std::tolower(c);
    }
  }
  if (normalized == "localsearch") return "ls";
  return normalized;
}

#include "../include/main-functions.h"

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

void process_instance(const std::string& filename, const int& sub_dim,
                      ResultTable& table, std::ostream& os, bool information) {
  os << "\n========================================\n";

  for (int i = 2; i <= sub_dim; ++i) {
    Problem data(filename, i);
    DistanceMatrix dist_matrix(data.getElements());

    if (information) {
      os << "Instance information:\n";
      os << "Size: " << data.getSize() << "\n";
      os << "Dimension: " << data.getDimension() << "\n";
      os << data << "\n";
      os << dist_matrix << "\n";
    }
    table.add_row({filename, std::to_string(data.getSize()),
                   std::to_string(data.getDimension()),
                   std::to_string(data.getSubDimension()), "0.0", "0", "0.0"});
  }
}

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

#include "../include/main-functions.h"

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

    ResultTable table({"Problema", "size", "dimension", "sub_dim", "cost",
                       "sub_constraints", "CPU_time"});
    if (options.batch_mode) {
      process_batch(options, table, os);
    } else if (options.single_file_mode) {
      process_single(options, table, os);
    } else {
      print_help(argv[0], os);
      return 1;
    }

    os << "\n========================================\n";
    os << table.to_string() << "\n";
    os << "========================================\n";

  } catch (const std::exception& e) {
    std::cerr << "\nError: " << e.what() << "\n\n";
    print_help(argv[0], std::cerr);
    return 1;
  }

  return 0;
}
