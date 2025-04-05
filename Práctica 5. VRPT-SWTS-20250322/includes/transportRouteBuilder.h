#ifndef __TRANSPORT_ROUTE_BUILDER_H__
#define __TRANSPORT_ROUTE_BUILDER_H__

#include <algorithm>

#include "routeBuilder.h"
#include "grasp.h"


class TransportRouteBuilder : public RouteBuilder {
 public:
  struct TransportRoute {
    std::vector<int> path;
    double total_distance = 0;
    double total_waste = 0;
    double total_time = 0;
    double total_transported = 0;
  };

  struct TransportTask {
    double waste_amount;
    int swts_id;
    double arrival_time;
  };

  TransportRouteBuilder(std::unique_ptr<DistanceService> calculator)
      : RouteBuilder(std::move(calculator)) {}

  void build_routes(const ProblemInstance& instance) override;
  void print_report(const ProblemInstance& instance,
                    std::ostream& os = std::cout) const override;
  void print_statistics(const std::vector<TransportRoute>& routes,
                        std::ostream& os = std::cout) const;  
  const std::vector<TransportRoute>& get_routes() const { return routes_; }

 private:
    std::vector<TransportRoute> routes_;
    std::vector<TransportTask> tasks_;

    std::vector<TransportTask> extract_tasks(
        const std::vector<RouteBuilder::Route>& collection_routes,
        const ProblemInstance& instance);

    int select_best_vehicle(const std::vector<TransportRoute>& vehicles,
                            const TransportTask& task,
                            const ProblemInstance& instance);
};

#endif  // TRANSPORT_ROUTE_BUILDER_H
