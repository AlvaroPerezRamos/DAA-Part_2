// greedy_route_strategy.cc
#include "greedy_route_strategy.h"

#include <algorithm>
#include <cmath>
#include <iostream>

void GreedyRouteStrategy::generateRoutes(
    const Parameters& parameters, const std::vector<CollectionZone>& zones) {
  std::vector<CollectionZone> unassignedZones = zones;
  std::vector<std::vector<CollectionZone>> routes;

  while (!unassignedZones.empty()) {
    std::vector<CollectionZone> route;
    double remainingCapacity = parameters.collectionVehicles.capacity();
    double remainingTime = parameters.collectionVehicles.maxDuration();
    Position currentPosition = parameters.depotLocation;

    while (!unassignedZones.empty()) {
      auto closestZone = std::min_element(
          unassignedZones.begin(), unassignedZones.end(),
          [&currentPosition](const CollectionZone& a, const CollectionZone& b) {
            double distA =
                std::hypot(a.getPosition().first - currentPosition.first,
                           a.getPosition().second - currentPosition.second);
            double distB =
                std::hypot(b.getPosition().first - currentPosition.first,
                           b.getPosition().second - currentPosition.second);
            return distA < distB;
          });

      double requiredCapacity = closestZone->getDemand1() + closestZone->getDemand2();
      double requiredTime =
          std::hypot(closestZone->getPosition().first - currentPosition.first,
                     closestZone->getPosition().second - currentPosition.second) /
          parameters.speed;

      if (requiredCapacity <= remainingCapacity &&
          requiredTime <= remainingTime) {
        route.push_back(*closestZone);
        remainingCapacity -= requiredCapacity;
        remainingTime -= requiredTime;
        currentPosition = closestZone->getPosition();
        unassignedZones.erase(closestZone);
      } else {
        break;
      }
    }

    if (!route.empty()) {
      routes.push_back(route);
    }
  }

  std::cout << "Número de rutas generadas: " << routes.size() << std::endl;
}
