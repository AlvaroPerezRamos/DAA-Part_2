#include "../includes/routeBuilder.h"


void RouteBuilder::print_statistics(const std::vector<Route>& routes,
                                  std::ostream& os) const {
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

  os << "\nSummary:\n";
  os << "  Total routes: " << routes.size() << "\n";
  os << "  Total distance: " << total_distance << " km\n";
  os << "  Total demand collected: " << total_demand << " kg\n";
  os << "  Total time: " << format_time(total_time) << "\n";
  os << "  Total subroutes: " << total_subroutes << "\n";
}

std::string RouteBuilder::format_time(double minutes) const {
  int hours = static_cast<int>(minutes) / 60;
  int mins = static_cast<int>(minutes) % 60;
  int secs = static_cast<int>(minutes * 60) % 60;

  // Format the time string 00h 00min 00s
  std::ostringstream oss;
  oss << std::setw(2) << std::setfill('0') << hours << "h "
      << std::setw(2) << std::setfill('0') << mins << "min "
      << std::setw(2) << std::setfill('0') << secs << "s";
  return oss.str();
}

void RouteBuilder::endOfRoute(Route& current_route,
                            const ProblemInstance& instance) {
  const auto& zones = instance.CollectionZones();
  const auto& distances = instance.distances();
  const auto& params = instance.parameters();
  const double vehicle_speed = params.collection_vehicle.speed();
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
}