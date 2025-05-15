#ifndef __NODE_H__
#define __NODE_H__

#include <vector>

#include "solution.h"

class Node {
 private:
  Solution partial_solution_;
  float value_;
  float upper_bound_;
  bool is_expanded_;
  bool is_pruned_;
  bool is_solution_;

 public:
  Node() {}
  Node(float value, float upper_bound)
      : value_(value),
        upper_bound_(upper_bound),
        is_expanded_(false),
        is_pruned_(false),
        is_solution_(false) {}
  ~Node() {}

  void add_point(Point point) { partial_solution_.addPoint(point); }

  void set_solution(Solution solution) { partial_solution_ = solution; }

  void set_is_expanded(bool expanded) { is_expanded_ = expanded; }

  void set_is_pruned(bool pruned) { is_pruned_ = pruned; }

  void set_is_solution(bool solution) { is_solution_ = solution; }

  double get_value() { return value_; }

  Solution get_solution() { return partial_solution_; }

  double get_upper_bound() { return upper_bound_; }

  bool get_is_pruned() { return is_pruned_; }

  bool get_is_expanded() { return is_expanded_; }

  bool get_is_solution() { return is_solution_; }
};
#endif  // NODE_H

#ifndef BRANCH_BOUND_H_
#define BRANCH_BOUND_H_

#include <algorithm>
#include <queue>
#include <vector>

#include "algorithm.h"
#include "distance-matrix.h"
#include "solution.h"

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
    size_t last_added;

    bool operator<(const Node& other) const {
      return upper_bound < other.upper_bound;
    }
  };

  DistanceMatrix distance_matrix_;

  double CalculateUpperBound(const Problem& problem, const Node& node) const;
  double CalculateCurrentDiversity(const Node& node) const;
  void InitializeDistanceMatrix(const Problem& problem);

  size_t nodes_visited_ = 0;
};

#endif  // BRANCH_BOUND_H_
