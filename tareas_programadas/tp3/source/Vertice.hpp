#pragma once

#include <string>
#include <vector>

#include "Edge.hpp"

/**
 * @brief Una intersección del mapa, con su posición y la lista de tramos que salen de ella.
 */
class Vertice {
 private:
  int id;
  std::string name;
  double x;
  double y;
  std::vector<Edge> edges;

 public:
  /**
   * @brief Crea la intersección con su id, nombre y coordenadas, todavía sin tramos.
   */
  Vertice(int id, const std::string& name, double x, double y)
  : id(id), name(name), x(x), y(y) {}
  /**
   * @brief Destruye la intersección junto con sus tramos.
   */
  ~Vertice() = default;

  /**
   * @brief Devuelve el id de la intersección.
   */
  inline int getId() const {
    return this->id;
  }
  /**
   * @brief Devuelve el nombre de la intersección (puede venir vacío).
   */
  inline const std::string& getName() const {
    return this->name;
  }
  /**
   * @brief Devuelve la latitud.
   */
  inline double getX() const {
    return this->x;
  }
  /**
   * @brief Devuelve la longitud.
   */
  inline double getY() const {
    return this->y;
  }
  /**
   * @brief Devuelve los tramos que salen de aquí, solo para leerlos.
   */
  inline const std::vector<Edge>& getEdges() const {
    return this->edges;
  }
  /**
   * @brief Dice cuántos tramos salen de esta intersección.
   */
  inline size_t getEdgeCount() const {
    return this->edges.size();
  } 

  /**
   * @brief Devuelve los tramos que salen de aquí para poder modificarlos (por ejemplo, perturbarlos).
   */
  inline std::vector<Edge>& getEdges() {
    return this->edges;
  }
  /**
   * @brief Agrega un tramo que sale de esta intersección.
   */
  inline void addEdge(const Edge& edge) {
    this->edges.push_back(edge);
  }
  /**
   * @brief Restablece todos los tramos que salen de aquí a su velocidad original.
   */
  void resetEdges() {
    for (Edge& edge : edges) {
        edge.reset();
    }
  }

};