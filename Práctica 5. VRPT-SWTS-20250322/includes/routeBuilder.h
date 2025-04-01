#ifndef ROUTE_BUILDER_H
#define ROUTE_BUILDER_H

#include <iomanip>
#include <iostream>
#include <string>

#include "distanceService.h"
#include "problemInstance.h"

class RouteBuilder {
 public:
  virtual ~RouteBuilder() = default;
  virtual void build_routes(const ProblemInstance& instance) = 0;
  virtual void print_report(const ProblemInstance& instance,
                            std::ostream& os = std::cout) const = 0;

 protected:
  std::unique_ptr<DistanceService> distance_calculator_;

  RouteBuilder(std::unique_ptr<DistanceService> calculator)
      : distance_calculator_(std::move(calculator)) {}

  std::string format_time(double minutes) const {
    int hours = static_cast<int>(minutes) / 60;
    int mins = static_cast<int>(minutes) % 60;
    return std::to_string(hours) + "h " + std::to_string(mins) + "min";
  }
};

#endif  // ROUTE_BUILDER_H