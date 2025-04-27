#include "distance-matrix.h"

/**
 * @brief Constructor de la clase DistanceMatrix
 * @param size - Tamaño de la matriz
 * @throws std::invalid_argument si el tamaño es menor o igual a cero
 */
DistanceMatrix::DistanceMatrix(int size) : size_(size) {
  if (size <= 0) {
    throw std::invalid_argument("Matrix size must be positive");
  }
  matrix_.resize(size, Element(size, 0.0));
}

/**
 * @brief Calcula la distancia entre dos puntos y la almacena en la matriz
 * @param elements - Vector de puntos
 * @return Matriz de distancias
 */
Matrix DistanceMatrix::calculate_distance_matrix(
    const std::vector<Element>& elements) {
  int n = elements.size();
  if (n == 0) return matrix_;

  int dimension = elements[0].size();  // Obtenemos la dimensión de los puntos

  // Calcular la matriz de distancias
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      double distance = 0.0;
      // Verificar que ambos puntos tienen la misma dimensión
      if (elements[i].size() != dimension || elements[j].size() != dimension) {
        std::cerr << "Error: Puntos con dimensiones inconsistentes\n";
        continue;
      }

      for (int k = 0; k < dimension; ++k) {  // Usar dimension en lugar de n
        double diff = elements[i][k] - elements[j][k];
        distance += diff * diff;
      }
      distance = std::sqrt(distance);
      set_distance(i, j, distance);
    }
  }

  return matrix_;
}

/**
 * @brief Imprime la matriz de distancias con formato
 * @param os - Flujo de salida
 */
void DistanceMatrix::print_distance_matrix(std::ostream& os = std::cout) const {
  const size_t n = matrix_.size();

  os << "\nMatriz (" << n << "x" << n << "):\n";

  // Cabecera
  os << "           |";
  for (size_t j = 0; j < n; ++j) {
    if (j < 9) {
      os << " Point_0" << j + 1 << " |";
    } else {
      os << " Point_" << j + 1 << " |";
    }
  }
  os << "\n";

  print_divisor_lines(n, os);

  // Filas de datos
  for (size_t i = 0; i < n; ++i) {
    // Etiqueta de la fila
    if (i < 9) {
      os << " Point_0" << i + 1 << "  |";
    } else {
      os << " Point_" << i + 1 << "  |";
    }

    // Contenido de la fila
    for (size_t j = 0; j < n; ++j) {
      if (i == j) {
        os << " " << std::setw(8) << "0.0" << " |";
      } else {
        os << " " << std::setw(8) << std::fixed << std::setprecision(4)
           << get_distance(i, j) << " |";
      }
    }
    os << "\n";

    print_divisor_lines(n, os);
  }
}

/**
 * @brief Imprime una línea divisoria en la matriz de distancias
 * @param n - Tamaño de la matriz
 * @param os - Flujo de salida
 */
void DistanceMatrix::print_divisor_lines(size_t n,
                                         std::ostream& os = std::cout) const {
  // Línea divisoria
  os << "+" << std::string(10, '-') << "+";
  for (size_t j = 0; j < n; ++j) {
    os << std::string(10, '-') << "+";
  }
  os << "\n";
}
