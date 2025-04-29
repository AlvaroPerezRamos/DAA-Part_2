#ifndef __GREEDY_H__
#define __GREEDY_H__

#include "algorithm.h"
#include "distance-matrix.h"

/**
 * @class Greedy
 * @brief Class that implements a greedy construction algorithm
 */
class Greedy : public Algorithm {
 public:
  Greedy() = default;
  ~Greedy() = default;

  Solution Run(const Problem& problem) override;

 private:
  std::string findFarthestPoint(const Element& centroid,
                                const ElementMap& elements,
                                const DistanceMatrix& dist_matrix) const;
};

#endif  // __GREEDY_H__