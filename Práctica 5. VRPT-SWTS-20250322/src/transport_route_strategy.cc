// transport_route_strategy.cc
#include "transport_route_strategy.h"

#include <algorithm>
#include <iostream>

void TransportRouteStrategy::generateRoutes(
    const Parameters& parameters, const std::vector<CollectionZone>& zones) {
  std::vector<std::pair<Position, double>> tasks;
  for (const auto& zone : zones) {
    tasks.push_back({zone.getPosition(), zone.getDemand1() + zone.getDemand2()});
  }

  std::vector<std::vector<Position>> routes;
  while (!tasks.empty()) {
    std::vector<Position> route;
    double remainingCapacity = parameters.transportVehicles.capacity();
    Position currentPosition = parameters.landfillLocation;
    (void)currentPosition; // Avoid unused variable warning
    auto taskIt = tasks.begin();
    while (taskIt != tasks.end()) {
      if (taskIt->second <= remainingCapacity) {
        route.push_back(taskIt->first);
        remainingCapacity -= taskIt->second;
        taskIt = tasks.erase(taskIt);
      } else {
        ++taskIt;
      }
    }

    if (!route.empty()) {
      route.push_back(parameters.landfillLocation);
      routes.push_back(route);
    }
  }

  std::cout << "Número de rutas de transporte generadas: " << routes.size()
            << std::endl;
}
