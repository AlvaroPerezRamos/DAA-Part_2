#include "../includes/problemReader.h"

#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <utility>

#include "../includes/vehicle.h"

namespace {
const std::string DEPOT_KEY = "Depot";
const std::string IF_KEY = "IF";
const std::string IF1_KEY = "IF1";
const std::string DUMPSITE_KEY = "Dumpsite";
}  // namespace

/**
 * @brief Read a problem instance from a file
 * @param filename - Name of the file to read
 * @return ProblemInstance - Problem instance read from the file
 * @throws std::runtime_error if the file cannot be opened or if the data
 */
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

/**
 * @brief Read multiple problem instances from a directory
 * @param dir_path - Directory containing the problem files
 * @param filenames - Vector to store the names of the files read
 * @return std::vector<ProblemInstance> - Vector of problem instances read from the directory
 * @throws std::runtime_error if a file cannot be processed 
 */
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

/**
 * @brief Read parameters from a file
 * @param file - Input file stream
 * @return ProblemParameters - Problem parameters read from the file
 * @throws std::runtime_error if the data format is invalid
 */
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

/**
 * @brief Read tolerances from a file
 * @param file - Input file stream
 * @return Tolerances - Tolerances read from the file
 */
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

/**
 * @brief Read collection zones from a file
 * @param file - Input file stream
 * @return std::vector<CollectionZone> - Vector of collection zones read from the file
 * @throws std::runtime_error if the data format is invalid
 */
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