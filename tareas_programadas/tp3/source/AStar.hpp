#pragma once 

#include <string>
#include <unordered_map>
#include <vector>

#include "Algorithm.hpp"
#include "MinHeap.hpp"
#include "Utils.hpp"

/**
 * @brief A* con montículo binario, heurística de distancia en línea recta y caché de resultados.
 */
class AStar : public Algorithm {
 private:
  std::vector<NodeInfo> info;
  MinHeap heap;
  std::unordered_map<long long, PathResult> cache;
  double maxSpeedMs;
  int lastSource = -1;
  bool lastExhausted = false;

  /**
   * @brief Pone todas las distancias en infinito, el origen en 0 y lo mete al montículo.
   */
  void initializeSingleSource(int source);
  /**
   * @brief Revisa si pasar por u mejora el camino y mete al vecino con costo más heurística.
   */
  bool relax(int u, const Edge& edge, int t);
  /**
   * @brief Estima los segundos que faltan: distancia en línea recta entre la velocidad máxima del mapa.
   */
  double heuristic(int u, int target) const;
  /**
   * @brief Reconstruye el camino de atrás para adelante siguiendo los predecesores.
   */
  std::vector<int> buildPath(int source, int target) const;
  
 public:
  /**
   * @brief Crea el algoritmo y calcula la velocidad máxima en m/s para la heurística.
   */
  explicit AStar(const Graph& graph) : Algorithm(graph), info(graph.getVerticeCount()),
  heap(graph.getVerticeCount()), maxSpeedMs(graph.getMaxSpeed() / KMH_PER_MS) {}
  /**
   * @brief Devuelve "A*".
   */
  inline std::string getName() const override {
    return "A*";
  }
  /**
   * @brief Vacía la caché y olvida la búsqueda anterior, porque las velocidades cambiaron.
   */
  void prepare() override;
  /**
   * @brief Busca la ruta (algoritmo principal).
   */
  PathResult findRoute(int source, int target) override;
};