#include "../include/problem.h"

#include <fstream>
#include <iostream>
#include <iomanip>

Problem::Problem(const std::string& filename, const int& sub_dimension) : sub_dimension_(sub_dimension) {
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
  elements_.resize(size, Element(dim));

  // Read the elements from the file
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < dim; j++) {
      if (!(file >> number)) {
        throw std::runtime_error("Error reading element " + std::to_string(i) +
                                 " dimension " + std::to_string(j));
      }
      
      // Replace comma with dot if necessary
      if (number.find(',') != std::string::npos) {
        number.replace(number.find(','), 1, ".");
      }

      elements_[i][j] = std::stod(number);
    }
  }
  file.close();
}

void Problem::removeElement(const Element& element) {
  for (size_t i = 0; i < elements_.size(); i++) {
    if (elements_[i] == element) {
      elements_.erase(elements_.begin() + i);
      return;
    }
  }
}

std::ostream& operator<<(std::ostream& os, const Problem& problem) {
  os << "\nElements: " << std::endl;
  for (size_t i = 0; i < problem.elements_.size(); ++i) {
    if (i < 9) {
      os << "Point_0" << i + 1 << ": ";
    } else {
      os << "Point_" << i + 1 << ": ";
    }
    for (size_t j = 0; j < problem.elements_[i].size(); ++j) {
      // presison de 2 decimales
      os << std::fixed << std::setprecision(2) << problem.elements_[i][j] << "\t";
    }
    os << std::endl;
  }
  return os;
}