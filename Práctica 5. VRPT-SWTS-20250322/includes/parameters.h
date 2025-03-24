// parameters.h

#ifndef PARAMETERS_H
#define PARAMETERS_H

#include "vehicle.h"
#include "zone.h"
#include "position.h"

struct Parameters {
  CollectionVehicles collectionVehicles;
  TransportVehicles transportVehicles;
  int maxVehicles{0};
  int maxCollectionZones{0};
  int areaWidth{0}, areaHeight{0};
  int speed{0};
  Position depotLocation;
  Position firstTransferStationLocation;
  Position secondTransferStationLocation;
  Position landfillLocation;
};

// Estructura para almacenar las tolerancias
struct Tolerances {
  int epsilon{0};
  int offset{0};
};

#endif  // PARAMETERS_H
