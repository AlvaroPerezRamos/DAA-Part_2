// transport_route_strategy.h
#ifndef TRANSPORT_ROUTE_STRATEGY_H
#define TRANSPORT_ROUTE_STRATEGY_H

#include "route_strategy.h"

class TransportRouteStrategy : public RouteStrategy {
 public:
  void generateRoutes(const Parameters& parameters,
                      const std::vector<CollectionZone>& zones) override;
};

#endif  // TRANSPORT_ROUTE_STRATEGY_H
