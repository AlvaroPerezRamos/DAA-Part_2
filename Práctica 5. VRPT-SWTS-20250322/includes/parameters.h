// parameters.h

#ifndef PARAMETERS_H
#define PARAMETERS_H

#include <memory>
#include "vehicle.h"
#include "zone.h"
#include "position.h"

/**
 * @brief Problem parameters and locations
 */
struct ProblemParameters {
  CollectionVehicle collection_vehicle;
  TransportVehicle transport_vehicle;
  int max_vehicles{0};
  int max_zones{0};
  int area_width{0}, area_height{0};
  Position depot;
  Position transfer_station1;
  Position transfer_station2;
  Position landfill;
};

// Estructura para almacenar las tolerancias
struct Tolerances {
  int epsilon{0};
  int offset{0};
};

#endif  // PARAMETERS_H
