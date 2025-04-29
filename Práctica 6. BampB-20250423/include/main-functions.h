/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file main-functions.h
 * @brief This file contains the definition of the main functions for the
 *        program. 
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef __MAIN_FUNCTIONS_H__
#define __MAIN_FUNCTIONS_H__

#include <filesystem>
#include <fstream>
#include <memory>

#include "../include/distance-matrix.h"
#include "../include/program-arguments.h"
#include "../include/result-table.h"
#include "../include/greedy.h"
#include "../include/grasp.h"

typedef std::vector<double> Element;

typedef std::pair<std::ostream*, std::unique_ptr<std::ofstream>> coutOrFile;

struct ResultTables {
  ResultTable greedy_table;
  ResultTable grasp_table;
};

/**
 * @brief Processes the command line arguments and returns the output stream
 *        (cout or file).
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @return A pair containing a pointer to the output stream and a unique_ptr to
 *         the output file stream (if applicable).
 */
coutOrFile process_output_stream(int argc, char* argv[]);


/**
 * @brief Processes a single instance of the problem.
 * @param filename - The name of the file containing the problem data.
 * @param sub_dim - The sub-dimension of the problem.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 * @param information - A boolean flag to indicate whether to print additional
 */
void process_instance(const std::string& filename, const int& sub_dim,
                      ResultTables& table, std::ostream& os, bool information);

/**
 * @brief Processes a batch of instances from a directory.
 * @param options - The ProgramOptions object containing the command line
 *                  arguments.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 */
void process_batch(const ProgramOptions& options, ResultTables& table,
                   std::ostream& os = std::cout);

/**
 * @brief Processes a single instance of the problem.
 * @param options - The ProgramOptions object containing the command line
 *                  arguments.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 */
void process_single(const ProgramOptions& options, ResultTables& table,
                    std::ostream& os = std::cout);

/**
 * @brief Muestra la ayuda del programa
 */
void print_help(const std::string& program_name = "program",
                std::ostream& os = std::cout);

#endif  // __MAIN_FUNCTIONS_H__