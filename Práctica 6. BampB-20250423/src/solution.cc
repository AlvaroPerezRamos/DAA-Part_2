#include "../include/solution.h"

#include <algorithm>
#include <stdexcept>

const Element& Solution::getElement(const std::string& point_name) const {
  auto it = elements_.find(point_name);
  if (it == elements_.end()) {
    throw std::runtime_error("Point not found in solution: " + point_name);
  }
  return it->second;
}

void Solution::addElement(const std::string& point_name,
                          const Element& element) {
  if (contains(point_name)) {
    throw std::runtime_error("Point already exists in solution: " + point_name);
  }
  elements_[point_name] = element;
  point_names_.push_back(point_name);
}

void Solution::removeElement(const std::string& point_name) {
  if (!contains(point_name)) {
    throw std::runtime_error("Point not found in solution: " + point_name);
  }
  elements_.erase(point_name);
  point_names_.erase(
      std::remove(point_names_.begin(), point_names_.end(), point_name),
      point_names_.end());
}

void Solution::clear() {
  elements_.clear();
  point_names_.clear();
}

bool Solution::contains(const std::string& point_name) const {
  return elements_.find(point_name) != elements_.end();
}

void Solution::swapElements(size_t index1, size_t index2) {
  if (index1 >= point_names_.size() || index2 >= point_names_.size()) {
    throw std::out_of_range("Invalid index in swapElements");
  }
  std::swap(point_names_[index1], point_names_[index2]);
}