#pragma once

#include <cstddef>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cmath>

#include "AStar.hpp"
#include "Dijkstra.hpp"
#include "FloydWarshall.hpp"
#include "Graph.hpp"
#include "Request.hpp"
#include "User.hpp"

constexpr double PERTURB_FRACTION = 0.10;

/**
 * @brief Las estadísticas de un algoritmo en un ciclo.
 */
struct AlgorithmStats {
  std::string name;

  PathResult minRoute;
  PathResult maxRoute;
  double avgTev = 0.0;
  double avgTtv = 0.0;
  double maxDifference = 0.0;

  size_t minEdges = 0;
  size_t maxEdges = 0;

  double minRouteTime = 0.0;
  double maxRouteTime = 0.0;
  double avgRouteTime = 0.0;

  double prepareTime = 0.0;
  double timeByPriority[3] = {0.0, 0.0, 0.0};
  double totalTime = 0.0;

  size_t reuseCount = 0;
};

/**
 * @brief Corre los ciclos: perturba, ordena las solicitudes, ejecuta los tres algoritmos y junta los resultados.
 */
class Simulation {
 private:
  Graph& graph;
  std::vector<User>& users;
  const std::vector<Request>& requests;
  std::unordered_map<int, int> userIndex;
  std::mt19937 rng;

  Dijkstra dijkstra;
  AStar astar;
  FloydWarshall floyd;

  std::vector<AlgorithmStats> stats;
  size_t cycle = 0;

  /**
   * @brief Deja los tramos y las prioridades como estaban antes del ciclo anterior.
   */
  void resetPerturbations();
  /**
   * @brief Escoge al azar una fracción de usuarios y les sube la prioridad en 1 o 2 (mod 3).
   */
  void perturbUsers(double fraction);
  /**
   * @brief Devuelve la prioridad que tiene en este ciclo el usuario de la solicitud.
   */
  int currentPriority(const Request& request) const;
  /**
   * @brief Ordena las solicitudes de prioridad alta a baja y junta las del mismo origen.
   */
  std::vector<int> orderRequests() const;
  /**
   * @brief Corre un algoritmo sobre todas las solicitudes, mide los tiempos y saca sus estadísticas.
   */
  AlgorithmStats runAlgorithm(Algorithm& algorithm, const std::vector<int>& order);

 public:
  /**
   * @brief Prepara la simulación con el grafo, los usuarios y las solicitudes.
   */
  Simulation(Graph& graph, std::vector<User>& users, const std::vector<Request>& requests);
  /**
   * @brief Hace un ciclo completo de simulación de principio a fin.
   */
  void runCycle();

  /**
   * @brief Devuelve las estadísticas del último ciclo, una por algoritmo.
   */
  inline const std::vector<AlgorithmStats>& getStats() const {
    return this->stats;
  }
  /**
   * @brief Dice cuántos ciclos se han corrido.
   */
  inline size_t getCycle() const {
    return this->cycle;
  }
};
