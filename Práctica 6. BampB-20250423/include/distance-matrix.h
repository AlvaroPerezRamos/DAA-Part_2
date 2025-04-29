/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file distance-matrix.h
 * @brief This file contains the definition of the DistanceMatrix class
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef __DISTANCE_MATRIX_H__
#define __DISTANCE_MATRIX_H__

#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Define a type alias for DistanceMatrix
typedef std::vector<double> Element;
typedef std::vector<std::vector<double>> Matrix;
typedef std::map<std::string, Element> ElementMap;
typedef std::map<std::string, std::map<std::string, double>>
    NamedDistanceMatrix;

/**
 * @brief Clase que representa una matriz de distancias
 */
class DistanceMatrix {
 public:
  /**
   * @brief Default constructor for the DistanceMatrix class.
   */
  DistanceMatrix() = default;

  /**
   * @brief Constructor for the DistanceMatrix class that initializes the matrix
   *        with a given size.
   * @param size The size of the distance matrix.
   */
  DistanceMatrix(const Matrix& matrix)
      : size_(matrix.size()), matrix_(matrix) {}

  /**
   * @brief Constructor for the DistanceMatrix class that initializes the matrix
   *        with a given map of elements.
   * @param elements The map of elements to initialize the distance matrix.
   */
  DistanceMatrix(const ElementMap& elements) {
    calculate_distance_matrix(elements);
  }
  ~DistanceMatrix() = default;

  // Access by index
  double get_distance(int i, int j) const { return matrix_[i][j]; }

  // Access by point name
  double get_distance(const std::string& point1,
                      const std::string& point2) const {
    return named_matrix_.at(point1).at(point2);
  }
  /**
   * @brief Gets the distance from a point to the centroid
   * @param point_name Name of the point
   * @return Distance to centroid
   * @throws std::out_of_range if point_name or centroid doesn't exist
   */
  double get_distance_to_centroid(const std::string& point_name) const {
    return get_distance(point_name, "Centroid");
  }

  /**
   * @brief Gets the distance from a point (by index) to the centroid
   * @param index Index of the point
   * @return Distance to centroid
   * @throws std::out_of_range if index is invalid or centroid doesn't exist
   */
  double get_distance_to_centroid(int index) const {
    if (index < 0 || index >= size_) {
      throw std::out_of_range("Invalid point index");
    }
    return get_distance(
        index, point_names_.size() -
                   1);  // Asumiendo que el centroide es el último elemento
  }

  int size() const { return size_; }

  void set_distance(int i, int j, double distance) {
    matrix_[i][j] = matrix_[j][i] = distance;
  }

  void set_distance(const std::string& point1, const std::string& point2,
                    double distance) {
    named_matrix_[point1][point2] = named_matrix_[point2][point1] = distance;
  }

  const NamedDistanceMatrix& getNamedMatrix() const { return named_matrix_; }
  const Matrix& getMatrix() const { return matrix_; }

  friend std::ostream& operator<<(std::ostream& os,
                                  const DistanceMatrix& distance_matrix) {
    distance_matrix.print_distance_matrix(os);
    return os;
  }

 private:
  int size_;
  Matrix matrix_;
  NamedDistanceMatrix named_matrix_;
  std::vector<std::string> point_names_;

  /**
   * @brief Calculates the distance matrix based on the given elements.
   * @param elements - The map of elements to calculate distances from.
   */
  void calculate_distance_matrix(const ElementMap& elements);
  /**
   * @brief Prints the distance matrix in a formatted way.
   * @param os - The output stream to print to.
   */
  void print_distance_matrix(std::ostream& os = std::cout) const;
  /**
   * @brief Prints the divisor lines for the distance matrix.
   * @param n - The size of the distance matrix.
   * @param os - The output stream to print to.
   */
  void print_divisor_lines(size_t n, std::ostream& os = std::cout) const;
};

#endif  // __DISTANCE_MATRIX_H__