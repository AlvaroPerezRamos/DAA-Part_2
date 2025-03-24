// greedy_route_strategy.h
#ifndef GREEDY_ROUTE_STRATEGY_H
#define GREEDY_ROUTE_STRATEGY_H

#include "route_strategy.h"

class GreedyRouteStrategy : public RouteStrategy {
 public:
  void generateRoutes(const Parameters& parameters,
                      const std::vector<CollectionZone>& zones) override;
};

#endif  // GREEDY_ROUTE_STRATEGY_H
