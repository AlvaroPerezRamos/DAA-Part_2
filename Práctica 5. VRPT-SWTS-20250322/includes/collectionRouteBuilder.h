/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file collectionRouteBuilder.h
 * @brief Definition of the DataVisualizer class
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */
#ifndef __COLLECTION_ROUTE_BUILDER_H__
#define __COLLECTION_ROUTE_BUILDER_H__

#include "routeBuilder.h"

class CollectionRouteBuilder : public RouteBuilder {
 public:
  struct Route {
    std::vector<int> path;
    double total_distance;
    double total_demand;
    double total_time;
    int subroutes;
  };

  CollectionRouteBuilder(std::unique_ptr<DistanceService> calculator)
      : RouteBuilder(std::move(calculator)) {}

  void build_routes(const ProblemInstance& instance) override;
  void print_report(const ProblemInstance& instance,
                    std::ostream& os = std::cout) const override;

  const std::vector<Route>& get_routes() const { return routes_; }

 private:
  std::vector<Route> routes_;
};

#endif  // __COLLECTION_ROUTE_BUILDER_H__