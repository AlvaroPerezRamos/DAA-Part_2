/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file problem.cc
 * @brief This file contains the implementation of the Problem class.
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#include "../include/problem.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

/**
 * @brief Constructor for the Problem class that reads a problem from a file.
 * @param filename The name of the file containing the problem data.
 * @param sub_dimension The sub-dimension of the problem.
 */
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

/**
 * @brief Calculates the centroid of the elements.
 * @param elements - The map of elements.
 * @return The centroid of the elements.
 */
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

/**
 * @brief Prints the elements of the problem.
 * @param os - Output stream to print the elements.
 * @return The output stream.
 */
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