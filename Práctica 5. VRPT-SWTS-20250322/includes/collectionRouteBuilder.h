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

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

#include "problemInstance.h"

class CollectionRouteBuilder {
 public:
  /**
   * @brief Structure to represent a route
   */
  struct Route {
    std::vector<int> path;  // -1: depot, -2: SWTS1, -3: SWTS2, >=0: zone IDs
    double total_distance;
    double total_demand;
    double total_time;
    int subroutes;
  };

  /**
   * @brief Build routes for the given problem instance
   * @param instance - Problem instance to build routes for
   * @return std::vector<Route> - Vector of routes built
   */
  static std::vector<Route> build_routes(const ProblemInstance& instance);

 private:
  /**
   * @brief Calculate the distance matrix for the given problem instance
   * @param instance - Problem instance to calculate distances for
   * @return DistanceMatrix - Distance matrix calculated
   */
  static double get_distance(int from, int to, const DistanceMatrix& distances,
                             size_t num_zones);

  /**
   * @brief Get the closest SWTS for a given zone
   * @param from - Zone ID
   * @param distances - Distance matrix
   * @param num_zones - Number of zones
   * @return int - ID of the closest SWTS
   */
  static int get_closest_swts(int from, const DistanceMatrix& distances,
                              size_t num_zones);
};

#endif  // __COLLECTION_ROUTE_BUILDER_H__
