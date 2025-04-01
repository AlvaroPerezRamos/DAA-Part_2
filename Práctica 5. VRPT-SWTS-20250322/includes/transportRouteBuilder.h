#ifndef __TRANSPORT_ROUTE_BUILDER_H__
#define __TRANSPORT_ROUTE_BUILDER_H__

#include <algorithm>
#include <limits>
#include <map>
#include <vector>

#include "collectionRouteBuilder.h"
#include "problemInstance.h"

struct TransportTask {
  double waste_amount;  // Dh
  int swts_id;          // sh (-2 para T1, -3 para T2)
  double arrival_time;  // τh (en minutos)
};

class TransportRouteBuilder {
 public:
  struct TransportRoute {
    std::vector<int> path;
    double total_distance = 0;     // Distancia total recorrida
    double total_waste = 0;        // Residuos actuales en el vehículo
    double total_time = 0;         // Tiempo total acumulado
    double total_transported = 0;  // Residuos transportados a vertedero
  };

  /**
   * @brief Constructs transport routes based on collection routes
   * @param collection_routes Collection routes
   * @param instance Problem parameters and distances
   * @return Vector of transport routes
   */
  static std::vector<TransportRoute> construct_transport_routes(
      const std::vector<CollectionRouteBuilder::Route>& collection_routes,
      const ProblemInstance& instance);

 private:
  /**
   * @brief Extracts transport tasks from the collection routes
   * @param collection_routes Collection routes
   * @param instance Problem parameters and distances
   * @return Vector of transport tasks
   */
  static std::vector<TransportTask> extract_tasks(
      const std::vector<CollectionRouteBuilder::Route>& collection_routes,
      const ProblemInstance& instance);

  /**
   * @brief Calculates the distance between two points in the distance matrix
   * @param from Starting point
   * @param to Destination point
   * @param distances Distance matrix
   * @param num_zones Number of collection zones
   * @return Distance between the two points
   */
  static double get_distance(int from, int to, const DistanceMatrix& distances,
                             size_t num_zones);

  /**
   * @brief Implements Algorithm 3 - Selects the best vehicle for a task
   * @param vehicles Existing transport routes
   * @param task The transport task to assign
   * @param instance Problem parameters and distances
   * @return Index of selected vehicle, or -1 if no suitable vehicle found
   */
  static int select_best_vehicle(const std::vector<TransportRoute>& vehicles,
                                 const TransportTask& task,
                                 const ProblemInstance& instance);
};

#endif  // __TRANSPORT_ROUTE_BUILDER_H__
