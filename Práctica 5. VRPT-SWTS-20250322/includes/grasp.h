#ifndef __GRASP_CONSTRUCTOR_H__
#define __GRASP_CONSTRUCTOR_H__

#include <memory>
#include <random>
#include <vector>

#include "routeBuilder.h"
#include "transportRouteBuilder.h"
#include "distanceService.h"
#include "problemInstance.h"

class GraspConstructor : public RouteBuilder {
 public:
  using Route = RouteBuilder::Route;
  GraspConstructor(std::unique_ptr<DistanceService> calculator, int lrc_size,
                   int randomness = 1)
      : RouteBuilder(std::move(calculator)),
        lrc_size_(lrc_size),
        randomness_(randomness) {}

  void build_routes(const ProblemInstance& instance) override;
  void print_report(const ProblemInstance& instance,
                    std::ostream& os = std::cout) const override;
  const std::vector<Route>& get_routes() const { return routes_; }

 private:
  std::vector<Route> routes_;
  int lrc_size_;
  int randomness_;  // 0 = deterministic (Greedy), 1 = random (GRASP)

  struct CandidateZone {
    int zone_id;
    double distance;
    double demand;
  };
  std::vector<CandidateZone> get_lrc(
      const std::vector<CandidateZone>& candidates) const;
  std::mt19937 rng{std::random_device{}()};
};

#endif  // __GRASP_CONSTRUCTOR_H__
