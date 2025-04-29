#include "../include/grasp.h"

#include <algorithm>
#include <numeric>

GRASP::GRASP(int iterations, const std::vector<int>& lrc_values)
    : iterations_(iterations),
      lrc_values_(lrc_values),
      rng_(std::random_device{}()) {}

Solution GRASP::Run(const Problem& problem) {
  startTimer();

  DistanceMatrix dist_matrix(problem.getElements());
  Solution best_solution;
  double best_distance = -1.0;

  for (int i = 0; i < iterations_; ++i) {
    // 1. Construct greedy randomized solution
    Solution current_solution = ConstructGreedyRandomizedSolution(problem);

    // 2. Evaluate solution
    double current_distance =
        Algorithm::CalculateTotalDistance(current_solution, dist_matrix);

    // 3. Update best solution
    if (current_distance > best_distance) {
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

  // Remove centroid if present
  remaining_elements.erase("Centroid");

  // Select random LRC size from the vector
  std::uniform_int_distribution<size_t> lrc_dist(0, lrc_values_.size() - 1);
  int lrc_size = lrc_values_[lrc_dist(rng_)];

  // 1. Start with the point farthest from centroid
  const Element& centroid = problem.getElement("Centroid");
  std::string farthest_point;
  double max_distance = -1.0;

  for (const auto& [point_name, _] : remaining_elements) {
    double distance = dist_matrix.get_distance_to_centroid(point_name);
    if (distance > max_distance) {
      max_distance = distance;
      farthest_point = point_name;
    }
  }

  solution.addElement(farthest_point, remaining_elements[farthest_point]);
  remaining_elements.erase(farthest_point);

  // 2. Greedy randomized construction
  while (solution.size() < static_cast<size_t>(problem.getSubDimension())) {
    std::vector<std::pair<std::string, double>> candidates;

    // Calculate distances to current solution
    for (const auto& [point_name, element] : remaining_elements) {
      double min_distance = std::numeric_limits<double>::max();

      for (const auto& sol_point : solution.getPointNames()) {
        double dist = dist_matrix.get_distance(point_name, sol_point);
        if (dist < min_distance) {
          min_distance = dist;
        }
      }

      candidates.emplace_back(point_name, min_distance);
    }

    // Sort candidates by distance (descending)
    std::sort(candidates.begin(), candidates.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    // Select from LRC
    if (!candidates.empty()) {
      std::string selected_point = selectCandidateFromLRC(candidates, lrc_size);
      solution.addElement(selected_point, remaining_elements[selected_point]);
      remaining_elements.erase(selected_point);
    }
  }

  return solution;
}

std::string GRASP::selectCandidateFromLRC(
    const std::vector<std::pair<std::string, double>>& candidates,
    int lrc_size) {
  // Determine actual LRC size (can't be larger than available candidates)
  int actual_lrc = std::min(lrc_size, static_cast<int>(candidates.size()));

  // Select random element from LRC
  std::uniform_int_distribution<int> dist(0, actual_lrc - 1);
  return candidates[dist(rng_)].first;
}