#ifndef ROUTE_BUILDER_H
#define ROUTE_BUILDER_H

#include <iomanip>
#include <iostream>
#include <string>

#include "distanceService.h"
#include "problemInstance.h"

class RouteBuilder {
 public:
  struct Route {
    std::vector<int> path{-1};  // Start at depot
    double total_distance{0};
    double total_demand{0};
    double total_time{0};
    int subroutes{0};
  };

  RouteBuilder() = default;
  virtual ~RouteBuilder() = default;
  virtual void build_routes(const ProblemInstance& instance) = 0;
  virtual void print_report(const ProblemInstance& instance,
                            std::ostream& os = std::cout) const = 0;
  void print_statistics(const std::vector<Route>& routes,
                        std::ostream& os = std::cout) const;
  const std::string get_time_string(double minutes) const {
    return format_time(minutes);
  }
  const std::vector<Route>& get_routes() const { return routes_; }
 protected:
  std::unique_ptr<DistanceService> distance_calculator_;
  std::vector<Route> routes_;
  RouteBuilder(std::unique_ptr<DistanceService> calculator)
      : distance_calculator_(std::move(calculator)) {}

  std::string format_time(double minutes) const;

  void endOfRoute(Route& current_route, const ProblemInstance& instance);
};

#endif  // ROUTE_BUILDER_H
