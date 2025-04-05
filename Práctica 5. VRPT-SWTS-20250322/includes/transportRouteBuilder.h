#ifndef __TRANSPORT_ROUTE_BUILDER_H__
#define __TRANSPORT_ROUTE_BUILDER_H__

#include <algorithm>

#include "routeBuilder.h"
#include "collectionRouteBuilder.h"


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
                        std::ostream& os = std::cout) const {
    // Calculate summary statistics
    double total_distance = 0.0;
    double total_waste = 0.0;
    double total_time = 0.0;
    int total_swts_visits = 0;

    for (const auto& route : routes) {
      total_distance += route.total_distance;
      total_waste += route.total_waste;
      total_time += route.total_time;
      total_swts_visits +=
          std::count_if(route.path.begin(), route.path.end(),
                        [](int stop) { return stop == -2 || stop == -3; });
    }

    os << "\nSummary:\n";
    os << "  Total routes: " << routes.size() << "\n";
    os << "  Total distance: " << total_distance << " km\n";
    os << "  Total waste transported: " << total_waste << " kg\n";
    os << "  Total time: " << format_time(total_time) << "\n";
    os << "  Total SWTS visits: " << total_swts_visits << "\n";
  }
  
  const std::vector<TransportRoute>& get_routes() const { return routes_; }

 private:
    std::vector<TransportRoute> routes_;
    std::vector<TransportTask> tasks_;

    std::vector<TransportTask> extract_tasks(
        const std::vector<CollectionRouteBuilder::Route>& collection_routes,
        const ProblemInstance& instance);

    int select_best_vehicle(const std::vector<TransportRoute>& vehicles,
                            const TransportTask& task,
                            const ProblemInstance& instance);
};

#endif  // TRANSPORT_ROUTE_BUILDER_H
