#ifndef POSITION_H
#define POSITION_H

#include <utility>

using Position = std::pair<double, double>;

#endif  // POSITION_H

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

#ifndef __SOLIDWASTETRANSFERSTATION_H__
#define __SOLIDWASTETRANSFERSTATION_H__

// #include "position.h"

class SWTS {
 public:
  SWTS() = default;
  SWTS(int id, Position position) : id(id), position(position) {}

  int getId() const { return id; }
  Position getPosition() const { return position; }

 private:
  int id{0};
  Position position = {0.0, 0.0};
};

#endif  // __SOLIDWASTETRANSFERSTATION_H__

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
  CollectionZone(int id, Position position, double collection_time,
                 double demand)
      : id_(id),
        position_(position),
        collection_time_(collection_time),
        demand_(demand) {}

  /**
   * @brief Get the id of the zone
   * @return int - Id of the zone
   */
  int getId() const { return id_; }

  /**
   * @brief Get the position of the zone
   * @return Position - Position of the zone
   */
  Position getPosition() const { return position_; }

  /**
   * @brief Get the time of recolection of the zone
   * @return double - Time of recolection of the zone
   */
  double getTimeRecolection() const { return collection_time_; }

  /**
   * @brief Get the demand of the zone
   * @return double - Demand of the zone for the first type of waste
   */
  double getDemand() const { return demand_; }

 private:
  int id_{0};
  Position position_ = {0.0, 0.0};
  double collection_time_{0.0};  // Tiempo de recolección
  double demand_{0.0};
};

#endif  // __COLLECTION_ZONE_H__

#ifndef __PARAMETERS_H__
#define __PARAMETERS_H__

#include <memory>
#include <vector>

// #include "collectionZone.h"
// #include "position.h"
// #include "soloidWasteTransferesStation.h"
// #include "vehicle.h"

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

#endif  // __PARAMETERS_H__

#ifndef __DISTANCE_SERVICE_H__
#define __DISTANCE_SERVICE_H__

#include <vector>

// #include "position.h"

class DistanceService {
 public:
  virtual ~DistanceService() = default;
  virtual double calculate_distance(const Position& a,
                                    const Position& b) const = 0;
  virtual double get_distance(int from, int to,
                              const std::vector<std::vector<double>>& distances,
                              size_t num_zones) const = 0;
  virtual int get_closest_swts(
      int from, const std::vector<std::vector<double>>& distances,
      size_t num_zones) const = 0;
};

class EuclideanDistanceService : public DistanceService {
 public:
  double calculate_distance(const Position& a,
                            const Position& b) const override;
  double get_distance(int from, int to,
                      const std::vector<std::vector<double>>& distances,
                      size_t num_zones) const override;
  int get_closest_swts(int from,
                       const std::vector<std::vector<double>>& distances,
                       size_t num_zones) const override;
};

#endif  // __DISTANCE_SERVICE_H__

#ifndef __PROBLEM_INSTANCE_H__
#define __PROBLEM_INSTANCE_H__

#include <iostream>
#include <vector>

// #include "collectionZone.h"
// #include "parameters.h"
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
