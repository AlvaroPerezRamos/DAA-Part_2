#include "../include/greedy.h"

#include <limits>

Solution Greedy::Run(const Problem& problem) {
  startTimer();

  DistanceMatrix dist_matrix(problem.getElements());
  Solution solution;
  ElementMap remaining_elements = problem.getElements();

  // Remove centroid from remaining elements if present
  remaining_elements.erase("Centroid");

  // 1. Start with the point farthest from centroid
  const Element& centroid = problem.getElement("Centroid");
  std::string farthest_point =
      findFarthestPoint(centroid, remaining_elements, dist_matrix);
  solution.addElement(farthest_point, remaining_elements[farthest_point]);
  remaining_elements.erase(farthest_point);

  // 2. Greedily add points that maximize diversity
  while (solution.size() < static_cast<size_t>(problem.getSubDimension())) {
    double max_min_distance = -1.0;
    std::string selected_point;

    for (const auto& [point_name, element] : remaining_elements) {
      double min_distance = std::numeric_limits<double>::max();

      // Find minimum distance to points already in solution
      for (const auto& sol_point : solution.getPointNames()) {
        double dist = dist_matrix.get_distance(point_name, sol_point);
        if (dist < min_distance) {
          min_distance = dist;
        }
      }

      // Select point with maximum minimum distance
      if (min_distance > max_min_distance) {
        max_min_distance = min_distance;
        selected_point = point_name;
      }
    }

    if (!selected_point.empty()) {
      solution.addElement(selected_point, remaining_elements[selected_point]);
      remaining_elements.erase(selected_point);
    }
  }

  stopTimer();
  return solution;
}

std::string Greedy::findFarthestPoint(const Element& centroid,
                                      const ElementMap& elements,
                                      const DistanceMatrix& dist_matrix) const {
  double max_distance = -1.0;
  std::string farthest_point;

  for (const auto& [point_name, _] : elements) {
    double distance = dist_matrix.get_distance_to_centroid(point_name);
    if (distance > max_distance) {
      max_distance = distance;
      farthest_point = point_name;
    }
  }

  return farthest_point;
}