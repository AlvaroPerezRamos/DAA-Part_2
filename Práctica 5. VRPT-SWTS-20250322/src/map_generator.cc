// map_generator.cc

#include <filesystem>
#include <fstream>
#include <iostream>

#include "map_generator.h"

void generateMapData(const Parameters& parameters,
                     const std::vector<CollectionZone>& collectionZones,
                     int i) {
  std::filesystem::create_directory("data");
  std::string fileName = "data/map_data" + std::to_string(i) + ".txt";
  std::ofstream dataFile(fileName);
  if (!dataFile.is_open()) {
    std::cerr << "Error: No se pudo abrir el archivo " << fileName << std::endl;
    return;
  }

  // Escribir coordenadas
  dataFile << parameters.depotLocation.first << " "
           << parameters.depotLocation.second << " Depot" << std::endl;
  dataFile << parameters.firstTransferStationLocation.first << " "
           << parameters.firstTransferStationLocation.second << " IF"
           << std::endl;
  dataFile << parameters.secondTransferStationLocation.first << " "
           << parameters.secondTransferStationLocation.second << " IF1"
           << std::endl;
  dataFile << parameters.landfillLocation.first << " "
           << parameters.landfillLocation.second << " Dumpsite" << std::endl;

  // Escribir zonas de recolección
  for (const auto& zone : collectionZones) {
    dataFile << zone.getPosition().first << " " << zone.getPosition().second
             << " zone " << zone.getId() << std::endl;
  }
  dataFile.close();
}
