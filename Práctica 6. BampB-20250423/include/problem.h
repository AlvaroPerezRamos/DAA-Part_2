#ifndef __PROBLEM_H__
#define __PROBLEM_H__

#include <iostream>
#include <string>
#include <vector>

typedef std::vector<double> Element;

/**
 * @class Problem
 * @brief Class that represents a problem.
 */
class Problem {
 public:
  Problem() = default;
  Problem(const std::string& filename, const int& sub_dimension);
  ~Problem() = default;

  int getSize(void) const { return size_; }
  int getDimension(void) const { return dimension_; }
  int getSubDimension(void) const { return sub_dimension_; }
  std::vector<Element> getElements(void) const { return elements_; }

  void addElement(const Element& element) { elements_.emplace_back(element); }
  void removeElement(const Element& element);

  friend std::ostream& operator<<(std::ostream& os, const Problem& problem);

 private:
  int size_;
  int dimension_;
  int sub_dimension_;
  std::vector<Element> elements_;
};

std::ostream& operator<<(std::ostream& os, const Problem& problem);

#endif // __PROBLEM_H__