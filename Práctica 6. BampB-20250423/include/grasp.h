#ifndef __GRASP_H__
#define __GRASP_H__

#include <random>
#include <vector>

#include "algorithm.h"
#include "distance-matrix.h"

/**
 * @class GRASP
 * @brief Class that implements a GRASP algorithm with variable LRC
 */
class GRASP : public Algorithm {
 public:
  GRASP(int iterations = 10, const std::vector<int>& lrc_values = {2, 3, 4, 5});
  ~GRASP() = default;

  Solution Run(const Problem& problem) override;

 private:
  Solution ConstructGreedyRandomizedSolution(const Problem& problem);
  std::string selectCandidateFromLRC(
      const std::vector<std::pair<std::string, double>>& candidates,
      int lrc_size);

  int iterations_;
  std::vector<int> lrc_values_;
  std::mt19937 rng_;
};

#endif  // __GRASP_H__