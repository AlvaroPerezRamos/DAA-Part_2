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

#include "algorithm.h"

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
