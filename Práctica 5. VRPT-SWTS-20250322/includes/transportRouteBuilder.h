#ifndef __TRANSPORT_ROUTE_BUILDER_H__
#define __TRANSPORT_ROUTE_BUILDER_H__

#include <algorithm>
#include <limits>
#include <map>
#include <vector>

#include "buildRoute.h"
#include "problemInstance.h"

struct TransportTask {
  double waste_amount;  // Dh
  int swts_id;          // sh (-2 para T1, -3 para T2)
  double arrival_time;  // τh (en minutos)
};

class TransportRouteBuilder {
 public:
  struct TransportRoute {
    std::vector<int> path;
    double total_distance = 0;
    double total_waste = 0;
    double total_time = 0;
  };

  static std::vector<TransportRoute> construct_transport_routes(
      const std::vector<RouteBuilder::Route>& collection_routes,
      const ProblemInstance& instance);

 private:
  static std::vector<TransportTask> extract_tasks(
      const std::vector<RouteBuilder::Route>& collection_routes,
      const ProblemInstance& instance);

  static double get_distance(int from, int to, const DistanceMatrix& distances,
                             size_t num_zones);
};

#endif  // __TRANSPORT_ROUTE_BUILDER_H__
