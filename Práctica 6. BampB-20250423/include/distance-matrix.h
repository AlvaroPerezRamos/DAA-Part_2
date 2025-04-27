#ifndef __DISTANCE_MATRIX_H__
#define __DISTANCE_MATRIX_H__

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

typedef std::vector<double> Element;
typedef std::vector<Element> Matrix;

/**
 * @brief Clase que representa una matriz de distancias
 */
class DistanceMatrix {
 public:
  /**
   * @brief Constructor por defecto
   */
  DistanceMatrix() = default;

  /**
   * @brief Constructor de la clase DistanceMatrix
   * @param size - Tamaño de la matriz
   */
  DistanceMatrix(int size);

  /**
   * @brief Destructor de la clase DistanceMatrix
   */
  ~DistanceMatrix() = default;

  // Getters y Setters
  double get_distance(int i, int j) const { return matrix_[i][j]; }

  int size() const { return size_; }

  void set_distance(int i, int j, double distance) {
    matrix_[i][j] = matrix_[j][i] = distance;  // La matriz es simétrica
  }


  /**
   * @brief Calcula la distancia entre dos puntos y la almacena en la matriz
   * @param elements - Vector de puntos
   * @return Matriz de distancias
   */
  Matrix calculate_distance_matrix(
      const std::vector<Element>& elements) {
    int n = elements.size();
    if (n == 0) return matrix_;

    int dimension = elements[0].size();  // Obtenemos la dimensión de los puntos

    // Calcular la matriz de distancias
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        double distance = 0.0;
        // Verificar que ambos puntos tienen la misma dimensión
        if (elements[i].size() != dimension ||
            elements[j].size() != dimension) {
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
   * @brief Sobrecarga del operador de salida para imprimir la matriz
   * @param os - Flujo de salida
   * @param distance_matrix - Matriz de distancias
   * @return Flujo de salida
   */
  friend std::ostream& operator<<(std::ostream& os,
                                  const DistanceMatrix& distance_matrix) {
    distance_matrix.print_distance_matrix(os);
    return os;
  }

 private:
  int size_;
  Matrix matrix_;

  /**
   * @brief Imprime la matriz de distancias con formato
   * @param os - Flujo de salida
   */
  void print_distance_matrix(std::ostream& os = std::cout) const;

  /**
   * @brief Imprime las líneas divisorias de la matriz
   * @param n - Tamaño de la matriz
   * @param os - Flujo de salida
   */
  void print_divisor_lines(size_t n, std::ostream& os = std::cout) const;
};

#endif  // __DISTANCE_MATRIX_H__
