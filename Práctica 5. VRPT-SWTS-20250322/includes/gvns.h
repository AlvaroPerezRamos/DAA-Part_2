#ifndef __GVNS_H__
#define __GVNS_H__

#include "localSearch.h"

class GeneralVariableNeighborhoodSearch : public MultistartSearch {
 public:
  using Route = RouteBuilder::Route;
  using MultistartSearch::MultistartSearch;
  GeneralVariableNeighborhoodSearch(std::unique_ptr<DistanceService> calculator,
                                    int kmax = 5, int grasp_iterations = 10,
                                    int local_search_iterations = 5)
      : MultistartSearch(std::move(calculator), grasp_iterations,
                         local_search_iterations), kmax_(kmax) {}

  std::vector<Route> solve(const ProblemInstance& instance) override;

 protected:
  int kmax_;

  // Métodos de perturbación (shake)
  void perturb_by_route_merge(std::vector<Route>& solution, int k,
                              const ProblemInstance& instance);
  void perturb_by_random_swaps(std::vector<Route>& solution, int k,
                               const ProblemInstance& instance);
  void perturb_by_route_split(std::vector<Route>& solution, int k,
                              const ProblemInstance& instance);

  // Helpers
  void repair_solution(std::vector<Route>& solution,
                       const ProblemInstance& instance);

  void update_route_metrics(Route& route, const ProblemInstance& instance);

};

#endif  // __GVNS_H__