/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file problem.h
 * @brief Contains the Problem class for the Maximum Diversity Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef PROBLEM_H_
#define PROBLEM_H_

#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @class Point
 * @brief Represents a point in K-dimensional space
 */
class Point {
 public:
  Point() = default;
  explicit Point(const std::vector<double>& coordinates)
      : coordinates_(coordinates) {}
  Point(const std::string& name, const std::vector<double>& coordinates)
      : name_(name), coordinates_(coordinates) {}

  size_t getDimension() const { return coordinates_.size(); }
  const std::vector<double>& getCoordinates() const { return coordinates_; }
  const std::string& getName() const { return name_; }
  double getCoordinate(size_t index) const { return coordinates_[index]; }

  double distanceTo(const Point& other) const {
    if (coordinates_.size() != other.coordinates_.size()) {
      throw std::runtime_error("Points have different dimensions");
    }
    double sum = 0.0;
    for (size_t i = 0; i < coordinates_.size(); ++i) {
      double diff = coordinates_[i] - other.coordinates_[i];
      sum += diff * diff;
    }
    return std::sqrt(sum);
  }

 private:
  std::string name_;
  std::vector<double> coordinates_;
};

/**
 * @class Problem
 * @brief Represents an instance of the Maximum Diversity Problem
 */
class Problem {
 public:
  Problem() = default;
  Problem(const std::string& filename, int sub_dimension);

  size_t getSize() const { return elements_.size(); }
  size_t getDimension() const { return dimension_; }
  size_t getSubDimension() const { return sub_dimension_; }
  const std::vector<Point>& getElements() const { return elements_; }
  const Point& getElement(size_t index) const { return elements_[index]; }

  friend std::ostream& operator<<(std::ostream& os, const Problem& problem);

 private:
  void loadFromFile(const std::string& filename);

  std::vector<Point> elements_;
  size_t size_ = 0;
  size_t dimension_ = 0;
  size_t sub_dimension_ = 0;
};

#endif  // PROBLEM_H_

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file solution.h
 * @brief Contains the Solution class for the Maximum Diversity Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef SOLUTION_H_
#define SOLUTION_H_

#include <string>
#include <vector>

// #include "problem.h"

/**
 * @class Solution
 * @brief Represents a solution to the Maximum Diversity Problem
 */
class Solution {
 public:
  Solution() = default;
  explicit Solution(const std::vector<Point>& selected_points);

  void addPoint(const Point& point);
  const std::vector<Point>& getSelectedPoints() const {
    return selected_points_;
  }

  std::vector<Point>& getSelectedPoints() {
    return selected_points_;
  }
  const std::vector<std::string>& getPointNames() const { return point_names_; }
  size_t size() const { return selected_points_.size(); }

  friend std::ostream& operator<<(std::ostream& os, const Solution& solution);

 private:
  std::vector<Point> selected_points_;
  std::vector<std::string> point_names_;
};

#endif  // SOLUTION_H_

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file algorithm.h
 * @brief Base class for algorithms solving the Maximum Diversity Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef ALGORITHM_H_
#define ALGORITHM_H_

#include <chrono>

// #include "problem.h"
// #include "solution.h"

/**
 * @class Algorithm
 * @brief Abstract base class for Maximum Diversity Problem algorithms
 */
class Algorithm {
 public:
  Algorithm() : execution_time_(0) {}
  virtual ~Algorithm() = default;

  virtual Solution Run(const Problem& problem) = 0;
  double getExecutionTime() const { return execution_time_; }

  static double CalculateTotalDistance(const Solution& solution);
  static double CalculateDistanceToCentroid(const Solution& solution);

 protected:
  void startTimer();
  void stopTimer();

  std::chrono::time_point<std::chrono::high_resolution_clock> start_time_;
  double execution_time_;
};

#endif  // ALGORITHM_H_

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file greedy.h
 * @brief Contains the Greedy algorithm for the Maximum Diversity Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef GREEDY_H_
#define GREEDY_H_

// #include "algorithm.h"

/**
 * @class Greedy
 * @brief Greedy algorithm for the Maximum Diversity Problem
 */
class Greedy : public Algorithm {
 public:
  Solution Run(const Problem& problem) override;
};

#endif  // GREEDY_H_

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file grasp.h
 * @brief Contains the GRASP algorithm for the Maximum Diversity Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef GRASP_H_
#define GRASP_H_

#include <random>

// #include "algorithm.h"

/**
 * @class GRASP
 * @brief GRASP algorithm for the Maximum Diversity Problem
 */
class GRASP : public Algorithm {
 public:
  GRASP(int lrc_size, int max_iterations)
      : lrc_size_(lrc_size), max_iterations_(max_iterations) {}

  Solution Run(const Problem& problem) override;

 private:
  Solution ConstructivePhase(const Problem& problem);
  Solution LocalSearch(const Problem& problem, Solution solution);

  int lrc_size_;
  int max_iterations_;
  std::mt19937 rng_{std::random_device{}()};
};

#endif  // GRASP_H_

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file local-search.h
 * @brief Contains the Local Search algorithm for the Maximum Diversity Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef LOCAL_SEARCH_H_
#define LOCAL_SEARCH_H_

// #include "algorithm.h"

/**
 * @class LocalSearch
 * @brief Local Search algorithm for the Maximum Diversity Problem
 */
class LocalSearch : public Algorithm {
 public:
  explicit LocalSearch(int max_iterations) : max_iterations_(max_iterations) {}

  Solution Run(const Problem& problem) override;

 private:
  int max_iterations_;
};

#endif  // LOCAL_SEARCH_H_

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Maximum Diversity Problem
 *
 * @file branch-bound.h
 * @brief Contains the Branch and Bound algorithm for the Maximum Diversity
 * Problem
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef BRANCH_BOUND_H_
#define BRANCH_BOUND_H_

#include <queue>

// #include "algorithm.h"

/**
 * @class BranchBound
 * @brief Branch and Bound algorithm for the Maximum Diversity Problem
 */
class BranchBound : public Algorithm {
 public:
  Solution Run(const Problem& problem) override;

  size_t getNodesVisited() const { return nodes_visited_; }

 private:
  struct Node {
    std::vector<bool> selected;
    double upper_bound;
    int level;
    double diversity;

    bool operator<(const Node& other) const {
      return upper_bound < other.upper_bound;
    }
  };

  double CalculateUpperBound(const Problem& problem, const Node& node) const;

  size_t nodes_visited_ = 0;  // Tracks the number of nodes visited
};

#endif  // BRANCH_BOUND_H_

// Implementation files (problem.cc, solution.cc, algorithm.cc, etc.)

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iomanip>

// #include "problem.h"

Problem::Problem(const std::string& filename, int sub_dimension)
    : sub_dimension_(sub_dimension) {
  loadFromFile(filename);
}

void Problem::loadFromFile(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Error: file not found.");
  }

  // Read the first line to get the size and dimension
  file >> size_ >> dimension_;

  // Read the elements from the file
  for (int i = 0; i < size_; i++) {
    std::stringstream point_name;
    point_name << "Point_" << std::setw(2) << std::setfill('0') << (i + 1);

    std::vector<double> coordinates;
    for (int j = 0; j < dimension_; j++) {
      std::string number;
      if (!(file >> number)) {
        throw std::runtime_error("Error reading element " + std::to_string(i) +
                                 " dimension " + std::to_string(j));
      }

      // Replace comma with dot if necessary
      if (number.find(',') != std::string::npos) {
        number.replace(number.find(','), 1, ".");
      }

      coordinates.push_back(std::stod(number));
    }

    elements_.emplace_back(point_name.str(), coordinates);
  }

  file.close();

  if (sub_dimension_ <= 0 || sub_dimension_ > elements_.size()) {
    throw std::runtime_error("Invalid sub-dimension: " +
                             std::to_string(sub_dimension_));
  }
}

std::ostream& operator<<(std::ostream& os, const Problem& problem) {
  os << "Problem with " << problem.getSize() << " points of dimension "
     << problem.getDimension() << "\n";
  for (const auto& point : problem.getElements()) {
    os << point.getName() << ": ";
    for (double coord : point.getCoordinates()) {
      os << coord << " ";
    }
    os << "\n";
  }
  return os;
}

// #include "solution.h"

Solution::Solution(const std::vector<Point>& selected_points)
    : selected_points_(selected_points) {
  for (const auto& point : selected_points_) {
    point_names_.push_back(point.getName());
  }
}

void Solution::addPoint(const Point& point) {
  selected_points_.push_back(point);
  point_names_.push_back(point.getName());
}

std::ostream& operator<<(std::ostream& os, const Solution& solution) {
  os << "Solution with " << solution.size() << " points:\n";
  for (const auto& point : solution.getSelectedPoints()) {
    os << point.getName() << ": ";
    for (double coord : point.getCoordinates()) {
      os << coord << " ";
    }
    os << "\n";
  }
  return os;
}

#include <numeric>

// #include "algorithm.h"

void Algorithm::startTimer() {
  start_time_ = std::chrono::high_resolution_clock::now();
}

void Algorithm::stopTimer() {
  auto end_time = std::chrono::high_resolution_clock::now();
  execution_time_ =
      std::chrono::duration<double>(end_time - start_time_).count();
}

double Algorithm::CalculateTotalDistance(const Solution& solution) {
  double total_distance = 0.0;
  const auto& points = solution.getSelectedPoints();
  for (size_t i = 0; i < points.size(); ++i) {
    for (size_t j = i + 1; j < points.size(); ++j) {
      total_distance += points[i].distanceTo(points[j]);
    }
  }
  return total_distance;
}

double Algorithm::CalculateDistanceToCentroid(const Solution& solution) {
  const auto& points = solution.getSelectedPoints();
  if (points.empty()) return 0.0;

  std::vector<double> centroid(points[0].getDimension(), 0.0);
  for (const auto& point : points) {
    const auto& coords = point.getCoordinates();
    for (size_t i = 0; i < coords.size(); ++i) {
      centroid[i] += coords[i];
    }
  }

  for (auto& coord : centroid) {
    coord /= points.size();
  }

  Point centroid_point("centroid", centroid);
  double total_distance = 0.0;
  for (const auto& point : points) {
    total_distance += point.distanceTo(centroid_point);
  }

  return total_distance;
}

// #include "greedy.h"

Solution Greedy::Run(const Problem& problem) {
  startTimer();

  Solution solution;
  const auto& elements = problem.getElements();
  size_t m = problem.getSubDimension();

  if (elements.empty() || m == 0) {
    stopTimer();
    return solution;
  }

  // Step 1: Select the point farthest from the global centroid
  std::vector<double> global_centroid(problem.getDimension(), 0.0);
  for (const auto& point : elements) {
    const auto& coords = point.getCoordinates();
    for (size_t i = 0; i < coords.size(); ++i) {
      global_centroid[i] += coords[i];
    }
  }
  for (auto& coord : global_centroid) {
    coord /= elements.size();
  }
  Point centroid("centroid", global_centroid);

  size_t farthest_index = 0;
  double max_distance = 0.0;
  for (size_t i = 0; i < elements.size(); ++i) {
    double distance = elements[i].distanceTo(centroid);
    if (distance > max_distance) {
      max_distance = distance;
      farthest_index = i;
    }
  }
  solution.addPoint(elements[farthest_index]);

  // Step 2: Iteratively add the point farthest from the current solution
  // centroid
  while (solution.size() < m) {
    std::vector<double> current_centroid(problem.getDimension(), 0.0);
    const auto& selected_points = solution.getSelectedPoints();
    for (const auto& point : selected_points) {
      const auto& coords = point.getCoordinates();
      for (size_t i = 0; i < coords.size(); ++i) {
        current_centroid[i] += coords[i];
      }
    }
    for (auto& coord : current_centroid) {
      coord /= selected_points.size();
    }
    Point current_centroid_point("current_centroid", current_centroid);

    max_distance = 0.0;
    farthest_index = 0;
    for (size_t i = 0; i < elements.size(); ++i) {
      bool already_selected = false;
      for (const auto& selected : selected_points) {
        if (elements[i].getName() == selected.getName()) {
          already_selected = true;
          break;
        }
      }
      if (!already_selected) {
        double distance = elements[i].distanceTo(current_centroid_point);
        if (distance > max_distance) {
          max_distance = distance;
          farthest_index = i;
        }
      }
    }
    solution.addPoint(elements[farthest_index]);
  }

  stopTimer();
  return solution;
}

#include <algorithm>
#include <random>

// #include "grasp.h"

Solution GRASP::ConstructivePhase(const Problem& problem) {
  Solution solution;
  const auto& elements = problem.getElements();
  size_t m = problem.getSubDimension();

  if (elements.empty() || m == 0) {
    return solution;
  }

  // Create candidate list
  std::vector<size_t> candidates;
  for (size_t i = 0; i < elements.size(); ++i) {
    candidates.push_back(i);
  }

  // Select first point randomly
  std::uniform_int_distribution<size_t> dist(0, elements.size() - 1);
  size_t first_point = dist(rng_);
  solution.addPoint(elements[first_point]);
  candidates.erase(
      std::remove(candidates.begin(), candidates.end(), first_point),
      candidates.end());

  // Greedy randomized construction
  while (solution.size() < m) {
    // Calculate distances to current solution
    std::vector<double> distances;
    std::vector<double> current_centroid(problem.getDimension(), 0.0);
    const auto& selected_points = solution.getSelectedPoints();
    for (const auto& point : selected_points) {
      const auto& coords = point.getCoordinates();
      for (size_t i = 0; i < coords.size(); ++i) {
        current_centroid[i] += coords[i];
      }
    }
    for (auto& coord : current_centroid) {
      coord /= selected_points.size();
    }
    Point current_centroid_point("current_centroid", current_centroid);

    for (size_t i : candidates) {
      distances.push_back(elements[i].distanceTo(current_centroid_point));
    }

    // Create Restricted Candidate List (RCL)
    double max_dist = *std::max_element(distances.begin(), distances.end());
    double min_dist = *std::min_element(distances.begin(), distances.end());
    double threshold = max_dist - 0.3 * (max_dist - min_dist);  // Alpha = 0.3

    std::vector<size_t> rcl_indices;
    for (size_t i = 0; i < distances.size(); ++i) {
      if (distances[i] >= threshold) {
        rcl_indices.push_back(i);
      }
    }

    // Randomly select from RCL
    if (!rcl_indices.empty()) {
      std::uniform_int_distribution<size_t> rcl_dist(0, rcl_indices.size() - 1);
      size_t selected_candidate_index = rcl_indices[rcl_dist(rng_)];
      size_t selected_element_index = candidates[selected_candidate_index];
      solution.addPoint(elements[selected_element_index]);
      candidates.erase(candidates.begin() + selected_candidate_index);
    } else {
      // Fallback: select the farthest
      auto max_it = std::max_element(distances.begin(), distances.end());
      size_t selected_candidate_index =
          std::distance(distances.begin(), max_it);
      size_t selected_element_index = candidates[selected_candidate_index];
      solution.addPoint(elements[selected_element_index]);
      candidates.erase(candidates.begin() + selected_candidate_index);
    }
  }

  return solution;
}

Solution GRASP::LocalSearch(const Problem& problem, Solution solution) {
  double current_diversity = CalculateTotalDistance(solution);
  bool improved = true;

  while (improved) {
    improved = false;

    // Try all possible swaps
    for (size_t i = 0; i < solution.size(); ++i) {
      for (size_t j = 0; j < problem.getSize(); ++j) {
        // Check if point j is not already in the solution
        bool already_in_solution = false;
        for (const auto& point : solution.getSelectedPoints()) {
          if (problem.getElement(j).getName() == point.getName()) {
            already_in_solution = true;
            break;
          }
        }

        if (!already_in_solution) {
          // Create neighbor solution by swapping
          Solution neighbor = solution;
          neighbor.getSelectedPoints()[i] = problem.getElement(j);

          double neighbor_diversity = CalculateTotalDistance(neighbor);
          if (neighbor_diversity > current_diversity) {
            solution = neighbor;
            current_diversity = neighbor_diversity;
            improved = true;
            break;  // First improvement strategy
          }
        }
      }
      if (improved) break;
    }
  }

  return solution;
}

Solution GRASP::Run(const Problem& problem) {
  startTimer();

  Solution best_solution;
  double best_diversity = 0.0;

  for (int iter = 0; iter < max_iterations_; ++iter) {
    Solution solution = ConstructivePhase(problem);
    solution = LocalSearch(problem, solution);

    double current_diversity = CalculateTotalDistance(solution);
    if (current_diversity > best_diversity) {
      best_solution = solution;
      best_diversity = current_diversity;
    }
  }

  stopTimer();
  return best_solution;
}

// #include "local-search.h"

Solution LocalSearch::Run(const Problem& problem) {
  startTimer();

  // Start with a random solution
  std::vector<Point> selected_points;
  std::vector<size_t> indices(problem.getSize());
  std::iota(indices.begin(), indices.end(), 0);
  std::shuffle(indices.begin(), indices.end(),
               std::mt19937{std::random_device{}()});

  for (size_t i = 0; i < problem.getSubDimension(); ++i) {
    selected_points.push_back(problem.getElement(indices[i]));
  }

  Solution solution(selected_points);
  double current_diversity = CalculateTotalDistance(solution);
  bool improved = true;
  int iterations = 0;

  while (improved && iterations < max_iterations_) {
    improved = false;
    iterations++;

    // Try all possible swaps
    for (size_t i = 0; i < solution.size(); ++i) {
      for (size_t j = 0; j < problem.getSize(); ++j) {
        // Check if point j is not already in the solution
        bool already_in_solution = false;
        for (const auto& point : solution.getSelectedPoints()) {
          if (problem.getElement(j).getName() == point.getName()) {
            already_in_solution = true;
            break;
          }
        }

        if (!already_in_solution) {
          // Create neighbor solution by swapping
          Solution neighbor = solution;
          neighbor.getSelectedPoints()[i] = problem.getElement(j);

          double neighbor_diversity = CalculateTotalDistance(neighbor);
          if (neighbor_diversity > current_diversity) {
            solution = neighbor;
            current_diversity = neighbor_diversity;
            improved = true;
            break;  // First improvement strategy
          }
        }
      }
      if (improved) break;
    }
  }

  stopTimer();
  return solution;
}

#include <queue>

// #include "branch-bound.h"

double BranchBound::CalculateUpperBound(const Problem& problem,
                                        const Node& node) const {
  // Simple upper bound: sum of distances of selected points plus
  // maximum possible distances that could be added by remaining points
  double current_diversity = node.diversity;
  int remaining = problem.getSubDimension() - node.level;

  if (remaining <= 0) {
    return current_diversity;
  }

  // Estimate maximum possible additional diversity
  // This is a heuristic and can be improved
  double max_additional = 0.0;
  for (size_t i = 0; i < problem.getSize(); ++i) {
    if (!node.selected[i]) {
      double max_dist = 0.0;
      for (size_t j = 0; j < problem.getSize(); ++j) {
        if (node.selected[j]) {
          double dist = problem.getElement(i).distanceTo(problem.getElement(j));
          if (dist > max_dist) {
            max_dist = dist;
          }
        }
      }
      max_additional += max_dist;
    }
  }

  return current_diversity + max_additional;
}

Solution BranchBound::Run(const Problem& problem) {
  startTimer();

  Solution best_solution;
  double best_diversity = 0.0;
  std::priority_queue<Node> pq;

  // Initialize root node
  Node root;
  root.selected.resize(problem.getSize(), false);
  root.level = 0;
    Node current = pq.top();
    pq.pop();
    nodes_visited_++;  // Increment the count of visited nodes
  pq.push(root);

  while (!pq.empty()) {
    Node current = pq.top();
    pq.pop();

    // Prune if upper bound is worse than best known solution
    if (current.upper_bound <= best_diversity) {
      continue;
    }

    // Check if this is a complete solution
    if (current.level == problem.getSubDimension()) {
      if (current.diversity > best_diversity) {
        best_diversity = current.diversity;
        // Create solution from selected points
        std::vector<Point> selected_points;
        for (size_t i = 0; i < problem.getSize(); ++i) {
          if (current.selected[i]) {
            selected_points.push_back(problem.getElement(i));
          }
        }
        best_solution = Solution(selected_points);
      }
      continue;
    }

    // Generate child nodes
    for (size_t i = 0; i < problem.getSize(); ++i) {
      if (!current.selected[i]) {
        Node child = current;
        child.selected[i] = true;
        child.level++;

        // Calculate new diversity
        double new_diversity = current.diversity;
        for (size_t j = 0; j < problem.getSize(); ++j) {
          if (current.selected[j]) {
            new_diversity +=
                problem.getElement(i).distanceTo(problem.getElement(j));
          }
        }
        child.diversity = new_diversity;

        child.upper_bound = CalculateUpperBound(problem, child);

        if (child.upper_bound > best_diversity) {
          pq.push(child);
        }
      }
    }
  }

  stopTimer();
  return best_solution;
}

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file result-table.h
 * @brief This file contains the definition of the ResultTable class, which is
 * responsible for managing a table of results. It includes methods for
 * adding and removing rows, checking if the table is empty, and converting the
 * table to a string representation. The class also handles the formatting of
 * the table, including column widths and dividers.
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef RESULTTABLE_H_
#define RESULTTABLE_H_

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @class ResultTable
 * @brief Class that represents a table of results.
 */
class ResultTable {
 public:
  /**
   * @brief Default constructor for the ResultTable class.
   */
  ResultTable() = default;

  /**
   * @brief Constructor for the ResultTable class that initializes the table
   *        with headers.
   * @param headers The headers for the table.
   */
  explicit ResultTable(const std::vector<std::string>& headers)
      : headers_(headers), column_widths_(headers.size(), 0) {
    update_column_widths(headers);
  }

  /**
   * @brief Destructor for the ResultTable class.
   */
  ~ResultTable() = default;

  /**
   * @brief Adds a row to the table.
   * @param row The row to be added.
   */
  void add_row(const std::vector<std::string>& row);

  /**
   * @brief Adds a new row to the table with a string representation.
   * @param row The string representation of the row to be added.
   */
  void add_row(const std::string& row);

  /**
   * @brief Removes a row from the table.
   * @param row The string representation of the row to be removed.
   */
  void remove_row(std::string row);

  /**
   * @brief Removes a row from the table.
   * @param row The row to be removed.
   */
  bool is_empty() const { return headers_.size() == 0; }

  /**
   * @brief Prints the table to the specified output stream.
   * @param os The output stream to print the table to.
   */
  friend std::ostream& operator<<(std::ostream& os, const ResultTable& table) {
    if (table.is_empty()) {
      os << "Table is empty." << std::endl;
      return os;
    }
    os << table.to_string();
    return os;
  }

 private:
  std::vector<std::string> headers_;
  std::vector<std::vector<std::string>> rows_;
  std::vector<size_t> column_widths_;

  /**
   * @brief Converts the table to a string representation.
   * @return The string representation of the table.
   */
  std::string to_string() const;

  /**
   * @brief Updates the column widths based on the current rows in the table.
   */
  void update_column_widths(const std::vector<std::string>& row);

  /**
   * @brief Updates the column widths based on the current rows in the table.
   */
  std::vector<std::vector<std::string>> get_sorted_rows() const;

  /**
   * @brief Prints the table to the specified output stream.
   * @param os The output stream to print the table to.
   * @param rows The rows to be printed.
   */
  void print_table(std::ostream& os,
                   const std::vector<std::vector<std::string>>& rows) const;

  /**
   * @brief Prints the headers of the table to the specified output stream.
   * @param os The output stream to print the headers to.
   */
  void print_divider(std::ostream& os) const;

  /**
   * @brief Prints a row of the table to the specified output stream.
   * @param os The output stream to print the row to.
   * @param row The row to be printed.
   */
  void print_row(std::ostream& os, const std::vector<std::string>& row) const;
};

#endif  // RESULTTABLE_H_

// #include "../include/result-table.h"

/**
 * @brief Adds a row to the table.
 * @param row The row to be added.
 */
void ResultTable::add_row(const std::vector<std::string>& row) {
  if (row.size() != headers_.size()) {
    throw std::invalid_argument("Row size " + std::to_string(row.size()) +
                                " doesn't match header size " +
                                std::to_string(headers_.size()));
  }
  rows_.push_back(row);
  update_column_widths(row);
}

/**
 * @brief Adds a new row to the table with a string representation.
 * @param row The string representation of the row to be added.
 */
void ResultTable::add_row(const std::string& row) {
  std::istringstream iss(row);
  std::string token;
  std::vector<std::string> row_vector;
  while (std::getline(iss, token, ' ')) {
    row_vector.push_back(token);
  }
  rows_.push_back

      (row_vector);
  update_column_widths(row_vector);
}

/**
 * @brief Removes a row from the table.
 * @param row The string representation of the row to be removed.
 */
void ResultTable::remove_row(std::string row) {
  auto it = std::remove_if(
      rows_.begin(), rows_.end(),
      [&row](const std::vector<std::string>& r) { return r[0] == row; });
  if (it != rows_.end()) {
    rows_.erase(it, rows_.end());
  } else {
    throw std::invalid_argument("Row not found: " + row);
  }
}

/**
 * @brief Converts the table to a string representation.
 * @return The string representation of the table.
 */
std::string ResultTable::to_string() const {
  auto sorted_rows = get_sorted_rows();
  std::stringstream ss;
  print_table(ss, sorted_rows);
  return ss.str();
}

/**
 * @brief Updates the column widths based on the current rows in the table.
 */
void ResultTable::update_column_widths(const std::vector<std::string>& row) {
  for (size_t i = 0; i < row.size(); ++i) {
    column_widths_[i] = std::max(column_widths_[i], row[i].length());
  }
}

/**
 * @brief Sorts the rows of the table based on the first column and, if
 * applicable, the [LRC] column.
 * @return A vector of sorted rows.
 */
std::vector<std::vector<std::string>> ResultTable::get_sorted_rows() const {
  auto sorted_rows = rows_;

  // Índices relevantes
  int m_index = -1;
  int lrc_index = -1;
  int iter_index = -1;

  for (size_t i = 0; i < headers_.size(); ++i) {
    std::string h = headers_[i];
    if (h == "m" || h == "[m]") m_index = i;
    if (h == "Iterations" || h == "[Iterations]") iter_index = i;
    if (h == "[LRC]") lrc_index = i;
  }

  std::sort(sorted_rows.begin(), sorted_rows.end(),
            [&](const auto& a, const auto& b) {
              // 1. Por nombre de archivo (columna 0)
              if (a[0] != b[0]) return a[0] < b[0];

              // 2. Por subdimensión m
              if (m_index != -1) {
                try {
                  int m_a = std::stoi(a[m_index]);
                  int m_b = std::stoi(b[m_index]);
                  if (m_a != m_b) return m_a < m_b;
                } catch (...) {
                  if (a[m_index] != b[m_index]) return a[m_index] < b[m_index];
                }
              }

              // 3. Por iteraciones
              if (iter_index != -1) {
                try {
                  int it_a = std::stoi(a[iter_index]);
                  int it_b = std::stoi(b[iter_index]);
                  if (it_a != it_b) return it_a < it_b;
                } catch (...) {
                  if (a[iter_index] != b[iter_index])
                    return a[iter_index] < b[iter_index];
                }
              }

              // 4. Por índice LRC
              if (lrc_index != -1) {
                try {
                  int lrc_a = std::stoi(a[lrc_index]);
                  int lrc_b = std::stoi(b[lrc_index]);
                  if (lrc_a != lrc_b) return lrc_a < lrc_b;
                } catch (...) {
                  if (a[lrc_index] != b[lrc_index])
                    return a[lrc_index] < b[lrc_index];
                }
              }

              // Mantener orden original si todo es igual
              return false;
            });

  return sorted_rows;
}

/**
 * @brief Prints the table to the specified output stream.
 * @param os The output stream to print the table to.
 * @param rows The rows to be printed.
 */
void ResultTable::print_table(
    std::ostream& os, const std::vector<std::vector<std::string>>& rows) const {
  print_divider(os);
  print_row(os, headers_);
  print_divider(os);

  for (const auto& row : rows) {
    print_row(os, row);
  }

  print_divider(os);
}

/**
 * @brief Prints the headers of the table to the specified output stream.
 * @param os The output stream to print the headers to.
 */
void ResultTable::print_divider(std::ostream& os) const {
  os << "+";
  for (size_t width : column_widths_) {
    os << std::string(width + 2, '-') << "+";
  }
  os << "\n";
}

/**
 * @brief Prints a row of the table to the specified output stream.
 * @param os The output stream to print the row to.
 * @param row The row to be printed.
 */
void ResultTable::print_row(std::ostream& os,
                            const std::vector<std::string>& row) const {
  os << "|";
  for (size_t i = 0; i < row.size(); ++i) {
    os << " " << std::setw(column_widths_[i]) << row[i] << " |";
  }
  os << "\n";
}

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 * 
 * @file program-arguments.h
 * @brief This file contains the definition of the ProgramOptions struct and
 *        the ArgumentParser clas.
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#ifndef __PROGRAM_ARGUMENTS_H__
#define __PROGRAM_ARGUMENTS_H__

#include <cctype>
#include <string>
#include <stdexcept>

/**
 * @brief Struct to hold the program options.
 */
struct ProgramOptions {
  bool batch_mode = false;
  std::string batch_directory;
  bool single_file_mode = false;
  std::string input_file;
  bool help = false;
  bool verbose = false;
  std::string output_file = "salida.log";
  int dimension = -1;
  std::string algorithm;
};

/**
 * @brief Class to parse command-line arguments for the program.
 */
class ArgumentParser {
 public:
  /**
   * @brief Constructor for ArgumentParser.
   * @param argc Number of command-line arguments.
   * @param argv Array of command-line arguments.
   */
  ArgumentParser(int argc, char* argv[]) : argc(argc), argv(argv) {}

  /**
   * @brief Parses the command-line arguments and populates the ProgramOptions
   *        struct.
   * @return ProgramOptions struct with the parsed options.
   * @throws std::invalid_argument if any required argument is missing or
   *         invalid.
   */
  ProgramOptions parse();

 private:
  int argc;
  char** argv;
  ProgramOptions options;

  bool batch_set = false, single_set = false, dimension_set = false,
       algorithm_set = false, output_set = false, verbose_set = false,
       help_set = false;

  /**
   * @brief Handles the batch mode argument. (directory)
   * @param i - The index of the current argument in argv.
   * @throws std::invalid_argument if the batch directory is not provided.
   */
  void handle_batch(int& i);

  /**
   * @brief Handles the single file mode argument. (file)
   * @param i - The index of the current argument in argv.
   * @throws std::invalid_argument if the input file is not provided.
   */
  void handle_single(int& i);

  /**
   * @brief Handles the dimension argument. (dimension)
   * @param i - The index of the current argument in argv.
   * @throws std::invalid_argument if the dimension is not provided or is
   *         invalid.
   */
  void handle_dimension(int& i);

  /**
   * @brief Handles the algorithm argument. (algorithm)
   * @param i - The index of the current argument in argv.
   * @throws std::invalid_argument if the algorithm is not provided or is
   *         invalid.
   */
  void handle_algorithm(int& i);

  /**
   * @brief Handles the output file argument. (output)
   * @param i - The index of the current argument in argv.
   * @throws std::invalid_argument if the output file is not provided.
   */
  void handle_output(int& i);

  /**
   * @brief Handles the verbose argument. (verbose)
   * @param i - The index of the current argument in argv.
   */
  void handle_verbose();

  /**
   * @brief Handles the help argument. (help)
   * @param i - The index of the current argument in argv.
   */
  void handle_help();

  /**
   * @brief Handles the unknown argument.
   * @param i - The index of the current argument in argv.
   * @throws std::invalid_argument if an unknown argument is encountered.
   */
  std::string read_next_arg(int& i, const std::string& missing_message);

  /**
   * @brief Validates the parsed options.
   * @throws std::invalid_argument if any required option is missing or
   *         invalid.
   */
  void validate_options();

  /**
   * @brief Normalizes the algorithm name to lowercase or use alias.
   * @param name - The algorithm name to normalize.
   * @return The normalized algorithm name.
   */
  std::string normalize_algorithm_name(const std::string& name);
};

#endif // __PROGRAM_ARGUMENTS_H__

// #include "../include/program-arguments.h"

ProgramOptions ArgumentParser::parse() {
  if (argc < 2) {
    options.help = true;
    return options;
  }

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--batch" || arg == "-b") {
      handle_batch(i);
    } else if (arg == "--single" || arg == "-s") {
      handle_single(i);
    } else if (arg == "--dimension" || arg == "-d") {
      handle_dimension(i);
    } else if (arg == "--algorithm" || arg == "-a") {
      handle_algorithm(i);
    } else if (arg == "--output" || arg == "-o") {
      handle_output(i);
    } else if (arg == "--verbose" || arg == "-v") {
      handle_verbose();
    } else if (arg == "--help" || arg == "-h") {
      handle_help();
    } else {
      throw std::runtime_error("Error: Unknown argument: " + arg);
    }
  }

  validate_options();
  return options;
}

void ArgumentParser::handle_batch(int& i) {
  if (batch_set)
    throw std::runtime_error("Error: --batch/-b specified multiple times.");
  batch_set = true;
  options.batch_mode = true;
  options.batch_directory = read_next_arg(i, "directory after --batch/-b");
}

void ArgumentParser::handle_single(int& i) {
  if (single_set)
    throw std::runtime_error("Error: --single/-s specified multiple times.");
  single_set = true;
  options.single_file_mode = true;
  options.input_file = read_next_arg(i, "input file after --single/-s");
}

void ArgumentParser::handle_dimension(int& i) {
  if (dimension_set)
    throw std::runtime_error("Error: --dimension/-d specified multiple times.");
  dimension_set = true;
  try {
    options.dimension =
        std::stoi(read_next_arg(i, "dimension after --dimension/-d"));
  } catch (const std::invalid_argument&) {
    throw std::runtime_error("Error: Invalid dimension value.");
  }
  
  if (options.dimension <= 1) { // Assuming dimension must be greater than 1
    throw std::runtime_error("Error: Dimension must be greater than 1.");
  }
}

void ArgumentParser::handle_algorithm(int& i) {
  if (algorithm_set)
    throw std::runtime_error("Error: --algorithm/-a specified multiple times.");
  algorithm_set = true;
  options.algorithm = normalize_algorithm_name(
      read_next_arg(i, "algorithm after --algorithm/-a"));
  if (options.algorithm != "greedy" && options.algorithm != "grasp" &&
      options.algorithm != "ls" && options.algorithm != "bnb") {
    throw std::runtime_error(
        "Error: Invalid algorithm. Valid options are: greedy, grasp, ls "
        "(local-search), bnb.");
  }
}

void ArgumentParser::handle_output(int& i) {
  if (output_set)
    throw std::runtime_error("Error: --output/-o specified multiple times.");
  output_set = true;
  options.output_file = read_next_arg(i, "output file after --output/-o");
}

void ArgumentParser::handle_verbose() {
  if (verbose_set)
    throw std::runtime_error("Error: --verbose/-v specified multiple times.");
  verbose_set = true;
  options.verbose = true;
}

void ArgumentParser::handle_help() {
  if (help_set)
    throw std::runtime_error("Error: --help/-h specified multiple times.");
  help_set = true;
  options.help = true;
}

std::string ArgumentParser::read_next_arg(int& i,
                                          const std::string& missing_message) {
  if (i + 1 >= argc) {
    throw std::runtime_error("Error: Missing " + missing_message);
  }
  return argv[++i];
}

void ArgumentParser::validate_options() {
  if (options.batch_mode && options.single_file_mode) {
    throw std::runtime_error(
        "Error: Cannot use both --batch and --single mode.");
  }
  if (!options.batch_mode && !options.single_file_mode && !options.help) {
    throw std::runtime_error(
        "Error: Either --batch or --single must be specified.");
  }
  if (!options.help) {
    if (options.dimension == -1) {
      throw std::runtime_error(
          "Error: Dimension (--dimension) must be specified.");
    }
    if (options.algorithm.empty()) {
      throw std::runtime_error(
          "Error: Algorithm (--algorithm) must be specified.");
    }
  }
}

std::string ArgumentParser::normalize_algorithm_name(const std::string& name) {
  std::string normalized;
  for (char c : name) {
    if (c != '-') {
      normalized += std::tolower(c);
    }
  }
  if (normalized == "localsearch") return "ls";
  return normalized;
}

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

// #include "../include/distance-matrix.h"
// #include "../include/grasp.h"
// #include "../include/local-search.h"
// #include "../include/program-arguments.h"
// #include "../include/result-table.h"
// #include "../include/greedy.h"

typedef std::pair<std::ostream*, std::unique_ptr<std::ofstream>> coutOrFile;

const std::vector<int> LRC_SIZES = {2, 3};   // LRC sizes for GRASP
const std::vector<int> MAX_ITERATIONS = {10, 20};  // Max iterations for GRASP
struct ResultTables {
  ResultTable greedy_table;
  ResultTable grasp_table;
  ResultTable local_search_table;
  ResultTable branch_and_bound_table;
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
 * @brief Converts a solution to a subset string.
 * @param solution - The solution to convert.
 * @param subset_str - The string representation of the subset.
 */
void convert_solution_to_subset(const Solution& solution,
                                std::string& subset_str);

void greedy_algorithm(const Problem& data, const std::string& filename, ResultTables& table,
                      std::ostream& os, const bool& information);

void grasp_algorithm(const Problem& data, const std::string& filename, ResultTables& table,
                     std::ostream& os, const bool& information);

/**
 * @brief Processes a single instance of the problem.
 * @param filename - The name of the file containing the problem data.
 * @param sub_dim - The sub-dimension of the problem.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 * @param information - A boolean flag to indicate whether to print
 * additional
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

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file main-functions.cc
 * @brief This file contains the implementation of the main functions for the
 * program.
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

// #include "../include/main-functions.h"

/**
 * @brief Processes the command line arguments and returns the output stream
 *        (cout or file).
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 * @return A pair containing a pointer to the output stream and a unique_ptr to
 *         the output file stream (if applicable).
 */
coutOrFile process_output_stream(int argc, char* argv[]) {
  std::ostream* output_stream = &std::cout;
  std::unique_ptr<std::ofstream> file_stream;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-o" || arg == "--output") {
      if (i + 1 >= argc) {
        throw std::runtime_error("Error: Missing filename after " + arg);
      }
      file_stream = std::make_unique<std::ofstream>(argv[i + 1]);
      if (!file_stream->is_open()) {
        throw std::runtime_error("Error: Could not open output file: " +
                                 std::string(argv[i + 1]));
      }
      output_stream = file_stream.get();
      break;
    }
  }

  return {output_stream, std::move(file_stream)};
}

void convert_solution_to_subset(const Solution& solution,
                                std::string& subset_str) {
  std::vector<int> point_numbers;
  // Convert point names to numbers(Point_09->9) std::vector<int> point_numbers;
  for (const auto& point_name : solution.getPointNames()) {
    point_numbers.push_back(
        std::stoi(point_name.substr(point_name.find('_') + 1)));
  }
  std::sort(point_numbers.begin(), point_numbers.end());

  // Create subset string
  for (int num : point_numbers) {
    subset_str += std::to_string(num) + " ";
  }
}

/**
 * @brief Processes a single instance of the problem.
 * @param filename - The name of the file containing the problem data.
 * @param sub_dim - The sub-dimension of the problem.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 * @param information - A boolean flag to indicate whether to print additional
 */
void process_instance(const std::string& filename, const int& sub_dim,
                      ResultTables& table, std::ostream& os, bool information) {
  os << "\n========================================\n";

  bool frist_time = true;
  for (int current_dim = 2; current_dim <= sub_dim; ++current_dim) {
    Problem data(filename, current_dim);

    if (information && frist_time) {
      os << "Instance information:\n";
      os << "Size: " << data.getSize() << "\n";
      os << "Dimension: " << data.getDimension() << "\n";
      os << data << "\n";

      frist_time = false;
    }

    // Run the algorithm
    greedy_algorithm(data, filename, table, os, information);

    // Run the GRASP algorithm
    grasp_algorithm(data, filename, table, os, information);

    // Run the Local Search algorithm
    LocalSearch local_search(100);  // 100 iterations
    Solution local_search_solution = local_search.Run(data);
    double local_search_distance =
        Algorithm::CalculateTotalDistance(local_search_solution);
    double local_search_cpu_time = local_search.getExecutionTime();
    std::string local_search_subset_str;
    convert_solution_to_subset(local_search_solution, local_search_subset_str);

    os << "\nLocal Search Solution (m=" << data.getSubDimension() << "):\n";
    os << local_search_solution << "\n";
    os << "Total distance: " << local_search_distance << "\n";
    os << "Execution time: " << local_search_cpu_time << " seconds\n";
    os << "========================================\n";

    // Add to results table
    table.local_search_table.add_row({filename, std::to_string(data.getSize()),
                                      std::to_string(data.getDimension()),
                                      std::to_string(data.getSubDimension()),
                                      std::to_string(local_search_distance),
                                      local_search_subset_str,
                                      std::to_string(local_search_cpu_time)});

    // Run the Branch and Bound algorithm
    BranchBound branch_and_bound;
    Solution branch_and_bound_solution =
        branch_and_bound.Run(data);
    double branch_and_bound_distance =
        Algorithm::CalculateTotalDistance(branch_and_bound_solution);
    double branch_and_bound_cpu_time = branch_and_bound.getExecutionTime();
    std::string branch_and_bound_subset_str;
    convert_solution_to_subset(branch_and_bound_solution,
                                branch_and_bound_subset_str);
    os << "\nBranch and Bound Solution (m=" << data.getSubDimension()
       << "):\n";
    os << branch_and_bound_solution << "\n";
    os << "Total distance: " << branch_and_bound_distance << "\n";
    os << "Execution time: " << branch_and_bound_cpu_time << " seconds\n";
    os << "========================================\n";
    // Add to results table
    table.branch_and_bound_table.add_row(
        {filename, std::to_string(data.getSize()),
         std::to_string(data.getDimension()),
         std::to_string(data.getSubDimension()),
         std::to_string(branch_and_bound_distance),
         branch_and_bound_subset_str,
         std::to_string(branch_and_bound_cpu_time),
         std::to_string(branch_and_bound.getNodesVisited())});
  }
}

void greedy_algorithm(const Problem& data, const std::string& filename, ResultTables& table,
                      std::ostream& os, const bool& information) {
  os << "\n========================================\n";
  os << "Greedy Algorithm:\n";
  os << "========================================\n";

  // Run the algorithm
  Greedy greedy_algorithm;
  Solution solution = greedy_algorithm.Run(data);
  double total_distance =
      Algorithm::CalculateTotalDistance(solution);
  double distance_to_centroid =
      Algorithm::CalculateDistanceToCentroid(solution);
  double cpu_time = greedy_algorithm.getExecutionTime();

  // Mostrar solución encontrada
  os << "\nGreedy Solution (m=" << data.getSubDimension() << "):\n";
  os << solution << "\n";
  os << "Total distance: " << total_distance << "\n";
  os << "Distance to centroid: " << distance_to_centroid << "\n";
  os << "Execution time: " << cpu_time << " seconds\n";

  std::string subset_str;
  convert_solution_to_subset(solution, subset_str);

  table.greedy_table.add_row({filename, std::to_string(data.getSize()),
                              std::to_string(data.getDimension()),
                              std::to_string(data.getSubDimension()),
                              std::to_string(total_distance), subset_str,
                              std::to_string(cpu_time)});
}

void grasp_algorithm(const Problem& data, const std::string& filename, ResultTables& table,
                     std::ostream& os, const bool& information) {
  os << "\n========================================\n";
  os << "GRASP Algorithm:\n";
  os << "========================================\n";

  for (const auto max_iter : MAX_ITERATIONS) {
    for (const auto lrc : LRC_SIZES) {
      GRASP grasp_algorithm(lrc, max_iter);  // 10 iteraciones, LRC 2-5
      Solution solution = grasp_algorithm.Run(data);
      double total_distance =
          Algorithm::CalculateTotalDistance(solution);
      double cpu_time = grasp_algorithm.getExecutionTime();

      std::string subset_str;
      convert_solution_to_subset(solution, subset_str);

      if (information) {
        os << "\nGRASP Solution (m=" << data.getSubDimension() << "):\n";
        os << solution << "\n";
        os << "Total distance: " << total_distance << "\n";
        os << "Execution time: " << cpu_time << " seconds\n";
        os << "========================================\n";
      }

      // Add to results table
      table.grasp_table.add_row({filename, std::to_string(data.getSize()),
                                 std::to_string(data.getDimension()),
                                 std::to_string(data.getSubDimension()),
                                 std::to_string(max_iter), std::to_string(lrc),
                                 std::to_string(total_distance), subset_str,
                                 std::to_string(cpu_time)});
    }
  }
}



/**
 * @brief Processes a batch of instances from a directory.
 * @param options - The ProgramOptions object containing the command line
 *                  arguments.
 * @param table - The ResultTables object to store the results.
 * @param os - The output stream to write the results to.
 */
void process_batch(const ProgramOptions& options, ResultTables& table,
                   std::ostream& os) {
  os << "Processing batch directory: " << options.batch_directory << "\n";

  for (const auto& entry :
       std::filesystem::directory_iterator(options.batch_directory)) {
    if (entry.path().extension() == ".txt") {
      std::string filename = entry.path().string();
      os << "\nProcessing file: " << filename << "\n";

      try {
        process_instance(filename, options.dimension, table, os,
                         options.verbose);

      } catch (const std::exception& e) {
        std::cerr << "Error processing file " << filename << ": " << e.what()
                  << "\n";
      }
    }
  }
}

/**
 * @brief Processes a single instance of the problem.
 * @param options - The ProgramOptions object containing the command line
 *                  arguments.
 * @param table - The ResultTable object to store the results.
 * @param os - The output stream to write the results to.
 */
void process_single(const ProgramOptions& options, ResultTables& table,
                    std::ostream& os) {
  os << "Processing single file: " << options.input_file << "\n";

  try {
    process_instance(options.input_file, options.dimension, table, os,
                     options.verbose);
  } catch (const std::exception& e) {
    std::cerr << "Error processing file " << options.input_file << ": "
              << e.what() << "\n";
  }
}

/**
 * @brief Muestra la ayuda del programa
 */
void print_help(const std::string& program_name, std::ostream& os) {
  os << "Usage: " << program_name << " [options]\n\n";

  os << "Required options (must provide one of the following):\n";
  os << "  -b, --batch <directory>       Process all files in a directory\n";
  os << "  -s, --single <input_file>      Process a single file\n\n";

  os << "Mandatory parameters:\n";
  os << "  -d, --dimension <dimension>    Set the max dimension of the "
        "problem\n";
  os << "  -a, --algorithm <algorithm>    Algorithm to use (see list "
        "below)\n\n";

  os << "Optional parameters:\n";
  os << "  -o, --output <output_file>     Output file name (default: "
        "salida.log)\n";
  os << "  -v, --verbose                  Show detailed execution "
        "information\n";
  os << "  -h, --help                     Show this help message\n\n";

  os << "Available algorithms:\n";
  os << "  greedy                         Greedy construction algorithm\n";
  os << "  GRASP                          Greedy Randomized Adaptive "
        "Search Procedure\n";
  os << "  LS                             Local Search\n";
  os << "  BnB                            Branch and Bound\n";
}

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6: Branch and Bound
 *
 * @file main.cc
 * @brief This file contains the main function for the program.
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 24 APR 2025
 */

#include "../include/main-functions.h"

int main(int argc, char* argv[]) {
  try {
    ArgumentParser parser(argc, argv);
    ProgramOptions options = parser.parse();

    if (options.help) {
      print_help(argv[0], std::cout);
      return 0;
    }

    auto [output_stream, file_stream] = process_output_stream(argc, argv);
    std::ostream& os = *output_stream;

    ResultTable greedy_table(
        {"Problema", "n", "K", "m", "cost", "subset", "CPU_time"});
    ResultTable grasp_table({"Problema", "n", "K", "m", "Iterations", "[LRC]",
                             "cost", "subset", "CPU_time"});
    ResultTable local_search_table(
        {"Problema", "n", "K", "m", "cost", "subset", "CPU_time"});
    ResultTable bnb_table(
        {"Problema", "n", "K", "m", "cost", "subset", "CPU_time", "nodes_generated"});
    ResultTables tables = {greedy_table, grasp_table, local_search_table, bnb_table};
    if (options.batch_mode) {
      process_batch(options, tables, os);
    } else if (options.single_file_mode) {
      process_single(options, tables, os);
    } else {
      print_help(argv[0], os);
      return 1;
    }

    os << "\n========================================\n";
    os << "Greedy Algorithm Results:\n";
    os << tables.greedy_table;
    os << "========================================\n";
    os << "GRASP Algorithm Results:\n";
    os << tables.grasp_table;
    os << "========================================\n";
    os << "Local Search Algorithm Results:\n";
    os << tables.local_search_table;
    os << "========================================\n";
    os << "Branch and Bound Algorithm Results:\n";
    os << tables.branch_and_bound_table;
    os << "========================================\n";

  } catch (const std::exception& e) {
    std::cerr << "\nError: " << e.what() << "\n\n";
    print_help(argv[0], std::cerr);
    return 1;
  }

  return 0;
}
