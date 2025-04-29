#include "../include/local-search.h"

#include <algorithm>

#include "../include/grasp.h"

LocalSearch::LocalSearch(int max_iterations)
    : max_iterations_(max_iterations) {}

Solution LocalSearch::Run(const Problem& problem) {
  startTimer();

  DistanceMatrix dist_matrix(problem.getElements());
  Solution best_solution = generateInitialSolution(problem);
  double best_distance =
      Algorithm::CalculateTotalDistance(best_solution, dist_matrix);

  int iterations_without_improvement = 0;
  bool improved = true;

  while (improved && iterations_without_improvement < max_iterations_) {
    improved = false;

    Solution new_solution =
        exploreSwapNeighborhood(best_solution, problem, dist_matrix);
    double new_distance =
        Algorithm::CalculateTotalDistance(new_solution, dist_matrix);

    if (new_distance > best_distance) {
      best_solution = new_solution;
      best_distance = new_distance;
      improved = true;
      iterations_without_improvement = 0;
    } else {
      iterations_without_improvement++;
    }
  }

  stopTimer();
  return best_solution;
}

Solution LocalSearch::generateInitialSolution(const Problem& problem) {
  // Using greedy as initial solution
  GRASP greedy(1, 1);  // 1 iteration, LRC 1
  return greedy.Run(problem);
}

Solution LocalSearch::exploreSwapNeighborhood(
    Solution current_solution, const Problem& problem,
    const DistanceMatrix& dist_matrix) {
  Solution best_neighbor = current_solution;
  double best_distance =
      Algorithm::CalculateTotalDistance(current_solution, dist_matrix);

  const auto& current_points = current_solution.getPointNames();
  ElementMap remaining_elements = problem.getElements();

  // Remove points already in solution
  for (const auto& point : current_points) {
    remaining_elements.erase(point);
  }

  // Explore all possible swaps
  for (size_t i = 0; i < current_points.size(); ++i) {
    for (const auto& [candidate_point, candidate_element] :
         remaining_elements) {
      Solution neighbor = current_solution;

      // Perform swap: remove current point, add candidate point
      neighbor.removeElement(current_points[i]);
      neighbor.addElement(candidate_point, candidate_element);

      double neighbor_distance =
          Algorithm::CalculateTotalDistance(neighbor, dist_matrix);

      if (neighbor_distance > best_distance) {
        best_neighbor = neighbor;
        best_distance = neighbor_distance;
      }
    }
  }

  return best_neighbor;
}