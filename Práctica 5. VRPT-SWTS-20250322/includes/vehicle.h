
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
