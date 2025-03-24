// zone.h

#ifndef ZONE_H
#define ZONE_H

#include "position.h"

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
