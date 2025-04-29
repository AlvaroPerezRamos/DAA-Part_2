#ifndef __LOCAL_SEARCH_H__
#define __LOCAL_SEARCH_H__

#include "algorithm.h"
#include "distance-matrix.h"

/**
 * @class LocalSearch
 * @brief Class that implements a local search algorithm with swap neighborhood
 */
class LocalSearch : public Algorithm {
 public:
  /**
   * @brief Construct a new Local Search object
   * @param max_iterations Maximum number of iterations without improvement
   */
  LocalSearch(int max_iterations = 100);

  ~LocalSearch() = default;

  /**
   * @brief Runs the local search algorithm
   * @param problem The problem instance to solve
   * @return Solution Best solution found
   */
  Solution Run(const Problem& problem) override;

 private:
  /**
   * @brief Generates an initial solution using greedy approach
   * @param problem The problem instance
   * @return Solution Initial solution
   */
  Solution generateInitialSolution(const Problem& problem);

  /**
   * @brief Explores the swap neighborhood
   * @param current_solution Current solution to improve
   * @param problem The problem instance
   * @param dist_matrix Distance matrix for fast calculations
   * @return Solution Improved solution if found, otherwise current solution
   */
  Solution exploreSwapNeighborhood(Solution current_solution,
                                   const Problem& problem,
                                   const DistanceMatrix& dist_matrix);

  int max_iterations_;
};

#endif  // __LOCAL_SEARCH_H__