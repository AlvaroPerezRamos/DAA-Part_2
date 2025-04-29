#include "../include/grasp.h"

#include <algorithm>
#include <chrono>

GRASP::GRASP(int lrc_size, int iterations, unsigned seed)
    : lrc_size_(lrc_size), iterations_(iterations), rng_(seed) {}

Solution GRASP::Run(const Problem& problem) {
  startTimer();

  DistanceMatrix dist_matrix(problem.getElements());
  Solution best_solution;
  double best_distance = -1.0;

  for (int i = 0; i < iterations_; ++i) {
    Solution current_solution = ConstructGreedyRandomizedSolution(problem);
    double current_distance =
        Algorithm::CalculateTotalDistance(current_solution, dist_matrix);

    if (current_distance > best_distance || best_distance < 0) {
      best_solution = current_solution;
      best_distance = current_distance;
    }
  }

  stopTimer();
  return best_solution;
}

Solution GRASP::ConstructGreedyRandomizedSolution(const Problem& problem) {
  DistanceMatrix dist_matrix(problem.getElements());
  Solution solution;
  ElementMap remaining_elements = problem.getElements();

  // Remove centroid if exists
  remaining_elements.erase("Centroid");

  // 1. Initial solution with farthest point from centroid
  auto farthest =
      std::max_element(remaining_elements.begin(), remaining_elements.end(),
                       [&dist_matrix](const auto& a, const auto& b) {
                         return dist_matrix.get_distance_to_centroid(a.first) <
                                dist_matrix.get_distance_to_centroid(b.first);
                       });

  solution.addElement(farthest->first, farthest->second);
  remaining_elements.erase(farthest->first);

  // 2. Greedy randomized construction
  while (solution.size() < static_cast<size_t>(problem.getSubDimension())) {
    std::vector<std::pair<std::string, double>> candidates;

    // Evaluate all candidates
    for (const auto& [point_name, element] : remaining_elements) {
      double min_dist = std::numeric_limits<double>::max();

      // Find minimum distance to solution points
      for (const auto& sol_point : solution.getPointNames()) {
        double dist = dist_matrix.get_distance(point_name, sol_point);
        if (dist < min_dist) min_dist = dist;
      }
      candidates.emplace_back(point_name, min_dist);
    }

    // Sort candidates by distance (descending)
    std::sort(candidates.begin(), candidates.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    // Select from LRC if candidates exist
    if (!candidates.empty()) {
      std::string selected_point = selectFromLRC(candidates);
      solution.addElement(selected_point, remaining_elements[selected_point]);
      remaining_elements.erase(selected_point);
    }
  }

  return solution;
}

std::string GRASP::selectFromLRC(
    const std::vector<std::pair<std::string, double>>& candidates) {
  // Determine actual LRC size
  int actual_lrc = std::min(lrc_size_, static_cast<int>(candidates.size()));

  // Uniform random selection from LRC
  std::uniform_int_distribution<int> dist(0, actual_lrc - 1);
  return candidates[dist(rng_)].first;
}