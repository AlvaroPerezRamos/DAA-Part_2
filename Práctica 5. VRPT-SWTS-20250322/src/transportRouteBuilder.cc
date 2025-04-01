#include "../includes/transportRouteBuilder.h"

#include <algorithm>
#include <map>
#include <numeric>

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
    double travel_time =
        get_distance(last_stop, task.swts_id, distances, num_zones) /
        params.transport_vehicle.speed() * 60;

    // Check conditions (a)-(c):
    // (a) Time window: vehicle can arrive before task's arrival time
    // (b) Capacity constraint
    // (c) Total route duration constraint
    if (travel_time <= (task.arrival_time - last_arrival) &&
        (vehicle.total_waste + task.waste_amount <=
         params.transport_vehicle.capacity())) {
      // Calculate return time to landfill for duration check
      double return_time =
          get_distance(task.swts_id, -1, distances, num_zones) /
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

std::vector<TransportRouteBuilder::TransportRoute>
TransportRouteBuilder::construct_transport_routes(
    const std::vector<CollectionRouteBuilder::Route>& collection_routes,
    const ProblemInstance& instance) {
  const auto& params = instance.parameters();
  const auto& distances = instance.distances();
  const size_t num_zones = instance.CollectionZones().size();

  // 1. Extraer tareas y acumular residuos por SWTS
  auto tasks = extract_tasks(collection_routes, instance);
  if (tasks.empty()) {
    return {};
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
            get_distance(last_stop, task.swts_id, distances, num_zones) /
            params.transport_vehicle.speed() * 60;

        // Verificar restricciones
        if (travel_time <= (task.arrival_time - route.total_time) &&
            (route.total_waste + task.waste_amount <=
             params.transport_vehicle.capacity())) {
          route.path.push_back(task.swts_id);
          route.total_distance +=
              get_distance(route.path[route.path.size() - 2], task.swts_id,
                           distances, num_zones);
          route.total_waste += task.waste_amount;
          route.total_time += travel_time;
          assigned = true;
        }
      }

      // Verificar si necesita ir al vertedero
      if (assigned && route.total_waste >=
                          (params.transport_vehicle.capacity() - min_waste)) {
        double dist = get_distance(route.path.back(), -1, distances, num_zones);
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
        new_route.total_distance =
            get_distance(-1, task.swts_id, distances, num_zones);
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
        double dist = get_distance(route.path.back(), -1, distances, num_zones);
        route.path.push_back(-1);
        route.total_distance += dist;
        route.total_time += dist / params.transport_vehicle.speed() * 60;
      }
    }
  }

  return transport_routes;
}

std::vector<TransportTask> TransportRouteBuilder::extract_tasks(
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
      double distance = get_distance(from, to, distances, num_zones);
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

double TransportRouteBuilder::get_distance(int from, int to,
                                           const DistanceMatrix& distances,
                                           size_t num_zones) {

  size_t from_idx = (from >= 0)    ? static_cast<size_t>(from)
                    : (from == -1) ? num_zones
                                   :  // depot
                        (from <= -2) ? num_zones + 1 + (-from - 2)
                                     :  // SWTS: -2 -> idx 0, -3 -> idx 1, etc.
                        num_zones;      // default to depot if invalid

  size_t to_idx = (to >= 0)    ? static_cast<size_t>(to)
                  : (to == -1) ? num_zones
                  : (to <= -2) ? num_zones + 1 + (-to - 2)
                               : num_zones;

  return distances[from_idx][to_idx];
}
