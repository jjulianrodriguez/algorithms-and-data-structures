#pragma once 

#include <string>
#include <vector>

#include "Algorithm.hpp"

const float FLOAT_INF = std::numeric_limits<float>::infinity();

/**
 * @brief Una casilla de la matriz: la mejor distancia y el siguiente vértice para llegar.
 */
struct Cell {
    float dist;
    int next;
};

/**
 * @brief Floyd-Warshall: calcula todas las rutas de una vez y luego solo las consulta.
 */
class FloydWarshall : public Algorithm {
 private:
  std::vector<Cell> cells;
  size_t n;
  bool ready = false;
 
  /**
   * @brief Devuelve la casilla (i, j) de la matriz para modificarla.
   */
  inline Cell& cell(int i, int j) {
    return this->cells[i * this->n + j];
  }
  /**
   * @brief Devuelve la casilla (i, j) de la matriz solo para leerla.
   */
  inline const Cell& cell(int i, int j) const {
    return this->cells[i * this->n + j];
  }
  /**
   * @brief Reconstruye el camino saltando de next en next desde el origen.
   */
  std::vector<int> buildPath(int source, int target) const;

 public:
  /**
   * @brief Crea el algoritmo y reserva la matriz de n x n casillas.
   */
  FloydWarshall(const Graph& graph) : Algorithm(graph)
  , cells(graph.getVerticeCount() * graph.getVerticeCount())
  , n(graph.getVerticeCount()) {}
  /**
   * @brief Devuelve "Floyd-Warshall".
   */
  inline std::string getName() const override {
    return "Floyd-Warshall";
  }
  /**
   * @brief Llena la matriz con los caminos más cortos entre todos los pares, con las velocidades del ciclo.
   */
  void prepare() override;
  /**
   * @brief Saca la ruta directamente de la matriz ya calculada.
   */
  PathResult findRoute(int source, int target) override;
};