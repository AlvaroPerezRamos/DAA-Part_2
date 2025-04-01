// Position.h
#ifndef POSITION_H
#define POSITION_H

#include <utility>

using Position = std::pair<double, double>;

#endif  // POSITION_H

// vehicle.h
#ifndef __VEHICLE_H__
#define __VEHICLE_H__

#include <string>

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
   * @param speed - Speed of the vehicle
   */
  Vehicle(int maxDuration, int capacity, int speed)
      : maxDuration_(maxDuration), capacity_(capacity), speed_(speed) {}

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

  /**
   * @brief Get the speed of the vehicle
   * @return int - Speed of the vehicle
   */
  int speed() const { return speed_; }

  /**
   * @brief Get the type of the vehicle
   * @return std::string - Type of the vehicle
   */
  virtual std::string type() const = 0;

 private:
  int maxDuration_;
  int capacity_;
  int speed_;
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
   * @param speed - Speed of the Collection vehicle (CV)
   */
  CollectionVehicles(int maxDuration, int capacity, int speed)
      : Vehicle(maxDuration, capacity, speed) {}
};

/**
 * @brief Collection vehicle specialization
 */
class CollectionVehicle : public Vehicle {
 public:
  CollectionVehicle() = default;
  CollectionVehicle(int maxDuration, int capacity, int speed)
      : Vehicle(maxDuration, capacity, speed) {}
  /**
   * @brief Get the type of the vehicle
   * @return std::string - Type of the vehicle
   */
  std::string type() const override { return "Collection"; }
};

/**
 * @brief Transport vehicle specialization
 */
class TransportVehicle : public Vehicle {
 public:
  TransportVehicle() = default;
  TransportVehicle(int maxDuration, int capacity, int speed)
      : Vehicle(maxDuration, capacity, speed) {}
  std::string type() const override { return "Transport"; }
};

#endif  // __VEHICLE_H__

// colection_zone.h   
#ifndef __COLLECTION_ZONE_H__
#define __COLLECTION_ZONE_H__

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
   * @param demand - Demand of the zone D2-D1
   */
  CollectionZone(int id, Position position, double demand)
      : id(id), position(position), demand(demand) {}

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
   * @brief Get the demand of the zone
   * @return double - Demand of the zone for the first type of waste
   */
  double getDemand() const { return demand; }

 private:
  int id{0};
  Position position = {0.0, 0.0};
  double demand{0.0};
};

#endif  // __COLLECTION_ZONE_H__

// parameters.h
#ifndef __PARAMETERS_H__
#define __PARAMETERS_H__

#include <memory>
#include <vector>

// #include "colection_zone.h"
// #include "position.h"
// #include "vehicle.h"
#include "soloidWasteTransferesStation.h"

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
  std::vector<SWTS> transfer_stations;
  Position landfill;
};

// Estructura para almacenar las tolerancias
struct Tolerances {
  int epsilon{0};
  int offset{0};
};

#endif  // PARAMETERS_H

#ifndef __PROBLEM_INSTANCE_H__
#define __PROBLEM_INSTANCE_H__

#include <iostream>
#include <vector>

// #include "parameters.h"
// #include "colection_zone.h"
/**
 * @brief Distance matrix type
 */
using DistanceMatrix = std::vector<std::vector<double>>;

/**
 * @brief Problem instance data
 */
class ProblemInstance {
 public:
  /**
   * @brief Default constructor for ProblemInstance
   */
  ProblemInstance() = default;
  /**
   * @brief Construct a new Problem Instance object
   * @param params - Problem parameters
   * @param CollectionZones - Collection zones
   */
  ProblemInstance(ProblemParameters params,
                  std::vector<CollectionZone> CollectionZones)
      : params_(std::move(params)), zones_(std::move(CollectionZones)) {
    calculate_distance_matrix();
  }

  /**
   * @brief Get the problem parameters
   * @return const ProblemParameters& - Problem parameters
   * @note This function returns a reference to the problem parameters
   */
  const ProblemParameters& parameters() const noexcept { return params_; }

  /**
   * @brief Get the collection zones
   * @return const std::vector<CollectionZone>& - Collection zones
   * @note This function returns a reference to the collection zones
   */
  const std::vector<CollectionZone>& CollectionZones() const noexcept {
    return zones_;
  }

  /**
   * @brief Get the distance matrix
   * @return const DistanceMatrix& - Distance matrix
   * @note This function returns a reference to the distance matrix
   */
  const DistanceMatrix& distances() const noexcept { return distance_matrix_; }

  /**
   * @brief Print the distance matrix
   * @param os - Output stream
   * @note This function prints the distance matrix to the output stream
   */
  void print_distance_matrix(std::ostream& os = std::cout) const;

 private:
  /**
   * @brief Calculate the distance matrix
   * @note This function calculates the distance matrix using the collection
   * zones
   */
  void calculate_distance_matrix();

  ProblemParameters params_;
  std::vector<CollectionZone> zones_;
  DistanceMatrix distance_matrix_;
};

#endif  // __PROBLEM_INSTANCE_H__

#ifndef __PROBLEM_READER_H__
#define __PROBLEM_READER_H__

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// #include "parameters.h"
// #include "problemInstance.h"

/**
 * @brief File reader utility class
 */
class ProblemReader {
 public:
  /**
   * @brief Read a problem instance from a file
   * @param filename - Name of the file to read
   * @return ProblemInstance - Problem instance read from the file
   */
  static ProblemInstance read_from_file(const std::string& filename);

  /**
   * @brief Read multiple problem instances from a directory
   * @param dir - Directory containing the problem files
   * @return std::vector<ProblemInstance> - Vector of problem instances read
   * from the directory
   */
  static std::vector<ProblemInstance> read_from_directory(
      const std::string& dir, std::vector<std::string>& filenames);

 private:
  /**
   * @brief Read parameters from a file
   * @param file - Input file stream
   * @return ProblemParameters - Problem parameters read from the file
   */
  static ProblemParameters read_parameters(std::ifstream& file);

  /**
   * @brief Read tolerances from a file
   * @param file - Input file stream
   * @return Tolerances - Tolerances read from the file
   */
  static Tolerances read_tolerances(std::ifstream& file);

  /**
   * @brief Read collection zones from a file
   * @param file - Input file stream
   * @return std::vector<CollectionZone> - Vector of collection zones read from
   * the file
   */
  static std::vector<CollectionZone> read_zones(std::ifstream& file);
};

#endif  // __PROBLEM_READER_H__

#ifndef __DATA_VISUALIZER_H__
#define __DATA_VISUALIZER_H__

#include <iostream>
#include <string>

// #include "problemInstance.h"

/**
 * @brief Data visualization generator
 */
class DataVisualizer {
 public:
  /**
   * @brief Generate map data for the problem instance
   * @param instance - Problem instance to generate data for
   * @param filename_prefix - Prefix for the output files
   */
  static void generate_map_data(
      const ProblemInstance& instance,
      const std::string& filename_prefix = "map_data");
};

#endif  // __DATA_VISUALIZER_H__

// CollectionRouteBuilder.h
#ifndef __COLLECTION_ROUTE_BUILDER_H__
#define __COLLECTION_ROUTE_BUILDER_H__

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

// #include "problemInstance.h"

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

#ifndef __TRANSPORT_ROUTE_BUILDER_H__
#define __TRANSPORT_ROUTE_BUILDER_H__

#include <algorithm>
#include <limits>
#include <map>
#include <vector>

// #include "collectionRouteBuilder.h"
// #include "problemInstance.h"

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

// ProblemInstance.cpp
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

// #include "../includes/problemInstance.h"

void ProblemInstance::calculate_distance_matrix() {
  const size_t num_zones = zones_.size();
  const size_t num_swts = params_.transfer_stations.size();
  const size_t total_locations =
      num_zones + 1 + num_swts + 1;  // zones + depot + SWTSs + landfill

  distance_matrix_.resize(total_locations,
                          std::vector<double>(total_locations, 0.0));

  auto calculate_distance = [](const Position& a, const Position& b) {
    const double dx = a.first - b.first;
    const double dy = a.second - b.second;
    return std::sqrt(dx * dx + dy * dy);
  };

  // Calcular distancias entre zonas
  for (size_t i = 0; i < num_zones; ++i) {
    for (size_t j = i + 1; j < num_zones; ++j) {
      distance_matrix_[i][j] = distance_matrix_[j][i] =
          calculate_distance(zones_[i].getPosition(), zones_[j].getPosition());
    }
  }

  // Índices de referencia
  const size_t depot_idx = num_zones;
  const size_t landfill_idx = num_zones + 1 + num_swts;

  // Zonas a depot y landfill
  for (size_t i = 0; i < num_zones; ++i) {
    distance_matrix_[i][depot_idx] = distance_matrix_[depot_idx][i] =
        calculate_distance(zones_[i].getPosition(), params_.depot);

    distance_matrix_[i][landfill_idx] = distance_matrix_[landfill_idx][i] =
        calculate_distance(zones_[i].getPosition(), params_.landfill);
  }

  // Zonas a SWTS
  for (size_t i = 0; i < num_zones; ++i) {
    for (size_t s = 0; s < num_swts; ++s) {
      size_t swts_idx = num_zones + 1 + s;
      distance_matrix_[i][swts_idx] = distance_matrix_[swts_idx][i] =
          calculate_distance(zones_[i].getPosition(),
                             params_.transfer_stations[s].getPosition());
    }
  }

  // Depot a SWTS y landfill
  for (size_t s = 0; s < num_swts; ++s) {
    size_t swts_idx = num_zones + 1 + s;
    distance_matrix_[depot_idx][swts_idx] =
        distance_matrix_[swts_idx][depot_idx] = calculate_distance(
            params_.depot, params_.transfer_stations[s].getPosition());
  }
  distance_matrix_[depot_idx][landfill_idx] =
      distance_matrix_[landfill_idx][depot_idx] =
          calculate_distance(params_.depot, params_.landfill);

  // SWTS entre sí y a landfill
  for (size_t s1 = 0; s1 < num_swts; ++s1) {
    size_t swts1_idx = num_zones + 1 + s1;

    // A landfill
    distance_matrix_[swts1_idx][landfill_idx] =
        distance_matrix_[landfill_idx][swts1_idx] = calculate_distance(
            params_.transfer_stations[s1].getPosition(), params_.landfill);

    // Entre SWTS
    for (size_t s2 = s1 + 1; s2 < num_swts; ++s2) {
      size_t swts2_idx = num_zones + 1 + s2;
      distance_matrix_[swts1_idx][swts2_idx] =
          distance_matrix_[swts2_idx][swts1_idx] =
              calculate_distance(params_.transfer_stations[s1].getPosition(),
                                 params_.transfer_stations[s2].getPosition());
    }
  }
}

void ProblemInstance::print_distance_matrix(std::ostream& os) const {
  const size_t numZones = zones_.size();
  const size_t num_swts = params_.transfer_stations.size();
  const size_t totalLocations =
      numZones + 1 + num_swts + 1;  // zones + depot + SWTSs + landfill

  os << "\nMatriz de distancias entre zonas y ubicaciones clave:\n";

  // Cabecera
  os << "Desde A \\ Hasta B |";
  for (size_t i = 1; i <= numZones; ++i) {
    if (i < 10) {
      os << std::setw(11) << "Zona 0" + std::to_string(i) << " |";
    } else {
      os << std::setw(11) << "Zona " + std::to_string(i) << " |";
    }
  }
  os << std::setw(11) << "Depot" << " |";
  for (size_t i = 0; i < num_swts; ++i) {
    if (i < 10) {
      os << std::setw(11) << "IF 0" + std::to_string(i) << " |";
    } else {
      os << std::setw(11) << "IF " + std::to_string(i) << " |";
    }
  }
  os << std::setw(11) << "Landfill" << " |";
  os << std::endl;

  // Filas de datos
  for (size_t i = 0; i < totalLocations; ++i) {
    // Línea divisoria antes de cada fila
    os << "+" << std::string(17, '-') << "+";
    for (size_t j = 0; j < totalLocations; ++j) {
      os << std::string(12, '-') << "+";
    }
    os << std::endl;

    // Etiqueta de la fila
    if (i < numZones) {
      if (i < 9) {
        os << "Zona 0" << i + 1 << std::setw(12) << "|";
      } else {
        os << "Zona " << i + 1 << std::setw(12) << "|";
      }
    } else if (i == numZones) {
      os << "Depot" << std::setw(14) <<"|";
    } else if (i < numZones + 1 + num_swts) {
      if ((i - numZones - 1) < 10) {
        os << "IF 0" << (i - numZones - 1) << std::setw(14) << "|";
      } else {
        os << "IF" << std::setw(2) << (i - numZones - 1) << std::setw(15) << "|";
      }
    } else {
      os << "Landfill" << std::setw(11) << "|";
    }

    // Contenido de la fila
    for (size_t j = 0; j < totalLocations; ++j) {
      if (i == j) {
        os << std::setw(11) << "0.0" << " |";
      } else {
        os << std::setw(11) << std::fixed << std::setprecision(2)
           << distance_matrix_[i][j] << " |";
      }
    }
    os << std::endl;
  }

  // Línea divisoria inferior
  os << "+" << std::string(17, '-') << "+";
  for (size_t i = 0; i < totalLocations; ++i) {
    os << std::string(12, '-') << "+";
  }
  os << std::endl;
}

// ProblemReader.cpp
#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <utility>

// #include "../includes/problemReader.h"
// #include "../includes/vehicle.h"

ProblemInstance ProblemReader::read_from_file(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Could not open file: " + filename);
  }

  auto params = read_parameters(file);
  auto tolerances =
      read_tolerances(file);  // Currently unused but read for completeness
  auto zones = read_zones(file);

  return ProblemInstance(std::move(params), std::move(zones));
}

std::vector<ProblemInstance> ProblemReader::read_from_directory(
    const std::string& dir_path, std::vector<std::string>& filenames) {
  std::vector<ProblemInstance> instances;

  for (const auto& entry : std::filesystem::directory_iterator(dir_path)) {
    if (entry.is_regular_file()) {
      try {
        filenames.push_back(entry.path().string());
        instances.push_back(read_from_file(entry.path().string()));
      } catch (const std::exception& e) {
        std::cerr << "Warning: Could not process file " << entry.path() << ": "
                  << e.what() << "\n";
      }
    }
  }

  return instances;
}

ProblemParameters ProblemReader::read_parameters(std::ifstream& file) {
  ProblemParameters parameters;
  int maxDurationCollection{0}, maxDurationTransport{0};
  int collectionCapacity{0}, transportCapacity{0};
  int speed{0};
  std::string line;
  // Mapeo de parámetros a funciones lambda para asignar valores
  std::unordered_map<std::string, std::function<void(std::istringstream&)>>
      parameterMap = {
          {"L1",
           [&](std::istringstream& iss) { iss >> maxDurationCollection; }},
          {"L2", [&](std::istringstream& iss) { iss >> maxDurationTransport; }},
          {"num_vehicles",
           [&](std::istringstream& iss) { iss >> parameters.max_vehicles; }},
          {"num_zones",
           [&](std::istringstream& iss) { iss >> parameters.max_zones; }},
          {"Lx",
           [&](std::istringstream& iss) { iss >> parameters.area_width; }},
          {"Ly",
           [&](std::istringstream& iss) { iss >> parameters.area_height; }},
          {"Q1", [&](std::istringstream& iss) { iss >> collectionCapacity; }},
          {"Q2", [&](std::istringstream& iss) { iss >> transportCapacity; }},
          {"V", [&](std::istringstream& iss) { iss >> speed; }},
          {"Depot",
           [&](std::istringstream& iss) {
             iss >> parameters.depot.first >> parameters.depot.second;
           }},
          {"Dumpsite", [&](std::istringstream& iss) {
             iss >> parameters.landfill.first >> parameters.landfill.second;
           }}};

  while (std::getline(file, line)) {
    if (line.empty() || !std::isalpha(line[0]))
      continue;  // Evita líneas vacías y datos inválidos

    std::istringstream iss(line);
    std::string parameter;
    iss >> parameter;

    // Manejo especial para IF
    if (parameter.find("IF") == 0) {
      Position pos;
      iss >> pos.first >> pos.second;

      // Asignar ID automático (-2, -3, -4, etc.)
      int id = parameters.transfer_stations.size();
      parameters.transfer_stations.emplace_back(id, pos);
      continue;
    }

    auto it = parameterMap.find(parameter);
    if (it != parameterMap.end()) {
      it->second(iss);  // Ejecuta la función correspondiente
    }
  }

  // Crear objetos de vehículos después de leer los parámetros
  parameters.collection_vehicle =
      CollectionVehicle(maxDurationCollection, collectionCapacity, speed);
  parameters.transport_vehicle =
      TransportVehicle(maxDurationTransport, transportCapacity, speed);
  // Asignar los vehículos a los parámetros

  return parameters;
}

Tolerances ProblemReader::read_tolerances(std::ifstream& file) {
  Tolerances tolerances;
  std::string line;

  file.clear();
  file.seekg(0);

  while (std::getline(file, line)) {
    if (line.empty() || !std::isalpha(line[0])) continue;

    std::istringstream iss(line);
    std::string param;
    iss >> param;

    if (param == "epsilon")
      iss >> tolerances.epsilon;
    else if (param == "offset")
      iss >> tolerances.offset;
  }

  return tolerances;
}

std::vector<CollectionZone> ProblemReader::read_zones(std::ifstream& file) {
  std::vector<CollectionZone> zones;
  std::string line;

  file.clear();
  file.seekg(0);

  while (std::getline(file, line)) {
    if (line.empty() || std::isalpha(line[0])) continue;

    std::istringstream iss(line);
    int id;
    Position pos;
    double demand1, demand2;

    if (!(iss >> id >> pos.first >> pos.second >> demand1 >> demand2)) {
      throw std::runtime_error("Invalid zone data format");
    }

    zones.emplace_back(id, pos, demand2 - demand1);
  }

  return zones;
}

// DataVisualizer.cpp
#include <filesystem>
#include <fstream>

// #include "../includes/dataVisualizer.h"
// #include "../includes/vehicle.h"

void DataVisualizer::generate_map_data(const ProblemInstance& instance,
                                       const std::string& filename_prefix) {
  namespace fs = std::filesystem;

  // Create output directory if it doesn't exist
  const std::string output_dir = "data";
  if (!fs::exists(output_dir)) {
    fs::create_directory(output_dir);
  }

  // Generate a unique filename if multiple instances are visualized
  const std::string filename = output_dir + "/" + filename_prefix + ".txt";

  std::ofstream out_file(filename);
  if (!out_file) {
    throw std::runtime_error("Could not open file for writing: " + filename);
  }

  const auto& params = instance.parameters();

  // Write key locations
  for (const auto& swts : params.transfer_stations) {
    out_file << swts.getPosition().first << " " << swts.getPosition().second
             << " IF" << swts.getId() << "\n";
  }
  out_file << params.landfill.first << " " << params.landfill.second
           << " Dumpsite\n";

  // Write CollectionZones
  for (const auto& zone : instance.CollectionZones()) {
    out_file << zone.getPosition().first << " " << zone.getPosition().second
             << " Zone " << zone.getId() << "\n";
  }
}

// CollectionRouteBuilder.cpp
#include <algorithm>
#include <limits>

// #include "../includes/collectionRouteBuilder.h"

std::vector<CollectionRouteBuilder::Route> CollectionRouteBuilder::build_routes(
    const ProblemInstance& instance) {
  const auto& zones = instance.CollectionZones();
  const auto& distances = instance.distances();
  const auto& params = instance.parameters();
  const double vehicle_speed = params.collection_vehicle.speed();
  const double vehicle_capacity = params.collection_vehicle.capacity();
  const double max_route_time =
      params.collection_vehicle.maxDuration();  // in minutes
  
  std::vector<Route> routes;
  std::vector<bool> zone_assigned(zones.size(), false);
  int unassigned_zones = zones.size();

  // Step 1: Initialize new route (Algorithm 1 lines 3-6)
  while (unassigned_zones > 0) {
    Route current_route;
    current_route.path.push_back(-1);  // Start at depot
    current_route.total_distance = 0;
    current_route.total_demand = 0;
    current_route.total_time = 0;
    current_route.subroutes = 0;

    double remaining_capacity = vehicle_capacity;
    double remaining_time = max_route_time;

    // Step 2: Assign collection zones (Algorithm 1 lines 7-25)
    while (true) {
      // Find closest unassigned zone to last stop (Algorithm 1 line 8)
      int last_stop = current_route.path.back();
      int closest_zone = -1;
      double min_distance = std::numeric_limits<double>::max();

      for (size_t i = 0; i < zones.size(); ++i) {
        if (!zone_assigned[i]) {
          double dist = get_distance(last_stop, static_cast<int>(i), distances,
                                     zones.size());
          if (dist < min_distance) {
            min_distance = dist;
            closest_zone = static_cast<int>(i);
          }
        }
      }

      if (closest_zone == -1) break;  // No more zones to assign

      // Calculate time components in minutes (Algorithm 1 line 9)
      double time_to_zone = (min_distance / vehicle_speed) * 60;
      int closest_swts =
          get_closest_swts(closest_zone, distances, zones.size());
      double time_to_swts =
          (get_distance(closest_zone, closest_swts, distances, zones.size()) /
           vehicle_speed) *
          60;
      double time_to_depot =
          (get_distance(closest_swts, -1, distances, zones.size()) /
           vehicle_speed) *
          60;
      double total_time_needed = time_to_zone + time_to_swts + time_to_depot;

      if (total_time_needed > max_route_time) {
        throw std::runtime_error(
            "Route exceeds maximum time limit. Adjust parameters.");
      }

      // Check if zone can be added (Algorithm 1 lines 10-15)
      if (zones[closest_zone].getDemand() <= remaining_capacity &&
          total_time_needed <= remaining_time) {
        // Add zone to route
        current_route.path.push_back(closest_zone);
        current_route.total_distance += min_distance;
        current_route.total_demand += zones[closest_zone].getDemand();
        current_route.total_time += time_to_zone;
        remaining_capacity -= zones[closest_zone].getDemand();
        remaining_time -= time_to_zone;
        zone_assigned[closest_zone] = true;
        unassigned_zones--;
      }
      // Check if vehicle needs to visit SWTS (Algorithm 1 lines 16-20)
      else if (total_time_needed <= remaining_time) {
        closest_swts = get_closest_swts(last_stop, distances, zones.size());
        double dist_to_swts =
            get_distance(last_stop, closest_swts, distances, zones.size());
        double time_to_swts = (dist_to_swts / vehicle_speed) * 60;

        current_route.path.push_back(closest_swts);
        current_route.total_distance += dist_to_swts;
        current_route.total_time += time_to_swts;
        remaining_time -= time_to_swts;
        remaining_capacity = vehicle_capacity;
        current_route.subroutes++;
      }
      // Not enough time left (Algorithm 1 lines 21-23)
      else {
        break;
      }
    }

    // Step 3: Finalize route (Algorithm 1 lines 26-31)
    if (current_route.path.back() != -1) {  // If not already at depot
      // If last stop isn't a SWTS, go to closest SWTS first
      if (current_route.path.back() != -2 && current_route.path.back() != -3) {
        int closest_swts = get_closest_swts(current_route.path.back(),
                                            distances, zones.size());
        double dist_to_swts = get_distance(
            current_route.path.back(), closest_swts, distances, zones.size());
        double time_to_swts = (dist_to_swts / vehicle_speed) * 60;

        current_route.path.push_back(closest_swts);
        current_route.total_distance += dist_to_swts;
        current_route.total_time += time_to_swts;
      }

      // Return to depot
      double dist_to_depot =
          get_distance(current_route.path.back(), -1, distances, zones.size());
      double time_to_depot = (dist_to_depot / vehicle_speed) * 60;

      current_route.path.push_back(-1);
      current_route.total_distance += dist_to_depot;
      current_route.total_time += time_to_depot;
    }

    routes.push_back(current_route);
  }

  return routes;
}

double CollectionRouteBuilder::get_distance(int from, int to,
                                            const DistanceMatrix& distances,
                                            size_t num_zones) {
  const size_t num_swts =
      distances.size() - num_zones - 2;  // -2 for depot and landfill

  size_t from_idx = (from >= 0)    ? static_cast<size_t>(from)
                    : (from == -1) ? num_zones
                                   :  // depot
                        (from <= -2) ? num_zones + 1 + (-from - 2)
                                     :  // SWTS: -2 -> idx 0, -3 -> idx 1, etc.
                        num_zones;      // default to depot if invalid

  size_t to_idx = (to >= 0)    ? static_cast<size_t>(to)
                  : (to == -1) ? num_zones
                  : (to <= -2) ? num_zones + 1 + (-to - 2)
                               : num_zones;

  return distances[from_idx][to_idx];
}

int CollectionRouteBuilder::get_closest_swts(int from,
                                             const DistanceMatrix& distances,
                                             size_t num_zones) {
  const size_t num_swts = distances.size() - num_zones - 2;
  if (num_swts == 0) return -1;  // no SWTS available

  double min_dist = std::numeric_limits<double>::max();
  int closest_swts = -1;

  // Check all SWTS stations
  for (size_t i = 0; i < num_swts; ++i) {
    double dist =
        get_distance(from, -2 - static_cast<int>(i), distances, num_zones);
    if (dist < min_dist) {
      min_dist = dist;
      closest_swts = -2 - static_cast<int>(i);
    }
  }

  return closest_swts;
}

// TransportRouteBuilder.cpp
#include <algorithm>
#include <map>
#include <numeric>

// #include "../includes/transportRouteBuilder.h"

int TransportRouteBuilder::select_best_vehicle(
    const std::vector<TransportRoute>& vehicles, 
    const TransportTask& task,
    const ProblemInstance& instance) {
  const auto& params = instance.parameters();
  const auto& distances = instance.distances();
  const size_t num_zones = instance.CollectionZones().size();

  int best_vehicle = -1;
  double best_insertion_cost = std::numeric_limits<double>::max();

  for (size_t i = 0; i < vehicles.size(); ++i) {
    const auto& vehicle = vehicles[i];

    // Get last stop and arrival time
    int last_stop = vehicle.path.back();
    double last_arrival = vehicle.total_time;

    // Calculate insertion cost (time to reach SWTS from last stop)
    double travel_time =
        get_distance(last_stop, task.swts_id, distances, num_zones) /
        params.transport_vehicle.speed() * 60;

    // Check conditions (a)-(c):
    // (a) Time window: vehicle can arrive before task's arrival time
    // (b) Capacity constraint
    // (c) Total route duration constraint
    if (travel_time <= (task.arrival_time - last_arrival) &&
        (vehicle.total_waste + task.waste_amount <=
         params.transport_vehicle.capacity())) {
      // Calculate return time to landfill for duration check
      double return_time =
          get_distance(task.swts_id, -1, distances, num_zones) /
          params.transport_vehicle.speed() * 60;
      double total_route_time = vehicle.total_time + travel_time + return_time;
      
      if (total_route_time > params.transport_vehicle.maxDuration()) {
        throw std::runtime_error(
            "Route exceeds maximum time limit. Adjust parameters.");
      }
      // Check if total route time is within vehicle's max duration
      if (total_route_time <= params.transport_vehicle.maxDuration()) {
        // Cost is simply the travel time (could be modified with other factors)
        double insertion_cost = travel_time;

        if (insertion_cost < best_insertion_cost) {
          best_insertion_cost = insertion_cost;
          best_vehicle = i;
        }
      }
    }
  }

  return best_vehicle;
}

std::vector<TransportRouteBuilder::TransportRoute>
TransportRouteBuilder::construct_transport_routes(
    const std::vector<CollectionRouteBuilder::Route>& collection_routes,
    const ProblemInstance& instance) {
  const auto& params = instance.parameters();
  const auto& distances = instance.distances();
  const size_t num_zones = instance.CollectionZones().size();

  // 1. Extraer tareas y acumular residuos por SWTS
  auto tasks = extract_tasks(collection_routes, instance);
  if (tasks.empty()) {
    return {};
  }

  // Calcular residuos totales por SWTS
  std::map<int, double> swts_waste;
  for (const auto& task : tasks) {
    swts_waste[task.swts_id] += task.waste_amount;
  }

  // 2. Ordenar tareas por tiempo de llegada
  std::sort(tasks.begin(), tasks.end(),
            [](const TransportTask& a, const TransportTask& b) {
              return a.arrival_time < b.arrival_time;
            });

  // 3. Inicializar variables
  std::vector<TransportRoute> transport_routes;
  double min_waste = std::numeric_limits<double>::max();
  for (const auto& task : tasks) {
    if (task.waste_amount < min_waste) {
      min_waste = task.waste_amount;
    }
  }

  // 4. Procesar cada tarea
  for (const auto& task : tasks) {
    bool assigned = false;

    // Usar select_best_vehicle para encontrar vehículo óptimo
    int best_vehicle_idx =
        select_best_vehicle(transport_routes, task, instance);

    if (best_vehicle_idx != -1) {
      auto& route = transport_routes[best_vehicle_idx];
      int last_stop = route.path.back();

      // Si ya estamos en este SWTS, no movemos el vehículo
      if (last_stop == task.swts_id) {
        route.total_waste += task.waste_amount;
        assigned = true;
      } else {
        // Calcular tiempo de viaje (si no estamos ya en el SWTS)
        double travel_time =
            get_distance(last_stop, task.swts_id, distances, num_zones) /
            params.transport_vehicle.speed() * 60;

        // Verificar restricciones
        if (travel_time <= (task.arrival_time - route.total_time) &&
            (route.total_waste + task.waste_amount <=
             params.transport_vehicle.capacity())) {
          route.path.push_back(task.swts_id);
          route.total_distance +=
              get_distance(route.path[route.path.size() - 2], task.swts_id,
                           distances, num_zones);
          route.total_waste += task.waste_amount;
          route.total_time += travel_time;
          assigned = true;
        }
      }

      // Verificar si necesita ir al vertedero
      if (assigned && route.total_waste >=
                          (params.transport_vehicle.capacity() - min_waste)) {
        double dist = get_distance(route.path.back(), -1, distances, num_zones);
        route.path.push_back(-1);
        route.total_distance += dist;
        route.total_time += dist / params.transport_vehicle.speed() * 60;
      }
    }

    if (!assigned) {
      // Crear nueva ruta de transporte
      TransportRoute new_route;
      new_route.path.push_back(-1);  // Comienza en vertedero

      // Solo mover si no estamos ya en el SWTS destino
      if (-1 != task.swts_id) {
        new_route.path.push_back(task.swts_id);
        new_route.total_distance =
            get_distance(-1, task.swts_id, distances, num_zones);
        new_route.total_time =
            new_route.total_distance / params.transport_vehicle.speed() * 60;
      }

      new_route.total_waste = task.waste_amount;
      transport_routes.push_back(new_route);
    }
  }

  // 5. Asegurar que todas las rutas terminan en el vertedero
  for (auto& route : transport_routes) {
    if (route.path.back() != -1) {
      // Solo mover si no estamos ya en el vertedero
      if (route.path.back() != -1) {
        double dist = get_distance(route.path.back(), -1, distances, num_zones);
        route.path.push_back(-1);
        route.total_distance += dist;
        route.total_time += dist / params.transport_vehicle.speed() * 60;
      }
    }
  }

  return transport_routes;
}

std::vector<TransportTask> TransportRouteBuilder::extract_tasks(
    const std::vector<CollectionRouteBuilder::Route>& collection_routes,
    const ProblemInstance& instance) {
  std::vector<TransportTask> tasks;
  const auto& zones = instance.CollectionZones();
  const auto& distances = instance.distances();
  const size_t num_zones = zones.size();
  const double vehicle_speed = instance.parameters().collection_vehicle.speed();

  for (const auto& route : collection_routes) {
    double accumulated_time = 0.0;
    double current_demand = 0.0;

    for (size_t i = 1; i < route.path.size(); i++) {
      int from = route.path[i - 1];
      int to = route.path[i];

      // Calcular distancia y tiempo entre paradas
      double distance = get_distance(from, to, distances, num_zones);
      double time = distance / vehicle_speed * 60;
      accumulated_time += time;

      // Si llegamos a una SWTS (cualquier ID negativo <= -2), es una tarea de
      // transporte
      if (to <= -2) {
        TransportTask task;
        task.swts_id = to;
        task.arrival_time = accumulated_time;
        task.waste_amount = current_demand;

        tasks.push_back(task);
        current_demand = 0.0;
      } else if (to >= 0) {
        // Es una zona de recolección, sumar a la demanda actual
        current_demand += zones[to].getDemand();
      }
    }
  }

  return tasks;
}

double TransportRouteBuilder::get_distance(int from, int to,
                                           const DistanceMatrix& distances,
                                           size_t num_zones) {
  const size_t num_swts =
      distances.size() - num_zones - 2;  // -2 for depot and landfill

  size_t from_idx = (from >= 0)    ? static_cast<size_t>(from)
                    : (from == -1) ? num_zones
                                   :  // depot
                        (from <= -2) ? num_zones + 1 + (-from - 2)
                                     :  // SWTS: -2 -> idx 0, -3 -> idx 1, etc.
                        num_zones;      // default to depot if invalid

  size_t to_idx = (to >= 0)    ? static_cast<size_t>(to)
                  : (to == -1) ? num_zones
                  : (to <= -2) ? num_zones + 1 + (-to - 2)
                               : num_zones;

  return distances[from_idx][to_idx];
}

#include <iomanip>
#include <iostream>

// #include "../includes/collectionRouteBuilder.h"
// #include "../includes/dataVisualizer.h"
// #include "../includes/problemReader.h"
// #include "../includes/transportRouteBuilder.h"
// #include "../includes/vehicle.h"

/**
 * @brief Convert minutes to "Xh Ymin" format
 * @param minutes - Total time in minutes
 * @return std::string - Formatted time string
 */
std::string format_time(double minutes) {
  int hours = static_cast<int>(minutes) / 60;
  int mins = static_cast<int>(minutes) % 60;
  return std::to_string(hours) + "h " + std::to_string(mins) + "min";
}

/**
 * @brief Print help message
 */
void print_help() {
  std::cout
      << "Usage:\n"
      << "  Single file processing: ./program <input_file> [-o output_prefix]\n"
      << "  Batch processing:       ./program --batch <directory>\n"
      << "  Help:                   ./program --help\n\n"
      << "Options:\n"
      << "  -o output_prefix  Specify prefix for output files\n"
      << "  --batch           Process all files in directory\n"
      << "  --help            Show this help message\n";
}

/**
 * @brief Print the route report
 * @param routes - Vector of routes
 * @param instance - Problem instance
 */
void print_route_report(
    const std::vector<CollectionRouteBuilder::Route>& routes,
    const ProblemInstance& instance) {
  const auto& zones = instance.CollectionZones();
  const auto& params = instance.parameters();

  std::cout << "\n=== Collection Vehicle Routes Report ===\n\n";
  std::cout << "Configuration:\n";
  std::cout << "  Zones: " << zones.size() << "\n";
  std::cout << "  Collection Vehicles: " << params.max_vehicles << "\n";
  std::cout << "  Vehicle Capacity: " << params.collection_vehicle.capacity()
            << " units\n";
  std::cout << "  Max Route Duration: "
            << params.collection_vehicle.maxDuration() / 60.0 << " hours\n";
  std::cout << "  Vehicle Speed: " << params.collection_vehicle.speed()
            << " km/h\n\n";

  std::cout << std::setw(6) << "Route" << std::setw(10) << "Zones"
            << std::setw(12) << "Distance" << std::setw(10) << "Time"
            << std::setw(12) << "Demand" << std::setw(12) << "Subroutes"
            << "  Path\n";
  std::cout << std::string(70, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    std::cout << std::setw(6) << i + 1 << std::setw(10)
              << route.path.size() - 2 -
                     route.subroutes  // exclude depot and SWTS
              << std::setw(12) << std::fixed << std::setprecision(2)
              << route.total_distance << std::setw(10)
              << format_time(route.total_time) << std::setw(12)
              << std::setprecision(0) << route.total_demand << std::setw(12)
              << route.subroutes << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        std::cout << "D ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        std::cout << "T" << (-stop - 1) << " ";  // T0, T1, T2, etc.
      else
        std::cout << stop + 1 << " ";  // +1 to match input file numbering
    }
    std::cout << "\n";
  }

  // Calculate summary statistics
  double total_distance = 0.0;
  double total_demand = 0.0;
  double total_time = 0.0;
  int total_subroutes = 0;

  for (const auto& route : routes) {
    total_distance += route.total_distance;
    total_demand += route.total_demand;
    total_time += route.total_time;
    total_subroutes += route.subroutes;
  }

  std::cout << "\nSummary:\n";
  std::cout << "  Total routes: " << routes.size() << "\n";
  std::cout << "  Total distance: " << total_distance << " km\n";
  std::cout << "  Total demand collected: " << total_demand << " units\n";
  std::cout << "  Total time: " << format_time(total_time) << "\n";
  std::cout << "  Total subroutes: " << total_subroutes << "\n";
}

/**
 * Print demand report
 * @param zones - Collection zones
 * @param capacity_vehicle - Total capacity of the vehicle
 */
void print_demand_report(const std::vector<CollectionZone>& zones,
                         double capacity_vehicle) {
  double summary_demand = 0;
  std::cout << "\n=== Demand Report ===\n";
  std::cout << "Max capacity: " << capacity_vehicle << " units\n";
  std::cout << "Demand per zone:\n";

  for (const auto& zone : zones) {
    std::cout << "Zone " << zone.getId() << ": " << zone.getDemand()
              << " units\n";
    summary_demand += zone.getDemand();
  }
  std::cout << "========================================\n";
  std::cout << "Total demand: " << summary_demand << " units\n";
  std::cout << "Total number of zones: " << zones.size() << "\n";
  std::cout << "Total number of Subroutes expected: "
            << std::ceil(summary_demand / capacity_vehicle) << "\n";
  std::cout << "========================================\n";
}

/**
 * @brief Extract instance number from filename
 */
int extract_instance_number(const std::string& filename) {
  size_t instance_pos = filename.find("instance");
  if (instance_pos == std::string::npos) return 0;

  size_t dot_pos = filename.find(".", instance_pos);
  if (dot_pos == std::string::npos) return 0;

  std::string number_str =
      filename.substr(instance_pos + 8, dot_pos - (instance_pos + 8));
  try {
    return std::stoi(number_str);
  } catch (...) {
    return 0;
  }
}

void print_transport_report(
    const std::vector<TransportRouteBuilder::TransportRoute>& routes,
    const ProblemInstance& instance) {
  const auto& params = instance.parameters();

  std::cout << "\n=== Transport Vehicle Routes Report ===\n\n";
  std::cout << "Configuration:\n";
  std::cout << "  Transport Vehicles: " << params.max_vehicles << "\n";
  std::cout << "  Vehicle Capacity: " << params.transport_vehicle.capacity()
            << " units\n";
  std::cout << "  Max Route Duration: "
            << params.transport_vehicle.maxDuration() / 60.0 << " hours\n";
  std::cout << "  Vehicle Speed: " << params.transport_vehicle.speed()
            << " km/h\n\n";

  std::cout << std::setw(6) << "Route" << std::setw(10) << "SWTS Visits"
            << std::setw(12) << "Distance" << std::setw(10) << "Time"
            << std::setw(12) << "Waste" << "  Path\n";
  std::cout << std::string(60, '-') << "\n";

  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& route = routes[i];
    int swts_visits =
        std::count_if(route.path.begin(), route.path.end(), [](int stop) {
          return stop <= -2;
        });  // Modificado para contar todas las SWTS

    std::cout << std::setw(6) << i + 1 << std::setw(10) << swts_visits
              << std::setw(12) << std::fixed << std::setprecision(2)
              << route.total_distance << std::setw(10)
              << format_time(route.total_time) << std::setw(12)
              << std::setprecision(0) << route.total_waste << "  ";

    for (int stop : route.path) {
      if (stop == -1)
        std::cout << "L ";
      else if (stop <= -2)  // Para todas las estaciones de transferencia
        std::cout << "T" << (-stop - 1) << " ";
    }
    std::cout << "\n";
  }

  // Calculate summary statistics
  double total_distance = 0.0;
  double total_waste = 0.0;
  double total_time = 0.0;
  int total_swts_visits = 0;

  for (const auto& route : routes) {
    total_distance += route.total_distance;
    total_waste += route.total_waste;
    total_time += route.total_time;
    total_swts_visits +=
        std::count_if(route.path.begin(), route.path.end(),
                      [](int stop) { return stop == -2 || stop == -3; });
  }

  std::cout << "\nSummary:\n";
  std::cout << "  Total routes: " << routes.size() << "\n";
  std::cout << "  Total distance: " << total_distance << " km\n";
  std::cout << "  Total waste transported: " << total_waste << " units\n";
  std::cout << "  Total time: " << format_time(total_time) << "\n";
  std::cout << "  Total SWTS visits: " << total_swts_visits << "\n";
}

/**
 * @brief Main function
 */
int main(int argc, char* argv[]) {
  if (argc < 2 || std::string(argv[1]) == "--help") {
    print_help();
    return 0;
  }

  try {
    if (std::string(argv[1]) == "--batch" || std::string(argv[1]) == "-b") {
      if (argc < 3) {
        std::cerr << "Error: Please specify directory for batch processing\n";
        return 1;
      }

      std::vector<std::string> filenames;
      auto instances = ProblemReader::read_from_directory(argv[2], filenames);

      for (size_t i = 0; i < instances.size(); ++i) {
        const auto& instance = instances[i];
        const auto& filename = filenames[i];
        std::cout << "\n========================================\n";
        std::cout << "\nProcessing file: " << filename << "\n";
        std::cout << "========================================\n";
        print_demand_report(
            instance.CollectionZones(),
            instance.parameters().collection_vehicle.capacity());

        int instance_num = extract_instance_number(filename);
        std::string prefix = "map_data" + std::to_string(instance_num);

        DataVisualizer::generate_map_data(instance, prefix);

        std::cout << "\nDistance Matrix:\n";
        std::cout << "========================================\n";
        instance.print_distance_matrix();

        auto routes = CollectionRouteBuilder::build_routes(instance);
        print_route_report(routes, instance);

        auto transport_routes =
            TransportRouteBuilder::construct_transport_routes(routes,
                                                              instances[i]);
        print_transport_report(transport_routes, instances[i]);
      }
    } else {
      // Single file processing
      std::string filename = argv[1];
      int instance_num = extract_instance_number(filename);
      std::string output_prefix;

      if (argc > 3 && std::string(argv[2]) == "-o") {
        output_prefix = argv[3];
      } else {
        output_prefix = "map_data" + std::to_string(instance_num);
      }
      auto instance = ProblemReader::read_from_file(filename);
      print_demand_report(instance.CollectionZones(),
                          instance.parameters().collection_vehicle.capacity());
      std::cout << "\nProcessing file: " << filename;

      std::cout << "\n";

      DataVisualizer::generate_map_data(instance, output_prefix);

      std::cout << "\nDistance Matrix:\n";
      std::cout << "========================================\n";
      instance.print_distance_matrix();

      auto routes = CollectionRouteBuilder::build_routes(instance);
      print_route_report(routes, instance);

      auto transport_routes =
          TransportRouteBuilder::construct_transport_routes(routes, instance);
      print_transport_report(transport_routes, instance);
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
