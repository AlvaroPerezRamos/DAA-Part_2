/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file problem.h
 * @brief This file contains the definition of the Problem class.
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef __PROBLEM_H__
#define __PROBLEM_H__

#include <iostream>
#include <map>
#include <string>
#include <utility>  // for std::pair
#include <vector>

#include "distance-matrix.h"

typedef std::vector<double> Element;
typedef std::map<std::string, Element> ElementMap;

/**
 * @class Problem
 * @brief Class that represents a problem.
 */
class Problem {
 public:
  /**
   * @brief Default constructor for the Problem class.
   */
  Problem() = default;

  /**
   * @brief Constructor for the Problem class that reads a problem from a file.
   * @param filename The name of the file containing the problem data.
   * @param sub_dimension The sub-dimension of the problem.
   */
  Problem(const std::string& filename, const int& sub_dimension);
  ~Problem() = default;

  // Getters
  int getSize(void) const { return size_; }
  int getDimension(void) const { return dimension_; }
  int getSubDimension(void) const { return sub_dimension_; }
  double getDistanceMatrix(int i, int j) const {
    return distance_matrix_->get_distance(i, j);
  }
  double getDistanceMatrix(const std::string& point_name1,
                           const std::string& point_name2) const {
    return distance_matrix_->get_distance(point_name1, point_name2);
  }
  const ElementMap& getElements(void) const { return elements_; }
  const Element& getElement(const std::string& point_name) const {
    return elements_.at(point_name);
  }

  /**
   * @brief Reads a problem from a file.
   * @param point_name - The name of the point. 
   * @param element - The element to be added. 
   */
  void addElement(const std::string& point_name, const Element& element) {
    elements_[point_name] = element;
  }

  /**
   * @brief Calculates the distance matrix for the problem.
   * @param distance_type - The type of distance to be calculated.
   */
  void removeElement(const std::string& point_name) {
    elements_.erase(point_name);
  }

  /**
   * @brief Calculates the distance matrix for the problem.
   * @param distance_type - The type of distance to be calculated.
   * @return The output stream.
   */
  friend std::ostream& operator<<(std::ostream& os, const Problem& problem);

 private:
  int size_;
  int dimension_;
  int sub_dimension_;
  ElementMap elements_;
  std::unique_ptr<DistanceMatrix> distance_matrix_;

  /**
   * @brief Calculates the centroid of the elements.
   * @param elements - The map of elements.
   * @return The centroid of the elements.
   */
  Element calculate_centroid(ElementMap& elements);
};

std::ostream& operator<<(std::ostream& os, const Problem& problem);

#endif  // __PROBLEM_H__
