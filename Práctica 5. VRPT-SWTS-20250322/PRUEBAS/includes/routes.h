#include "preparations.h"

#ifndef ROUTE_BUILDER_H
#define ROUTE_BUILDER_H

#include <iomanip>
#include <iostream>
#include <string>

// #include "distanceService.h"
// #include "problemInstance.h"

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

#ifndef __COLLECTION_ROUTE_BUILDER_H__
#define __COLLECTION_ROUTE_BUILDER_H__

// #include "routeBuilder.h"

class CollectionRouteBuilder : public RouteBuilder {
 public:
  CollectionRouteBuilder(std::unique_ptr<DistanceService> calculator)
      : RouteBuilder(std::move(calculator)) {}

  void build_routes(const ProblemInstance& instance) override;
  void print_report(const ProblemInstance& instance,
                    std::ostream& os = std::cout) const override;
};

#endif  // __COLLECTION_ROUTE_BUILDER_H__

#ifndef __TRANSPORT_ROUTE_BUILDER_H__
#define __TRANSPORT_ROUTE_BUILDER_H__

#include <algorithm>

// #include "collectionRouteBuilder.h"
// #include "routeBuilder.h"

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
      const std::vector<CollectionRouteBuilder::Route>& collection_routes,
      const ProblemInstance& instance);

  int select_best_vehicle(const std::vector<TransportRoute>& vehicles,
                          const TransportTask& task,
                          const ProblemInstance& instance);
};

#endif  // TRANSPORT_ROUTE_BUILDER_H

#ifndef __GRASP_CONSTRUCTOR_H__
#define __GRASP_CONSTRUCTOR_H__

#include <memory>
#include <random>
#include <vector>

// #include "collectionRouteBuilder.h"
// #include "distanceService.h"
// #include "problemInstance.h"
// #include "routeBuilder.h"
// #include "transportRouteBuilder.h"

class GraspConstructor : public RouteBuilder {
 public:
  using Route = CollectionRouteBuilder::Route;
  GraspConstructor(std::unique_ptr<DistanceService> calculator, int lrc_size)
      : RouteBuilder(std::move(calculator)), lrc_size_(lrc_size) {}

  void build_routes(const ProblemInstance& instance) override;
  void print_report(const ProblemInstance& instance,
                    std::ostream& os = std::cout) const override;
  const std::vector<Route>& get_routes() const { return routes_; }

 private:
  std::vector<Route> routes_;
  int lrc_size_;

  struct CandidateZone {
    int zone_id;
    double distance;
    double demand;
  };
  std::vector<CandidateZone> get_lrc(
      const std::vector<CandidateZone>& candidates) const;
  std::mt19937 rng{std::random_device{}()};
};

#endif  // __GRASP_CONSTRUCTOR_H__

#ifndef __SUMMARY_REPORTER_H__
#define __SUMMARY_REPORTER_H__

#include <chrono>
#include <iomanip>
#include <map>
#include <string>
#include <vector>

// #include "collectionRouteBuilder.h"
// #include "problemInstance.h"
// #include "transportRouteBuilder.h"

class SummaryReporter {
 public:
  struct InstanceStats {
    int instance_number;
    int collection_vehicles;
    int transport_vehicles;
    double collection_time;
    double transport_time;
    double total_distance;
    double total_demand;
    double total_waste;
    double execution_time;  // in seconds
  };

  /**
   * @brief Record statistics for a processed instance
   */
  void record_instance(
      const std::vector<CollectionRouteBuilder::Route>& collection_routes,
      const std::vector<TransportRouteBuilder::TransportRoute>&
          transport_routes,
      double execution_time);

  /**
   * @brief Generate and print the summary report
   */
  void generate_summary_report(std::ostream& os = std::cout) const;

 private:
  std::vector<InstanceStats> instances_stats_;

  /**
   * @brief Helper function to format time
   */
  static std::string format_time(double minutes);

  /**
   * @brief Helper function to calculate averages
   */
  static void calculate_averages(
      const std::vector<InstanceStats>& stats, double& avg_collection_vehicles,
      double& avg_transport_vehicles, double& avg_collection_time,
      double& avg_transport_time, double& avg_total_distance,
      double& avg_total_demand, double& avg_total_waste,
      double& avg_execution_time);
};

#endif  // __SUMMARY_REPORTER_H__
