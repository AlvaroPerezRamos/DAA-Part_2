#include "../include/algorithm.h"

#include <cmath>
#include <numeric>

void Algorithm::startTimer() {
  start_time_ = std::chrono::high_resolution_clock::now();
}

void Algorithm::stopTimer() {
  auto end_time = std::chrono::high_resolution_clock::now();
  execution_time_ =
      std::chrono::duration<double>(end_time - start_time_).count();
}

double Algorithm::CalculateTotalDistance(const Solution& solution,
                                         const DistanceMatrix& dist_matrix) {
  double total = 0.0;
  const auto& points = solution.getPointNames();

  for (size_t i = 0; i < points.size(); ++i) {
    for (size_t j = i + 1; j < points.size(); ++j) {
      total += dist_matrix.get_distance(points[i], points[j]);
    }
  }
  return total;
}

double Algorithm::CalculateDistanceToCentroid(
    const Solution& solution, const DistanceMatrix& dist_matrix) {
  double total = 0.0;
  for (const auto& point_name : solution.getPointNames()) {
    total += dist_matrix.get_distance_to_centroid(point_name);
  }
  return total;
}