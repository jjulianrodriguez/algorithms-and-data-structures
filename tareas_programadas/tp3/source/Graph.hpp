#pragma once 

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>
#include <random>

#include "Vertice.hpp"

/**
 * @brief El mapa de la ciudad como grafo dirigido con listas de adyacencia.
 */
class Graph {
 private:
  std::vector<Vertice> vertices;
  std::unordered_map<int, int> ids;
  size_t edgeCount = 0;
  double maxSpeed = 0.0;

 public:
  /**
   * @brief Crea un grafo vacío.
   */
  Graph() = default;
  /**
   * @brief Destruye el grafo con todos sus vértices y tramos.
   */
  ~Graph() = default;

  /**
   * @brief Dice cuántas intersecciones tiene el grafo.
   */
  inline size_t getVerticeCount() const {
    return this->vertices.size();
  }
  /**
   * @brief Dice cuántos tramos dirigidos tiene el grafo (una calle de doble vía cuenta dos).
   */
  inline size_t getEdgeCount() const {
    return this->edgeCount;
  }
  /**
   * @brief Devuelve la velocidad permitida más alta de todo el mapa, en km/h.
   */
  inline double getMaxSpeed() const {
    return this->maxSpeed;
  }
  /**
   * @brief Devuelve la intersección que está en esa posición del vector (índice, no id).
   */
  const Vertice& getVertice(int index) const {
    return this->vertices[index];
  }
  /**
   * @brief Devuelve todas las intersecciones, solo para leerlas.
   */
  const std::vector<Vertice>& getVertices() const {
    return this->vertices;
  }
  /**
   * @brief Revisa si existe una intersección con ese id.
   */
  bool hasVertice(int id) const;
  /**
   * @brief Convierte un id de intersección en su posición dentro del vector.
   */
  int getIndex(int id) const;
  /**
   * @brief Agrega una intersección nueva, devuelve false si el id ya estaba.
   */
  bool addVertice(int id, const std::string& name, double x, double y);
  /**
   * @brief Agrega un tramo entre dos intersecciones (y el de regreso si es de doble vía), devuelve false si los datos no sirven.
   */
  bool addEdge(int sourceId, int targetId, double distance, double speed, bool bidirectional);
  /**
   * @brief Escoge al azar una fracción de los tramos y les pone una congestión al azar.
   */
  void perturbEdges(double fraction, std::mt19937& rng);
  /**
   * @brief Quita la congestión de todos los tramos del grafo.
   */
  void resetEdges();
};