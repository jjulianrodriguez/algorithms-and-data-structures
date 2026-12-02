#pragma once

#include <string>
#include <vector>

#include "Algorithm.hpp"
#include "MinHeap.hpp"

/**
 * @brief Dijkstra con montículo binario que sigue usando el árbol ya calculado si el origen se repite.
 */
class Dijkstra : public Algorithm {
 private:
  std::vector<NodeInfo> info;
  std::vector<char> settled;
  MinHeap heap;
  int currentSource = -1;
  bool exhausted = false;

  /**
   * @brief Pone todas las distancias en infinito, el origen en 0 y lo mete al montículo.
   */
  void initializeSingleSource(int source);
  /**
   * @brief Revisa si pasar por u mejora el camino al otro extremo del tramo y lo actualiza.
   */
  bool relax(int u, const Edge& edge);
  /**
   * @brief Reconstruye el camino de atrás para adelante siguiendo los predecesores.
   */
  std::vector<int> buildPath(int source, int target) const;

 public:
  /**
   * @brief Crea el algoritmo con espacio para todos los vértices del grafo.
   */
  explicit Dijkstra(const Graph& graph)
  : Algorithm(graph), info(graph.getVerticeCount()), settled(graph.getVerticeCount(), 0),
    heap(graph.getVerticeCount()) {}
  /**
   * @brief Devuelve "Dijkstra".
   */
  inline std::string getName() const override {
    return "Dijkstra";
  }
  /**
   * @brief Olvida la búsqueda anterior y reinicia el contador de reutilizaciones.
   */
  void prepare() override;
  /**
   * @brief Busca la ruta (algoritmo principal).
   */
  PathResult findRoute(int source, int target) override;
};
