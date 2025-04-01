#ifndef __DISTANCE_SERVICE_H__
#define __DISTANCE_SERVICE_H__

#include <vector>

#include "position.h"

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
