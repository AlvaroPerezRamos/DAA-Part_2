/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file distance-matrix.cc
 * @brief This file contains the implementation of the DistanceMatrix class,
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#include "../include/distance-matrix.h"

#include <cmath>
#include <iomanip>

/**
 * @brief Calcula la matriz de distancias
 * @param elements - Mapa de elementos
 */
void DistanceMatrix::calculate_distance_matrix(
    const ElementMap& elements) {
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

  for (int i = 0; i < size_; ++i) {
    os << "| " << std::setw(10) << point_names_[i] << " |";
    for (int j = 0; j < size_; ++j) {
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