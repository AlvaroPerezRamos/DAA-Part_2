#ifndef __ALGORITHM_H__
#define __ALGORITHM_H__

#include <chrono>

#include "distance-matrix.h"
#include "problem.h"
#include "solution.h"

/**
 * @class Algorithm
 * @brief Base class that represents an algorithm.
 */
class Algorithm {
 public:
  Algorithm() = default;
  virtual ~Algorithm() = default;

  virtual Solution Run(const Problem& problem) = 0;

  double getExecutionTime() const { return execution_time_; }

  // Distance calculations
  static double CalculateTotalDistance(const Solution& solution,
                                       const DistanceMatrix& dist_matrix);
  static double CalculateDistanceToCentroid(const Solution& solution,
                                            const DistanceMatrix& dist_matrix);

 protected:
  void startTimer();
  void stopTimer();

  double execution_time_ = 0.0;
  std::chrono::time_point<std::chrono::high_resolution_clock> start_time_;
};

#endif  // __ALGORITHM_H__