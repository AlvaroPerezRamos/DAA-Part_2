#include "../includes/preparations.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

// #include "../includes/distanceService.h"

double EuclideanDistanceService::calculate_distance(const Position& a,
                                                    const Position& b) const {
  const double dx = a.first - b.first;
  const double dy = a.second - b.second;
  return std::sqrt(dx * dx + dy * dy);
}

double EuclideanDistanceService::get_distance(
    int from, int to, const std::vector<std::vector<double>>& distances,
    size_t num_zones) const {
  size_t from_idx = (from >= 0)    ? static_cast<size_t>(from)
                    : (from == -1) ? num_zones                    // depot
                    : (from <= -2) ? num_zones + 1 + (-from - 2)  // SWTS
                                   : num_zones;  // default to depot if invalid

  size_t to_idx = (to >= 0)    ? static_cast<size_t>(to)
                  : (to == -1) ? num_zones
                  : (to <= -2) ? num_zones + 1 + (-to - 2)
                               : num_zones;

  return distances[from_idx][to_idx];
}

int EuclideanDistanceService::get_closest_swts(
    int from, const std::vector<std::vector<double>>& distances,
    size_t num_zones) const {
  const size_t num_swts = distances.size() - num_zones - 2;
  if (num_swts == 0) return -1;  // no SWTS available

  double min_dist = std::numeric_limits<double>::max();
  int closest_swts = -1;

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
      os << "Depot" << std::setw(14) << "|";
    } else if (i < numZones + 1 + num_swts) {
      if ((i - numZones - 1) < 10) {
        os << "IF 0" << (i - numZones - 1) << std::setw(14) << "|";
      } else {
        os << "IF" << std::setw(2) << (i - numZones - 1) << std::setw(15)
           << "|";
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
    double collection_time, demand;

    if (!(iss >> id >> pos.first >> pos.second >> collection_time >> demand)) {
      throw std::runtime_error("Invalid zone data format");
    }

    zones.emplace_back(id, pos, collection_time, demand);
  }

  return zones;
}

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
