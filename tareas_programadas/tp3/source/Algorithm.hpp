#pragma once

#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>
#include <string>

#include "Graph.hpp"

constexpr double INF = std::numeric_limits<double>::infinity();

/**
 * @brief Lo que devuelve una búsqueda: si hubo ruta, los ids del camino, su TEV, su TTV y su distancia.
 */
struct PathResult {
  bool found = false;
  std::vector<int> path;
  double tev = 0.0;
  double ttv = 0.0;
  double distance = 0.0;
};

/**
 * @brief Lo que se guarda de cada vértice al buscar: la mejor distancia y de dónde se llegó.
 */
struct NodeInfo {
  double d = INF;
  int predecessor = -1;
};

/**
 * @brief Clase base de los tres algoritmos de rutas.
 */
class Algorithm {
 protected:
  const Graph& graph;
  size_t reuseCount = 0;
  /**
   * @brief Arma el resultado de un camino sumando su TEV, su TTV y su distancia tramo por tramo.
   */
  PathResult makeResult(const std::vector<int>& path) const;


 public:
  /**
   * @brief Guarda una referencia al grafo sobre el que se va a buscar.
   */
  explicit Algorithm(const Graph& graph) : graph(graph) {}
  /**
   * @brief Destructor.
   */
  virtual ~Algorithm() = default;

  /**
   * @brief Devuelve el nombre del algoritmo para mostrarlo.
   */
  virtual std::string getName() const = 0;
  /**
   * @brief Se llama al inicio de cada ciclo para limpiar o precalcular lo que haga falta.
   */
  virtual void prepare() {}
  /**
   * @brief Busca la ruta de menor TEV entre dos ids de intersección.
   */
  virtual PathResult findRoute(int source, int target) = 0;
  /**
   * @brief Dice cuántas veces se aprovechó algo ya calculado en este ciclo.
   */
  inline size_t getReuseCount() const {
    return this->reuseCount;
  }
  /**
   * @brief Junta origen y destino en un solo número para usarlo como llave de caché.
   */
  inline long long cacheKey(int source, int target) const {
    return (static_cast<long long>(source) << 32) | static_cast<unsigned int>(target);
  }
};
