#ifndef __MAIN_FUNCTIONS_H__
#define __MAIN_FUNCTIONS_H__

#include <filesystem>
#include <fstream>
#include <memory>

#include "../include/distance-matrix.h"
#include "../include/problem.h"
#include "../include/program-arguments.h"

typedef std::vector<double> Element;

typedef std::pair<std::ostream*, std::unique_ptr<std::ofstream>> coutOrFile;

coutOrFile process_output_stream(int argc, char* argv[]);

void process_instance(const std::string& filename, std::ostream& os = std::cout,
                      bool information = false);

void process_batch(const ProgramOptions& options,
                   std::ostream& os = std::cout);

void process_single(const ProgramOptions& options,
                    std::ostream& os = std::cout);

/**
 * @brief Muestra la ayuda del programa
 */
void print_help(const std::string& program_name = "program",
                std::ostream& os = std::cout);

#endif  // __MAIN_FUNCTIONS_H__