#ifndef __GRASP_H__
#define __GRASP_H__

#include <random>

#include "algorithm.h"
#include "distance-matrix.h"

/**
 * @class GRASP
 * @brief Class that implements a GRASP algorithm with configurable LRC
 */
class GRASP : public Algorithm {
 public:
  /**
   * @brief Construct a new GRASP object
   * @param lrc_size Size of the Restricted Candidate List (default = 3)
   * @param iterations Number of GRASP iterations (default = 10)
   * @param seed Random seed (default = current time)
   */
  GRASP(int lrc_size = 3, int iterations = 10,
        unsigned seed = (0));

  ~GRASP() = default;

  /**
   * @brief Runs the GRASP algorithm
   * @param problem The problem instance to solve
   * @return Solution Best solution found
   */
  Solution Run(const Problem& problem) override;

  /**
   * @brief Sets the size of the Restricted Candidate List
   * @param lrc_size New LRC size
   */
  void setLrcSize(int lrc_size) { lrc_size_ = lrc_size; }

  /**
   * @brief Sets the number of GRASP iterations
   * @param iterations New number of iterations
   */
  void setIterations(int iterations) { iterations_ = iterations; }

 private:
  Solution ConstructGreedyRandomizedSolution(const Problem& problem);
  std::string selectFromLRC(
      const std::vector<std::pair<std::string, double>>& candidates);

  int lrc_size_;
  int iterations_;
  std::mt19937 rng_;
};

#endif  // __GRASP_H__