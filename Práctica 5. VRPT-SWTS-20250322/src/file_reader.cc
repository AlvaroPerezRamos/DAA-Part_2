// file_reader.cc

#include <sstream>
#include <stdexcept>

#include "file_reader.h"

Parameters readParameters(std::ifstream& file) {
  int maxDurationCollection{0}, maxDurationTransport{0};
  int collectionCapacity{0}, transportCapacity{0};
  Parameters parameters;
  std::string line;

  file.clear();
  file.seekg(0, std::ios::beg);

  while (std::getline(file, line)) {
    if (std::isalpha(line[0])) {
      std::istringstream iss(line);
      std::string parameter;
      iss >> parameter;

      if (parameter == "L1") {
        iss >> maxDurationCollection;
        parameters.collectionVehicles = CollectionVehicles(
            maxDurationCollection, parameters.collectionVehicles.capacity());
      } else if (parameter == "L2") {
        iss >> maxDurationTransport;
        parameters.transportVehicles = TransportVehicles(
            maxDurationTransport, parameters.transportVehicles.capacity());
      } else if (parameter == "num_vehicles") {
        iss >> parameters.maxVehicles;
      } else if (parameter == "num_zones") {
        iss >> parameters.maxCollectionZones;
      } else if (parameter == "Lx") {
        iss >> parameters.areaWidth;
      } else if (parameter == "Ly") {
        iss >> parameters.areaHeight;
      } else if (parameter == "Q1") {
        iss >> collectionCapacity;
        parameters.collectionVehicles = CollectionVehicles(
            parameters.collectionVehicles.maxDuration(), collectionCapacity);
      } else if (parameter == "Q2") {
        iss >> transportCapacity;
        parameters.transportVehicles = TransportVehicles(
            parameters.transportVehicles.maxDuration(), transportCapacity);
      } else if (parameter == "V") {
        iss >> parameters.speed;
      } else if (parameter == "Depot") {
        iss >> parameters.depotLocation.first >>
            parameters.depotLocation.second;
      } else if (parameter == "IF") {
        iss >> parameters.firstTransferStationLocation.first >>
            parameters.firstTransferStationLocation.second;
      } else if (parameter == "IF1") {
        iss >> parameters.secondTransferStationLocation.first >>
            parameters.secondTransferStationLocation.second;
      } else if (parameter == "Dumpsite") {
        iss >> parameters.landfillLocation.first >>
            parameters.landfillLocation.second;
      }
    }
  }
  return parameters;
}

Tolerances readTolerances(std::ifstream& file) {
  Tolerances tolerances;
  std::string line;

  file.clear();
  file.seekg(0, std::ios::beg);

  while (std::getline(file, line)) {
    if (std::isalpha(line[0])) {
      std::istringstream iss(line);
      std::string parameter;
      iss >> parameter;

      if (parameter == "epsilon") {
        iss >> tolerances.epsilon;
      } else if (parameter == "offset") {
        iss >> tolerances.offset;
      }
    }
  }
  return tolerances;
}

std::vector<CollectionZone> readCollectionZones(std::ifstream& file) {
  std::vector<CollectionZone> collectionZones;
  std::string line;

  file.clear();
  file.seekg(0, std::ios::beg);

  while (std::getline(file, line)) {
    if (std::isalpha(line[0])) continue;
    CollectionZone zone;
    int id;
    Position position;
    double demand1, demand2;
    std::istringstream iss(line);
    if (!(iss >> id >> position.first >> position.second >> demand1 >>
          demand2)) {
      throw std::runtime_error(
          "Error: Formato incorrecto en la línea de zona de recolección.");
    }
    zone = CollectionZone(id, position, demand1, demand2);
    collectionZones.push_back(zone);
  }
  return collectionZones;
}
