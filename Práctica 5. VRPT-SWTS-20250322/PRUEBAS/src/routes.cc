#include "../includes/routes.h"

// #include "../includes/routeBuilder.h"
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
  return std::to_string(hours) + "h " + std::to_string(mins) + "min " +
         std::to_string(secs) + "s";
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

// collectionRouteBuilder.cc
#include <algorithm>
#include <limits>

// #include "../includes/collectionRouteBuilder.h"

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
    endOfRoute(current_route, instance);

    routes.push_back(current_route);
  }

  routes_ = std::move(routes);
}

/**
 * @brief Print the route report
 * @param routes - Vector of routes
 * @param instance - Problem instance
 */
void CollectionRouteBuilder::print_report(const ProblemInstance& instance,
                                          std::ostream& os) const {
  const auto& zones = instance.CollectionZones();
  const auto& params = instance.parameters();
  const auto routes = get_routes();

  os << "\n=== Collection Vehicle Routes Report ===\n\n";
  os << "Configuration:\n";
  os << "  Zones: " << zones.size() << "\n";
  os << "  Collection Vehicles: " << params.max_vehicles << "\n";
  os << "  Vehicle Capacity: " << params.collection_vehicle.capacity()
     << " kg\n";
  os << "  Max Route Duration: "
     << params.collection_vehicle.maxDuration() / 60.0 << " hours\n";
  os << "  Vehicle Speed: " << params.collection_vehicle.speed() << " km/h\n\n";

  os << std::setw(6) << "Route" << std::setw(10) << "Zones" << std::setw(12)
     << "Distance" << std::setw(10) << "Time" << std::setw(12) << "Demand"
     << std::setw(12) << "Subroutes"
     << "  Path\n";
  os << std::string(70, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    os << std::setw(6) << i + 1 << std::setw(10)
       << route.path.size() - 2 - route.subroutes  // exclude depot and SWTS
       << std::setw(12) << std::fixed << std::setprecision(2)
       << route.total_distance << std::setw(10) << format_time(route.total_time)
       << std::setw(12) << std::setprecision(0) << route.total_demand
       << std::setw(12) << route.subroutes << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        os << "D ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        os << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        os << stop + 1 << " ";  // +1 to match input file numbering
    }
    os << "\n";
  }

  print_statistics(routes, os);
}

// transportRouteBuilder.cc
#include <algorithm>
#include <map>
#include <numeric>

// #include "../includes/transportRouteBuilder.h"

int TransportRouteBuilder::select_best_vehicle(
    const std::vector<TransportRoute>& vehicles, const TransportTask& task,
    const ProblemInstance& instance) {
  const auto& params = instance.parameters();
  const auto& distances = instance.distances();
  const size_t num_zones = instance.CollectionZones().size();

  int best_vehicle = -1;
  double best_insertion_cost = std::numeric_limits<double>::max();

  for (size_t i = 0; i < vehicles.size(); ++i) {
    const auto& vehicle = vehicles[i];

    // Get last stop and arrival time
    int last_stop = vehicle.path.back();
    double last_arrival = vehicle.total_time;

    // Calculate insertion cost (time to reach SWTS from last stop)
    double travel_time = distance_calculator_->get_distance(
                             last_stop, task.swts_id, distances, num_zones) /
                         params.transport_vehicle.speed() * 60;

    // Check conditions (a)-(c):
    // (a) Time window: vehicle can arrive before task's arrival time
    // (b) Capacity constraint
    // (c) Total route duration constraint
    if (travel_time <= (task.arrival_time - last_arrival) &&
        (vehicle.total_waste + task.waste_amount <=
         params.transport_vehicle.capacity())) {
      // Calculate return time to landfill for duration check
      double return_time = distance_calculator_->get_distance(
                               task.swts_id, -1, distances, num_zones) /
                           params.transport_vehicle.speed() * 60;
      double total_route_time = vehicle.total_time + travel_time + return_time;

      if (total_route_time > params.transport_vehicle.maxDuration()) {
        throw std::runtime_error(
            "Route exceeds maximum time limit. Adjust parameters.");
      }
      // Check if total route time is within vehicle's max duration
      if (total_route_time <= params.transport_vehicle.maxDuration()) {
        // Cost is simply the travel time (could be modified with other factors)
        double insertion_cost = travel_time;

        if (insertion_cost < best_insertion_cost) {
          best_insertion_cost = insertion_cost;
          best_vehicle = i;
        }
      }
    }
  }

  return best_vehicle;
}

void TransportRouteBuilder::build_routes(const ProblemInstance& instance) {
  CollectionRouteBuilder collection_builder(
      std::make_unique<EuclideanDistanceService>());
  collection_builder.build_routes(instance);
  const auto& collection_routes = collection_builder.get_routes();

  const auto& params = instance.parameters();
  const auto& distances = instance.distances();
  const size_t num_zones = instance.CollectionZones().size();

  // 1. Extraer tareas y acumular residuos por SWTS
  auto tasks = extract_tasks(collection_routes, instance);
  if (tasks.empty()) {
    throw std::runtime_error(
        "No transport tasks found. Check the collection routes.");
  }

  // Calcular residuos totales por SWTS
  std::map<int, double> swts_waste;
  for (const auto& task : tasks) {
    swts_waste[task.swts_id] += task.waste_amount;
  }

  // 2. Ordenar tareas por tiempo de llegada
  std::sort(tasks.begin(), tasks.end(),
            [](const TransportTask& a, const TransportTask& b) {
              return a.arrival_time < b.arrival_time;
            });

  // 3. Inicializar variables
  std::vector<TransportRoute> transport_routes;
  double min_waste = std::numeric_limits<double>::max();
  for (const auto& task : tasks) {
    if (task.waste_amount < min_waste) {
      min_waste = task.waste_amount;
    }
  }

  // 4. Procesar cada tarea
  for (const auto& task : tasks) {
    bool assigned = false;

    // Usar select_best_vehicle para encontrar vehículo óptimo
    int best_vehicle_idx =
        select_best_vehicle(transport_routes, task, instance);

    if (best_vehicle_idx != -1) {
      auto& route = transport_routes[best_vehicle_idx];
      int last_stop = route.path.back();

      // Si ya estamos en este SWTS, no movemos el vehículo
      if (last_stop == task.swts_id) {
        route.total_waste += task.waste_amount;
        assigned = true;
      } else {
        // Calcular tiempo de viaje (si no estamos ya en el SWTS)
        double travel_time =
            distance_calculator_->get_distance(last_stop, task.swts_id,
                                               distances, num_zones) /
            params.transport_vehicle.speed() * 60;

        // Verificar restricciones
        if (travel_time <= (task.arrival_time - route.total_time) &&
            (route.total_waste + task.waste_amount <=
             params.transport_vehicle.capacity())) {
          route.path.push_back(task.swts_id);
          route.total_distance += distance_calculator_->get_distance(
              route.path[route.path.size() - 2], task.swts_id, distances,
              num_zones);
          route.total_waste += task.waste_amount;
          route.total_time += travel_time;
          assigned = true;
        }
      }

      // Verificar si necesita ir al vertedero
      if (assigned && route.total_waste >=
                          (params.transport_vehicle.capacity() - min_waste)) {
        double dist = distance_calculator_->get_distance(route.path.back(), -1,
                                                         distances, num_zones);
        route.path.push_back(-1);
        route.total_distance += dist;
        route.total_time += dist / params.transport_vehicle.speed() * 60;
      }
    }

    if (!assigned) {
      // Crear nueva ruta de transporte
      TransportRoute new_route;
      new_route.path.push_back(-1);  // Comienza en vertedero

      // Solo mover si no estamos ya en el SWTS destino
      if (-1 != task.swts_id) {
        new_route.path.push_back(task.swts_id);
        new_route.total_distance = distance_calculator_->get_distance(
            -1, task.swts_id, distances, num_zones);
        new_route.total_time =
            new_route.total_distance / params.transport_vehicle.speed() * 60;
      }

      new_route.total_waste = task.waste_amount;
      transport_routes.push_back(new_route);
    }
  }

  // 5. Asegurar que todas las rutas terminan en el vertedero
  for (auto& route : transport_routes) {
    if (route.path.back() != -1) {
      // Solo mover si no estamos ya en el vertedero
      if (route.path.back() != -1) {
        double dist = distance_calculator_->get_distance(route.path.back(), -1,
                                                         distances, num_zones);
        route.path.push_back(-1);
        route.total_distance += dist;
        route.total_time += dist / params.transport_vehicle.speed() * 60;
      }
    }
  }

  // 6. Guardar rutas
  routes_ = std::move(transport_routes);
}

std::vector<TransportRouteBuilder::TransportTask>
TransportRouteBuilder::extract_tasks(
    const std::vector<CollectionRouteBuilder::Route>& collection_routes,
    const ProblemInstance& instance) {
  std::vector<TransportTask> tasks;
  const auto& zones = instance.CollectionZones();
  const auto& distances = instance.distances();
  const size_t num_zones = zones.size();
  const double vehicle_speed = instance.parameters().collection_vehicle.speed();

  for (const auto& route : collection_routes) {
    double accumulated_time = 0.0;
    double current_demand = 0.0;

    for (size_t i = 1; i < route.path.size(); i++) {
      int from = route.path[i - 1];
      int to = route.path[i];

      // Calcular distancia y tiempo entre paradas
      double distance =
          distance_calculator_->get_distance(from, to, distances, num_zones);
      double time = distance / vehicle_speed * 60;
      accumulated_time += time;

      // Si llegamos a una SWTS (cualquier ID negativo <= -2), es una tarea de
      // transporte
      if (to <= -2) {
        TransportTask task;
        task.swts_id = to;
        task.arrival_time = accumulated_time;
        task.waste_amount = current_demand;

        tasks.push_back(task);
        current_demand = 0.0;
      } else if (to >= 0) {
        // Es una zona de recolección, sumar a la demanda actual
        current_demand += zones[to].getDemand();
      }
    }
  }

  return tasks;
}

void TransportRouteBuilder::print_report(const ProblemInstance& instance,
                                         std::ostream& os) const {
  const auto& routes = get_routes();
  const auto& params = instance.parameters();

  os << "\n=== Transport Vehicle Routes Report ===\n\n";
  os << "Configuration:\n";
  os << "  Transport Vehicles: " << params.max_vehicles << "\n";
  os << "  Vehicle Capacity: " << params.transport_vehicle.capacity()
     << " kg\n";
  os << "  Max Route Duration: "
     << params.transport_vehicle.maxDuration() / 60.0 << " hours\n";
  os << "  Vehicle Speed: " << params.transport_vehicle.speed() << " km/h\n\n";

  os << std::setw(6) << "Route" << std::setw(10) << "SWTS Visits"
     << std::setw(12) << "Distance" << std::setw(10) << "Time" << std::setw(12)
     << "Waste" << "  Path\n";
  os << std::string(60, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    int swts_visits =
        std::count_if(route.path.begin(), route.path.end(), [](int stop) {
          return stop <= -2;
        });  // Modificado para contar todas las SWTS

    os << std::setw(6) << i + 1 << std::setw(10) << swts_visits << std::setw(12)
       << std::fixed << std::setprecision(2) << route.total_distance
       << std::setw(10) << format_time(route.total_time) << std::setw(12)
       << std::setprecision(0) << route.total_waste << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        os << "L ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        os << "T" << (-stop - 1) << " ";
    }
    os << "\n";
  }

  print_statistics(routes, os);
}

void TransportRouteBuilder::print_statistics(
    const std::vector<TransportRoute>& routes,
    std::ostream& os) const {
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

#include <algorithm>
#include <numeric>

// #include "../includes/grasp.h"

void GraspConstructor::build_routes(const ProblemInstance& instance) {
  const auto& zones = instance.CollectionZones();
  const auto& distances = instance.distances();
  const auto& params = instance.parameters();
  const double vehicle_speed = params.collection_vehicle.speed();
  const double vehicle_capacity = params.collection_vehicle.capacity();
  const double max_route_time = params.collection_vehicle.maxDuration();

  std::vector<Route> routes;
  std::vector<bool> zone_assigned(zones.size(), false);
  int unassigned_zones = zones.size();

  while (unassigned_zones > 0) {
    Route current_route;

    double remaining_capacity = vehicle_capacity;
    double remaining_time = max_route_time;

    while (true) {
      // Find all candidate zones
      int last_stop = current_route.path.back();
      std::vector<CandidateZone> candidates;

      for (size_t i = 0; i < zones.size(); ++i) {
        if (!zone_assigned[i]) {
          double dist = distance_calculator_->get_distance(
              last_stop, static_cast<int>(i), distances, zones.size());
          candidates.push_back(
              {static_cast<int>(i), dist, zones[i].getDemand()});
        }
      }

      if (candidates.empty()) break;  // No more zones to assign

      // Sort candidates by distance (ascending)
      std::sort(candidates.begin(), candidates.end(),
                [](const CandidateZone& a, const CandidateZone& b) {
                  return a.distance < b.distance;
                });

      // Get Limited Restricted Candidate list (LRC)
      auto lrc = get_lrc(candidates);
      if (lrc.empty()) break;

      // Randomly select a candidate from LRC
      std::uniform_int_distribution<size_t> dist(0, lrc.size() - 1);
      const auto& selected = lrc[dist(rng)];

      // Calculate time components in minutes
      double time_to_zone = (selected.distance / vehicle_speed) * 60 +
                            zones[selected.zone_id].getTimeRecolection();
      int closest_swts = distance_calculator_->get_closest_swts(
          selected.zone_id, distances, zones.size());
      double time_to_swts =
          (distance_calculator_->get_distance(selected.zone_id, closest_swts,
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

      // Check if zone can be added
      if (selected.demand <= remaining_capacity &&
          total_time_needed <= remaining_time) {
        // Add zone to route
        current_route.path.push_back(selected.zone_id);
        current_route.total_distance += selected.distance;
        current_route.total_demand += selected.demand;
        current_route.total_time += time_to_zone;
        remaining_capacity -= selected.demand;
        remaining_time -= time_to_zone;
        zone_assigned[selected.zone_id] = true;
        unassigned_zones--;
      }
      // Check if vehicle needs to visit SWTS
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
      // Not enough time left
      else {
        break;
      }
    }

    endOfRoute(current_route, instance);

    routes.push_back(current_route);
  }

  routes_ = std::move(routes);
}

std::vector<GraspConstructor::CandidateZone> GraspConstructor::get_lrc(
    const std::vector<CandidateZone>& candidates) const {
  if (candidates.empty()) return {};

  // Calculate threshold: min_dist + α * (max_dist - min_dist)
  // For simplicity, we'll use the lrc_size to get top N candidates
  size_t n = std::min(static_cast<size_t>(lrc_size_), candidates.size());

  std::vector<CandidateZone> lrc(candidates.begin(), candidates.begin() + n);
  return lrc;
}

void GraspConstructor::print_report(const ProblemInstance& instance,
                                    std::ostream& os) const {
  const auto routes = get_routes();

  os << std::setw(6) << "Route" << std::setw(10) << "Zones" << std::setw(12)
     << "Distance" << std::setw(10) << "Time" << std::setw(12) << "Demand"
     << std::setw(12) << "Subroutes"
     << "  Path\n";
  os << std::string(70, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    os << std::setw(6) << i + 1 << std::setw(10)
       << route.path.size() - 2 - route.subroutes  // exclude depot and SWTS
       << std::setw(12) << std::fixed << std::setprecision(2)
       << route.total_distance << std::setw(10) << format_time(route.total_time)
       << std::setw(12) << std::setprecision(0) << route.total_demand
       << std::setw(12) << route.subroutes + 1 << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        os << "D ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        os << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        os << stop + 1 << " ";  // +1 to match input file numbering
    }
    os << "\n";
  }

  // Calculate summary statistics
  print_statistics(routes, os);
}

// SummaryReporter.cpp
#include <algorithm>
#include <numeric>

// #include "../includes/summaryReporter.h"

void SummaryReporter::record_instance(
    const std::vector<CollectionRouteBuilder::Route>& collection_routes,
    const std::vector<TransportRouteBuilder::TransportRoute>& transport_routes,
    double execution_time) {
  InstanceStats stats;
  stats.instance_number = instances_stats_.size() + 1;
  stats.collection_vehicles = collection_routes.size();
  stats.transport_vehicles = transport_routes.size();
  stats.execution_time = execution_time;

  // Calculate collection stats
  stats.collection_time = 0.0;
  stats.total_distance = 0.0;
  stats.total_demand = 0.0;

  for (const auto& route : collection_routes) {
    stats.collection_time += route.total_time;
    stats.total_distance += route.total_distance;
    stats.total_demand += route.total_demand;
  }

  // Calculate transport stats
  stats.transport_time = 0.0;
  stats.total_waste = 0.0;

  for (const auto& route : transport_routes) {
    stats.transport_time += route.total_time;
    stats.total_distance += route.total_distance;
    stats.total_waste += route.total_waste;
  }

  instances_stats_.push_back(stats);
}

void SummaryReporter::generate_summary_report(std::ostream& os) const {
  if (instances_stats_.empty()) {
    os << "\nNo instances processed to generate summary.\n";
    return;
  }

  // Calculate averages
  double avg_collection_vehicles, avg_transport_vehicles;
  double avg_collection_time, avg_transport_time;
  double avg_total_distance, avg_total_demand, avg_total_waste;
  double avg_execution_time;

  calculate_averages(instances_stats_, avg_collection_vehicles,
                     avg_transport_vehicles, avg_collection_time,
                     avg_transport_time, avg_total_distance, avg_total_demand,
                     avg_total_waste, avg_execution_time);

  // Print summary report
  os << "\n=============================================\n";
  os << "          RESUMEN GENERAL DE EJECUCIÓN\n";
  os << "=============================================\n\n";

  os << "Número total de instancias procesadas: " << instances_stats_.size()
     << "\n\n";

  os << "FASE DE RECOLECCIÓN:\n";
  os << "---------------------------------------------\n";
  os << std::left << std::setw(36) << "Vehículos promedio:" << std::fixed
     << std::setprecision(2) << avg_collection_vehicles << "\n";
  os << std::left << std::setw(35)
     << "Tiempo promedio:" << format_time(avg_collection_time) << "\n";
  os << std::left << std::setw(35)
     << "Demanda promedio recolectada:" << avg_total_demand << " unidades\n";
  os << std::left << std::setw(35)
     << "Distancia promedio recorrida:" << avg_total_distance << " km\n\n";

  os << "FASE DE TRANSPORTE:\n";
  os << "---------------------------------------------\n";
  os << std::left << std::setw(36)
     << "Vehículos promedio:" << avg_transport_vehicles << "\n";
  os << std::left << std::setw(35)
     << "Tiempo promedio:" << format_time(avg_transport_time) << "\n";
  os << std::left << std::setw(35)
     << "Residuos promedio transportados:" << avg_total_waste
     << " unidades\n\n";

  os << "GLOBAL:\n";
  os << "---------------------------------------------\n";
  os << std::left << std::setw(35)
     << "Tiempo promedio de ejecución:" << std::setprecision(4)
     << avg_execution_time << " segundos\n";
  os << "=============================================\n";
}

std::string SummaryReporter::format_time(double minutes) {
  int hours = static_cast<int>(minutes) / 60;
  int mins = static_cast<int>(minutes) % 60;
  int secs = static_cast<int>(minutes * 60) % 60;
  return std::to_string(hours) + "h " + std::to_string(mins) + "min " +
         std::to_string(secs) + "s";
}

void SummaryReporter::calculate_averages(
    const std::vector<InstanceStats>& stats, double& avg_collection_vehicles,
    double& avg_transport_vehicles, double& avg_collection_time,
    double& avg_transport_time, double& avg_total_distance,
    double& avg_total_demand, double& avg_total_waste,
    double& avg_execution_time) {
  avg_collection_vehicles = 0.0;
  avg_transport_vehicles = 0.0;
  avg_collection_time = 0.0;
  avg_transport_time = 0.0;
  avg_total_distance = 0.0;
  avg_total_demand = 0.0;
  avg_total_waste = 0.0;
  avg_execution_time = 0.0;

  for (const auto& stat : stats) {
    avg_collection_vehicles += stat.collection_vehicles;
    avg_transport_vehicles += stat.transport_vehicles;
    avg_collection_time += stat.collection_time;
    avg_transport_time += stat.transport_time;
    avg_total_distance += stat.total_distance;
    avg_total_demand += stat.total_demand;
    avg_total_waste += stat.total_waste;
    avg_execution_time += stat.execution_time;
  }

  size_t count = stats.size();
  avg_collection_vehicles /= count;
  avg_transport_vehicles /= count;
  avg_collection_time /= count;
  avg_transport_time /= count;
  avg_total_distance /= count;
  avg_total_demand /= count;
  avg_total_waste /= count;
  avg_execution_time /= count;
}
