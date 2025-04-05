#include "routes.h"

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @author Álvaro Pérez Ramos
 */
#ifndef __MAINFUNCTIONS_H__
#define __MAINFUNCTIONS_H__

#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

// #include "../includes/dataVisualizer.h"
// #include "../includes/grasp.h"
// #include "../includes/problemReader.h"
// #include "../includes/summaryReporter.h"
// #include "../includes/transportRouteBuilder.h"
// #include "../includes/vehicle.h"

constexpr int DEFAULT_GRASP_ITERATIONS = 100;
constexpr int DEFAULT_LRC_SIZE = 2;

using coutOrFile = std::pair<std::ostream*, std::unique_ptr<std::ofstream>>;

struct GraspResult {
  double best_distance;
  std::string best_time_str;
  double best_time;
  std::vector<RouteBuilder::Route> best_routes;
};

struct program_options {
  std::string input_file;
  std::string output_file;
  bool batch_mode = false;
  bool single_file_mode = false;
  std::string batch_directory;
  bool help = false;
  bool information = false;
};

void print_help(std::ostream& os = std::cout);
coutOrFile process_output_stream(int argc, char* argv[]);
void print_demand_report(const std::vector<CollectionZone>& zones,
                         double capacity_vehicle, std::ostream& os = std::cout);
void process_batch(const std::string& directory, SummaryReporter& reporter,
                   std::ostream& os = std::cout, bool information = false);
void process_single_file(const std::string& filename, SummaryReporter& reporter,
                         std::ostream& os = std::cout,
                         bool information = false);
int extract_instance_number(const std::string& filename);

GraspResult execute_grasp(const ProblemInstance& instance,
                          std::ostream& os = std::cout,
                          bool information = false, bool use_greedy = false);
program_options process_arguments(int argc, char* argv[]);

#endif  // __MAINFUNCTIONS_H__