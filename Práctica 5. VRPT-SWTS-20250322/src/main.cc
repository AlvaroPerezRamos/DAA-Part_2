/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Curso: 3º
 * Diseño y Análisis de Algoritmos
 * Práctica 5: VRPT-SWTS
 *
 * @file main.cc
 * @brief Implementación de la función principal del programa
 * @version 1.3
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 22/03/2025
 */

// main.cc

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "file_reader.h"
#include "map_generator.h"
#include "parameters.h"
#include "zone.h"

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Uso: " << argv[0] << " <archivo_entrada>" << std::endl;
    return 1;
  }

  std::string mode = argv[1];
  if (mode == "-b" || mode == "--bulk") {
    namespace fs = std::filesystem;
    std::string directory_path = argv[2];
    int i = 0;
    for (const auto& entry : fs::directory_iterator(directory_path)) {
      if (entry.is_regular_file()) {
        std::ifstream fileStream(entry.path());
        if (!fileStream.is_open()) {
          std::cerr << "Error: No se pudo abrir el archivo " << entry.path()
                    << std::endl;
          continue;
        }
        try {
          Parameters parameters = readParameters(fileStream);
          Tolerances tolerances = readTolerances(fileStream);
          std::vector<CollectionZone> collectionZones =
              readCollectionZones(fileStream);

          fileStream.close();
          generateMapData(parameters, collectionZones, i++);
        } catch (const std::exception& e) {
          std::cerr << "Error: " << e.what() << std::endl;
        }
      }
    }
  } else {
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
      std::cerr << "Error: No se pudo abrir el archivo " << argv[1]
                << std::endl;
      return 1;
    }
    try {
      Parameters parameters = readParameters(file);
      Tolerances tolerances = readTolerances(file);
      std::vector<CollectionZone> collectionZones = readCollectionZones(file);
      file.close();
      generateMapData(parameters, collectionZones);
    } catch (const std::exception& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      return 1;
    }
  }

  return 0;
}
