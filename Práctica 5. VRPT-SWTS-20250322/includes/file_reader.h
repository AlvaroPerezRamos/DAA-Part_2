// file_reader.h

#ifndef FILE_READER_H
#define FILE_READER_H

#include <fstream>
#include <vector>

#include "parameters.h"
#include "zone.h"
#include "vehicle.h"

// Funciones para leer desde el archivo
Parameters readParameters(std::ifstream& file);
Tolerances readTolerances(std::ifstream& file);
std::vector<CollectionZone> readCollectionZones(std::ifstream& file);

#endif  // FILE_READER_H
