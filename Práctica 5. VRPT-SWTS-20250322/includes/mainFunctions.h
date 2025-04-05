/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file mainFunctions.h
 * @brief Definition of the main functions for the program
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */
#ifndef __MAINFUNCTIONS_H__
#define __MAINFUNCTIONS_H__

#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "../includes/dataVisualizer.h"
#include "../includes/grasp.h"
#include "../includes/problemReader.h"
#include "../includes/summaryReporter.h"
#include "../includes/transportRouteBuilder.h"
#include "../includes/vehicle.h"

constexpr int DEFAULT_GRASP_ITERATIONS = 100;
constexpr int DEFAULT_LRC_SIZE = 2;

using coutOrFile = std::pair<std::ostream*, std::unique_ptr<std::ofstream>>;

/**
 * @brief structure to hold the result of the GRASP algorithm
 */
struct GraspResult {
  double best_distance;
  std::string best_time_str;
  double best_time;
  std::vector<RouteBuilder::Route> best_routes;
};

/**
 * @brief structure to hold the program options
 */
struct program_options {
  std::string input_file;
  std::string output_file;
  bool batch_mode = false;
  bool single_file_mode = false;
  std::string batch_directory;
  bool help = false;
  bool information = false;
};

/**
 * @brief Print the help message
 * @param os - Output stream
 */
void print_help(std::ostream& os = std::cout);

/**
 * @brief Process the output stream based on command line arguments
 * @param argc - Number of command line arguments
 * @param argv - Command line arguments
 * @return coutOrFile - Output stream and file stream
 */
coutOrFile process_output_stream(int argc, char* argv[]);

/**
 * @brief Print the demand report for the collection zones
 * @param zones - Collection zones
 * @param capacity_vehicle - Capacity of the vehicle
 * @param os - Output stream
 */
void print_demand_report(const std::vector<CollectionZone>& zones,
                         double capacity_vehicle, std::ostream& os = std::cout);

/**
 * @brief Process a batch of files in a directory
 * @param directory - Directory containing the files
 * @param reporter - Summary reporter
 * @param os - Output stream
 * @param information - Flag to show detailed information
 */
void process_batch(const std::string& directory, SummaryReporter& reporter,
                   std::ostream& os = std::cout, bool information = false);

/**
 * @brief Process a single file
 * @param filename - Name of the file
 * @param reporter - Summary reporter
 * @param os - Output stream
 * @param information - Flag to show detailed information
 */
void process_single_file(const std::string& filename, SummaryReporter& reporter,
                         std::ostream& os = std::cout, bool information = false);

/**
 * @brief Extract the instance number from the filename
 * @param filename - Name of the file
 * @return int - Instance number
 */
int extract_instance_number(const std::string& filename);

/**
 * @brief Execute the GRASP algorithm
 * @param instance - Problem instance
 * @param os - Output stream
 * @param information - Flag to show detailed information
 * @param use_greedy - Flag to use greedy algorithm
 * @return GraspResult - Result of the GRASP algorithm
 */
GraspResult execute_grasp(const ProblemInstance& instance,
                          std::ostream& os = std::cout,
                          bool information = false, bool use_greedy = false);

/**
 * @brief Process command line arguments
 * @param argc - Number of command line arguments
 * @param argv - Command line arguments
 * @return program_options - Program options
 */
program_options process_arguments(int argc, char* argv[]);

#endif  // __MAINFUNCTIONS_H__