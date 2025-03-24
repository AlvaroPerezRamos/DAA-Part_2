/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file vehicle.h
 * @brief Definición de las clases para representar vehículos
 * @version 1.0
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */

#ifndef __VEHICLE_H__
#define __VEHICLE_H__

/**
 * @brief Abstrac class to represent vehicles
 */
class Vehicle {
 public:
  /**
   * @brief Default constructor for Vehicle
   */
  Vehicle() = default;
  /**
   * @brief Construct a new Vehicle object
   * @param maxDuration - Maximum duration of the vehicle on the road
   * @param capacity - Capacity of the vehicle
   */
  Vehicle(int maxDuration, int capacity)
      : maxDuration_(maxDuration), capacity_(capacity) {}

  /**
   * @brief Get the maximum duration of the vehicle
   * @return int - Maximum duration of the vehicle
   */
  int maxDuration() const { return maxDuration_; }

  /**
   * @brief Get the capacity of the vehicle
   * @return int - Capacity of the vehicle
   */
  int capacity() const { return capacity_; }

 private:
  int maxDuration_;
  int capacity_;
};

/**
 * @brief Class to represent Collection vehicles
 */
class CollectionVehicles : public Vehicle {
 public:
  /**
   * @brief Default constructor for CollectionVehicles
   */
  CollectionVehicles() = default;

  /**
   * @brief Construct a new Collection Vehicles object
   * @param maxDuration - Maximum duration of the vehicle on the road
   * @param capacity - Capacity of the Collection vehicle (CV)
   */
  CollectionVehicles(int maxDuration, int capacity)
      : Vehicle(maxDuration, capacity) {}
};

/**
 * @brief Class to represent Transport vehicles
 */
class TransportVehicles : public Vehicle {
 public:
  /**
   * @brief Default constructor for TransportVehicles
   */
  TransportVehicles() = default;

  /**
   * @brief Construct a new Transport Vehicles object
   * @param maxDuration - Maximum duration of the vehicle on the road
   * @param capacity - Capacity of the Transport vehicle (TV)
   */
  TransportVehicles(int maxDuration, int capacity)
      : Vehicle(maxDuration, capacity) {}
};

#endif  // __VEHICLE_H__


// Position.h
#ifndef POSITION_H
#define POSITION_H

#include <utility>

using Position = std::pair<double, double>;

#endif  // POSITION_H
// zone.h

#ifndef ZONE_H
#define ZONE_H

// #include "position.h"

class CollectionZone {
 public:
  /**
   * @brief Default constructor for CollectionZone
   */
  CollectionZone() = default;

  /**
   * @brief Construct a new Collection Zone object
   * @param id - Id of the zone
   * @param position - Position of the zone
   * @param demand1 - Demand of the zone for the first type of waste
   * @param demand2 - Demand of the zone for the second type of waste
   */
  CollectionZone(int id, Position position, double demand1, double demand2)
      : id(id), position(position), demand1(demand1), demand2(demand2) {}

  /**
   * @brief Get the id of the zone
   * @return int - Id of the zone
   */
  int getId() const { return id; }

  /**
   * @brief Get the position of the zone
   * @return Position - Position of the zone
   */
  Position getPosition() const { return position; }

  /**
   * @brief Get the demand of the zone for the first type of waste
   * @return double - Demand of the zone for the first type of waste
   */
  double getDemand1() const { return demand1; }

  /**
   * @brief Get the demand of the zone for the second type of waste
   * @return double - Demand of the zone for the second type of waste
   */
  double getDemand2() const { return demand2; }

 private:
  int id{0};
  Position position = {0.0, 0.0};
  double demand1{0.0};
  double demand2{0.0};
};

#endif  // ZONE_H

// parameters.h

#ifndef PARAMETERS_H
#define PARAMETERS_H

// #include "vehicle.h"
// #include "zone.h"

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

// map_generator.h

#ifndef MAP_GENERATOR_H
#define MAP_GENERATOR_H

#include <vector>

// #include "parameters.h"
// #include "zone.h"

void generateMapData(const Parameters& parameters,
                     const std::vector<CollectionZone>& collectionZones,
                     int i = 0);

#endif  // MAP_GENERATOR_H

// file_reader.h

#ifndef FILE_READER_H
#define FILE_READER_H

#include <fstream>
#include <vector>

// #include "parameters.h"
// #include "vehicle.h"
// #include "zone.h"

// Funciones para leer desde el archivo
Parameters readParameters(std::ifstream& file);
Tolerances readTolerances(std::ifstream& file);
CollectionZone readCollectionZones(std::ifstream& file);

#endif  // FILE_READER_H

// map_generator.cc

#include <filesystem>
#include <fstream>
#include <iostream>

// #include "map_generator.h"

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
             << " Zone " << zone.getId() << std::endl;
  }
  dataFile.close();
}

// file_reader.cc

#include <sstream>
#include <stdexcept>

// #include "file_reader.h"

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

CollectionZone readCollectionZones(std::ifstream& file) {
  CollectionZone zone;
  std::string line;

  file.clear();
  file.seekg(0, std::ios::beg);

  while (std::getline(file, line)) {
    if (std::isalpha(line[0])) continue;
    std::istringstream iss(line);
    int id;
    Position position;
    double demand1, demand2;
    if (!(iss >> id >> position.first >> position.second >> demand1 >>
          demand2)) {
      throw std::runtime_error("Error en la lectura de las zonas de recolección");
    }
    zone = CollectionZone(id, position, demand1, demand2);
  }
  return zone;
}

/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file main.cc
 * @brief Implementación de la función principal del programa
 * @version 1.3
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */

// main.cc

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

// #include "file_reader.h"
// #include "map_generator.h"
// #include "parameters.h"
// #include "zone.h"

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Uso: " << argv[0] << " <archivo_entrada>" << std::endl;
    return 1;
  }

  std::string mode = argv[1];
  std::vector<CollectionZone> collectionZones;
  if (mode == "-b" || mode == "--bulk") {
    namespace fs = std::filesystem;
    std::string directory_path = argv[2];
    int i = 0;
    for (const auto& entry : fs::directory_iterator(directory_path)) {
      if (entry.is_regular_file()) {
        std::ifstream fileStream(entry.path());
        if (!fileStream.is_open()) {
          std::cerr << "Error: No se pudo abrir el archivo " << entry.path()
                    << std::endl;
          continue;
        }
        try {
          Parameters parameters = readParameters(fileStream);
          Tolerances tolerances = readTolerances(fileStream);
          CollectionZone zone = readCollectionZones(fileStream);
          collectionZones.push_back(zone);
          fileStream.close();
          generateMapData(parameters, collectionZones, i++);
        } catch (const std::exception& e) {
          std::cerr << "Error: " << e.what() << std::endl;
        }
      }
    }
  } else {
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
      std::cerr << "Error: No se pudo abrir el archivo " << argv[1]
                << std::endl;
      return 1;
    }
    try {
      Parameters parameters = readParameters(file);
      Tolerances tolerances = readTolerances(file);
      CollectionZone zone = readCollectionZones(file);
      collectionZones.push_back(zone);
      file.close();
      generateMapData(parameters, collectionZones);
    } catch (const std::exception& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      return 1;
    }
  }

  return 0;
}
