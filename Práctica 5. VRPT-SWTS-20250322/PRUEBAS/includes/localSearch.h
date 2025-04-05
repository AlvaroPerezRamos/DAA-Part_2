#ifndef __MULTISTART_H__
#define __MULTISTART_H__

#include <algorithm>
#include <memory>
#include <random>
#include <vector>

#include "routes.h"
// #include "graspConstructor.h"
// #include "problemInstance.h"

class MultistartSearch {
 public:
  using Route = GraspConstructor::Route;

  MultistartSearch(std::unique_ptr<DistanceService> calculator,
                   int grasp_iterations = 10, int local_search_iterations = 5)
      : distance_calculator_(std::move(calculator)),
        grasp_iterations_(grasp_iterations),
        local_search_iterations_(local_search_iterations),
        rng_{std::random_device{}()} {}

  std::vector<Route> solve(const ProblemInstance& instance);

 private:
  std::unique_ptr<DistanceService> distance_calculator_;
  int grasp_iterations_;
  int local_search_iterations_;
  std::mt19937 rng_;

  // Movimientos de búsqueda local
  void reinsertion_move(std::vector<Route>& solution,
                        const ProblemInstance& instance);
  void swap_move(std::vector<Route>& solution, const ProblemInstance& instance);
  void two_opt_move(std::vector<Route>& solution,
                    const ProblemInstance& instance);
  void exchange_move(std::vector<Route>& solution,
                     const ProblemInstance& instance);

  // Función de evaluación
  double evaluate_solution(const std::vector<Route>& solution) const;

  // Función para verificar factibilidad
  bool is_feasible(const Route& route, const ProblemInstance& instance) const;

  // Búsqueda local
  void local_search(std::vector<Route>& solution,
                    const ProblemInstance& instance);
};

#endif  // __MULTISTART_H__