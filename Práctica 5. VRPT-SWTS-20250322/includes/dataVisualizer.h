#ifndef __DATA_VISUALIZER_H__
#define __DATA_VISUALIZER_H__

#include <iostream>
#include <string>

#include "problemInstance.h"

/**
 * @brief Data visualization generator
 */
class DataVisualizer {
 public:
  static void generate_map_data(
      const ProblemInstance& instance,
      const std::string& filename_prefix = "map_data");
};

#endif  // __DATA_VISUALIZER_H__