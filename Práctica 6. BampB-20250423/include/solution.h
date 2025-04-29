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

#ifndef __SOLUTION_H__
#define __SOLUTION_H__

#include <map>
#include <string>
#include <vector>

#include "distance-matrix.h"

typedef std::vector<double> Element;
typedef std::map<std::string, Element> ElementMap;

class Solution {
 public:
  // Element access
  const std::vector<std::string>& getPointNames() const { return point_names_; }
  const ElementMap& getElements() const { return elements_; }
  const Element& getElement(const std::string& point_name) const;

  // Capacity
  bool empty() const { return point_names_.empty(); }
  size_t size() const { return point_names_.size(); }

  // Modifiers
  void addElement(const std::string& point_name, const Element& element);
  void removeElement(const std::string& point_name);
  void clear();

  // Operations
  bool contains(const std::string& point_name) const;
  void swapElements(size_t index1, size_t index2);

  // Print
  friend std::ostream& operator<<(std::ostream& os, const Solution& solution) {
    os << "Solution: ";
    for (const auto& point_name : solution.point_names_) {
      os << point_name << " ";
    }
    return os;
  }
 private:
  ElementMap elements_;
  std::vector<std::string> point_names_;  // Maintains insertion order
};

#endif  // __SOLUTION_H__