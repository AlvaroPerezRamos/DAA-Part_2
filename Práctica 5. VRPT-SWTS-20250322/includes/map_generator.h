// map_generator.h

#ifndef MAP_GENERATOR_H
#define MAP_GENERATOR_H

#include <vector>

#include "parameters.h"
#include "zone.h"

void generateMapData(const Parameters& parameters,
                     const std::vector<CollectionZone>& collectionZones,
                     int i = 0);

#endif  // MAP_GENERATOR_H