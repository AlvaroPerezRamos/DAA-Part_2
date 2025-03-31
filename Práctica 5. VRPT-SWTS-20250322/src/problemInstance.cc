#include "../includes/problemInstance.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

void ProblemInstance::calculate_distance_matrix() {
  const size_t total_locations = zones_.size() + 4;  // zones + 4 key locations
  distance_matrix_.resize(total_locations,
                          std::vector<double>(total_locations, 0.0));

  // Lambda for calculating distance between two positions
  auto calculate_distance = [](const Position& a, const Position& b) {
    const double dx = a.first - b.first;
    const double dy = a.second - b.second;
    return std::sqrt(dx * dx + dy * dy);
  };

  // Calculate distances between zones
  for (size_t i = 0; i < zones_.size(); ++i) {
    for (size_t j = 0; j < zones_.size(); ++j) {
      if (i != j) {
        distance_matrix_[i][j] = calculate_distance(zones_[i].getPosition(),
                                                    zones_[j].getPosition());
      }
    }
  }

  // Key locations in order: depot, transfer_station1, transfer_station2,
  // landfill
  std::vector<Position> key_locations = {
      params_.depot, params_.transfer_station1, params_.transfer_station2,
      params_.landfill};

  // Calculate distances between zones and key locations
  for (size_t i = 0; i < zones_.size(); ++i) {
    for (size_t k = 0; k < key_locations.size(); ++k) {
      distance_matrix_[i][zones_.size() + k] =
          calculate_distance(zones_[i].getPosition(), key_locations[k]);
      distance_matrix_[zones_.size() + k][i] =
          distance_matrix_[i][zones_.size() + k];
    }
  }

  // Calculate distances between key locations
  for (size_t i = 0; i < key_locations.size(); ++i) {
    for (size_t j = 0; j < key_locations.size(); ++j) {
      if (i != j) {
        distance_matrix_[zones_.size() + i][zones_.size() + j] =
            calculate_distance(key_locations[i], key_locations[j]);
      }
    }
  }
}

void ProblemInstance::print_distance_matrix(std::ostream& os) const {
  const size_t numZones = zones_.size();
  const size_t totalLocations = numZones + 4;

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
  os << std::setw(11) << "Depot" << " |" << std::setw(11) << "IF" << " |"
            << std::setw(11) << "IF1" << " |" << std::setw(11) << "Dumpsite"
            << " |";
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
      os << "Zona " << std::setw(4) << i + 1 << "         |";
    } else if (i == numZones) {
      os << "Depot             |";
    } else if (i == numZones + 1) {
      os << "IF                |";
    } else if (i == numZones + 2) {
      os << "IF1               |";
    } else if (i == numZones + 3) {
      os << "Dumpsite          |";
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