#include "../includes/dataVisualizer.h"

#include <filesystem>
#include <fstream>

#include "vehicle.h"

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
  out_file << params.depot.first << " " << params.depot.second << " Depot\n";
  out_file << params.transfer_station1.first << " "
           << params.transfer_station1.second << " IF\n";
  out_file << params.transfer_station2.first << " "
           << params.transfer_station2.second << " IF1\n";
  out_file << params.landfill.first << " " << params.landfill.second
           << " Dumpsite\n";

  // Write CollectionZones
  for (const auto& zone : instance.CollectionZones()) {
    out_file << zone.getPosition().first << " " << zone.getPosition().second
             << " Zone " << zone.getId() << "\n";
  }
}
