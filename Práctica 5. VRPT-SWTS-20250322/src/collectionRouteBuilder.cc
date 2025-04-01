/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file collectionRouteBuilder.cc
 * @brief Implementation of the CollectionRouteBuilder class
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */
#include <algorithm>
#include <limits>

#include "../includes/collectionRouteBuilder.h"


void CollectionRouteBuilder::build_routes(const ProblemInstance& instance) {
  const auto& zones = instance.CollectionZones();
  const auto& distances = instance.distances();
  const auto& params = instance.parameters();
  const double vehicle_speed = params.collection_vehicle.speed();
  const double vehicle_capacity = params.collection_vehicle.capacity();
  const double max_route_time =
      params.collection_vehicle.maxDuration();  // in minutes

  std::vector<Route> routes;
  std::vector<bool> zone_assigned(zones.size(), false);
  int unassigned_zones = zones.size();

  // Step 1: Initialize new route (Algorithm 1 lines 3-6)
  while (unassigned_zones > 0) {
    Route current_route;
    current_route.path.push_back(-1);  // Start at depot
    current_route.total_distance = 0;
    current_route.total_demand = 0;
    current_route.total_time = 0;
    current_route.subroutes = 0;

    double remaining_capacity = vehicle_capacity;
    double remaining_time = max_route_time;

    // Step 2: Assign collection zones (Algorithm 1 lines 7-25)
    while (true) {
      // Find closest unassigned zone to last stop (Algorithm 1 line 8)
      int last_stop = current_route.path.back();
      int closest_zone = -1;
      double min_distance = std::numeric_limits<double>::max();

      for (size_t i = 0; i < zones.size(); ++i) {
        if (!zone_assigned[i]) {
          double dist = distance_calculator_->get_distance(
              last_stop, static_cast<int>(i), distances, zones.size());
          if (dist < min_distance) {
            min_distance = dist;
            closest_zone = static_cast<int>(i);
          }
        }
      }

      if (closest_zone == -1) break;  // No more zones to assign

      // Calculate time components in minutes (Algorithm 1 line 9)
      double time_to_zone = (min_distance / vehicle_speed) * 60 +
                            zones[closest_zone].getTimeRecolection();
      int closest_swts = distance_calculator_->get_closest_swts(
          closest_zone, distances, zones.size());
      double time_to_swts =
          (distance_calculator_->get_distance(closest_zone, closest_swts,
                                              distances, zones.size()) /
           vehicle_speed) *
          60;
      double time_to_depot = (distance_calculator_->get_distance(
                                  closest_swts, -1, distances, zones.size()) /
                              vehicle_speed) *
                             60;
      double total_time_needed = time_to_zone + time_to_swts + time_to_depot;

      if (total_time_needed > max_route_time) {
        throw std::runtime_error(
            "Route exceeds maximum time limit. Adjust parameters.");
      }

      // Check if zone can be added (Algorithm 1 lines 10-15)
      if (zones[closest_zone].getDemand() <= remaining_capacity &&
          total_time_needed <= remaining_time) {
        // Add zone to route
        current_route.path.push_back(closest_zone);
        current_route.total_distance += min_distance;
        current_route.total_demand += zones[closest_zone].getDemand();
        current_route.total_time += time_to_zone;
        remaining_capacity -= zones[closest_zone].getDemand();
        remaining_time -= time_to_zone;
        zone_assigned[closest_zone] = true;
        unassigned_zones--;
      }
      // Check if vehicle needs to visit SWTS (Algorithm 1 lines 16-20)
      else if (total_time_needed <= remaining_time) {
        closest_swts = distance_calculator_->get_closest_swts(
            last_stop, distances, zones.size());
        double dist_to_swts = distance_calculator_->get_distance(
            last_stop, closest_swts, distances, zones.size());
        double time_to_swts = (dist_to_swts / vehicle_speed) * 60;

        current_route.path.push_back(closest_swts);
        current_route.total_distance += dist_to_swts;
        current_route.total_time += time_to_swts;
        remaining_time -= time_to_swts;
        remaining_capacity = vehicle_capacity;
        current_route.subroutes++;
      }
      // Not enough time left (Algorithm 1 lines 21-23)
      else {
        break;
      }
    }

    // Step 3: Finalize route (Algorithm 1 lines 26-31)
    if (current_route.path.back() != -1) {  // If not already at depot
      // If last stop isn't a SWTS, go to closest SWTS first
      if (current_route.path.back() != -2 && current_route.path.back() != -3) {
        int closest_swts = distance_calculator_->get_closest_swts(
            current_route.path.back(), distances, zones.size());
        double dist_to_swts = distance_calculator_->get_distance(
            current_route.path.back(), closest_swts, distances, zones.size());
        double time_to_swts = (dist_to_swts / vehicle_speed) * 60;

        current_route.path.push_back(closest_swts);
        current_route.total_distance += dist_to_swts;
        current_route.total_time += time_to_swts;
      }

      // Return to depot
      double dist_to_depot = distance_calculator_->get_distance(
          current_route.path.back(), -1, distances, zones.size());
      double time_to_depot = (dist_to_depot / vehicle_speed) * 60;

      current_route.path.push_back(-1);
      current_route.total_distance += dist_to_depot;
      current_route.total_time += time_to_depot;
    }

    routes.push_back(current_route);
  }

  routes_ = std::move(routes);
  // Removed return statement as the function has a void return type
}

/**
 * @brief Print the route report
 * @param routes - Vector of routes
 * @param instance - Problem instance
 */
void CollectionRouteBuilder::print_report(
    const ProblemInstance& instance) const {
  const auto& zones = instance.CollectionZones();
  const auto& params = instance.parameters();
  const auto routes = get_routes();

  std::cout << "\n=== Collection Vehicle Routes Report ===\n\n";
  std::cout << "Configuration:\n";
  std::cout << "  Zones: " << zones.size() << "\n";
  std::cout << "  Collection Vehicles: " << params.max_vehicles << "\n";
  std::cout << "  Vehicle Capacity: " << params.collection_vehicle.capacity()
            << " units\n";
  std::cout << "  Max Route Duration: "
            << params.collection_vehicle.maxDuration() / 60.0 << " hours\n";
  std::cout << "  Vehicle Speed: " << params.collection_vehicle.speed()
            << " km/h\n\n";

  std::cout << std::setw(6) << "Route" << std::setw(10) << "Zones"
            << std::setw(12) << "Distance" << std::setw(10) << "Time"
            << std::setw(12) << "Demand" << std::setw(12) << "Subroutes"
            << "  Path\n";
  std::cout << std::string(70, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    std::cout << std::setw(6) << i + 1 << std::setw(10)
              << route.path.size() - 2 -
                     route.subroutes  // exclude depot and SWTS
              << std::setw(12) << std::fixed << std::setprecision(2)
              << route.total_distance << std::setw(10)
              << format_time(route.total_time) << std::setw(12)
              << std::setprecision(0) << route.total_demand << std::setw(12)
              << route.subroutes << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        std::cout << "D ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        std::cout << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        std::cout << stop + 1 << " ";  // +1 to match input file numbering
    }
    std::cout << "\n";
  }

  // Calculate summary statistics
  double total_distance = 0.0;
  double total_demand = 0.0;
  double total_time = 0.0;
  int total_subroutes = 0;

  for (const auto& route : routes) {
    total_distance += route.total_distance;
    total_demand += route.total_demand;
    total_time += route.total_time;
    total_subroutes += route.subroutes;
  }

  std::cout << "\nSummary:\n";
  std::cout << "  Total routes: " << routes.size() << "\n";
  std::cout << "  Total distance: " << total_distance << " km\n";
  std::cout << "  Total demand collected: " << total_demand << " units\n";
  std::cout << "  Total time: " << format_time(total_time) << "\n";
  std::cout << "  Total subroutes: " << total_subroutes << "\n";
}
