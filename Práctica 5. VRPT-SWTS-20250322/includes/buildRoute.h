// routeBuilder.h
#ifndef __ROUTE_BUILDER_H__
#define __ROUTE_BUILDER_H__

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

#include "problemInstance.h"

class RouteBuilder {
 public:
  struct Route {
    std::vector<int> path;  // -1: depot, -2: SWTS1, -3: SWTS2, >=0: zone IDs
    double total_distance;
    double total_demand;
    double total_time;
    int subroutes;
  };

  static std::vector<Route> build_routes(const ProblemInstance& instance);

 private:
  static double get_distance(int from, int to, const DistanceMatrix& distances,
                             size_t num_zones);

  static int get_closest_swts(int from, const DistanceMatrix& distances,
                              size_t num_zones);
};

#endif  // __ROUTE_BUILDER_H__
