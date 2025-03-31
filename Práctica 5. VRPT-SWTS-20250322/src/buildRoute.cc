#include "../includes/buildRoute.h"

#include <algorithm>
#include <limits>

std::vector<RouteBuilder::Route> RouteBuilder::build_routes(
    const ProblemInstance& instance) {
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
          double dist = get_distance(last_stop, static_cast<int>(i), distances,
                                     zones.size());
          if (dist < min_distance) {
            min_distance = dist;
            closest_zone = static_cast<int>(i);
          }
        }
      }

      if (closest_zone == -1) break;  // No more zones to assign

      // Calculate time components in minutes (Algorithm 1 line 9)
      double time_to_zone = (min_distance / vehicle_speed) * 60;
      int closest_swts =
          get_closest_swts(closest_zone, distances, zones.size());
      double time_to_swts =
          (get_distance(closest_zone, closest_swts, distances, zones.size()) /
           vehicle_speed) *
          60;
      double time_to_depot =
          (get_distance(closest_swts, -1, distances, zones.size()) /
           vehicle_speed) *
          60;
      double total_time_needed = time_to_zone + time_to_swts + time_to_depot;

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
        closest_swts = get_closest_swts(last_stop, distances, zones.size());
        double dist_to_swts =
            get_distance(last_stop, closest_swts, distances, zones.size());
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
        int closest_swts = get_closest_swts(current_route.path.back(),
                                            distances, zones.size());
        double dist_to_swts = get_distance(
            current_route.path.back(), closest_swts, distances, zones.size());
        double time_to_swts = (dist_to_swts / vehicle_speed) * 60;

        current_route.path.push_back(closest_swts);
        current_route.total_distance += dist_to_swts;
        current_route.total_time += time_to_swts;
      }

      // Return to depot
      double dist_to_depot =
          get_distance(current_route.path.back(), -1, distances, zones.size());
      double time_to_depot = (dist_to_depot / vehicle_speed) * 60;

      current_route.path.push_back(-1);
      current_route.total_distance += dist_to_depot;
      current_route.total_time += time_to_depot;
    }

    routes.push_back(current_route);
  }

  return routes;
}

double RouteBuilder::get_distance(int from, int to,
                                  const DistanceMatrix& distances,
                                  size_t num_zones) {
  size_t from_idx = (from >= 0)    ? static_cast<size_t>(from)
                    : (from == -1) ? num_zones
                    : (from == -2) ? num_zones + 1
                                   : num_zones + 2;

  size_t to_idx = (to >= 0)    ? static_cast<size_t>(to)
                  : (to == -1) ? num_zones
                  : (to == -2) ? num_zones + 1
                               : num_zones + 2;

  return distances[from_idx][to_idx];
}

int RouteBuilder::get_closest_swts(int from, const DistanceMatrix& distances,
                                   size_t num_zones) {
  double dist_to_swts1 = get_distance(from, -2, distances, num_zones);
  double dist_to_swts2 = get_distance(from, -3, distances, num_zones);
  return (dist_to_swts1 < dist_to_swts2) ? -2 : -3;
}