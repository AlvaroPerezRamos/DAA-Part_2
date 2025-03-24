// route_strategy.h
#ifndef ROUTE_STRATEGY_H
#define ROUTE_STRATEGY_H

#include <vector>
#include "parameters.h"
#include "zone.h"

class RouteStrategy {
 public:
  virtual void generateRoutes(const Parameters& parameters, 
                              const std::vector<CollectionZone>& zones) = 0;
  virtual ~RouteStrategy() = default;
};

#endif // ROUTE_STRATEGY_H
