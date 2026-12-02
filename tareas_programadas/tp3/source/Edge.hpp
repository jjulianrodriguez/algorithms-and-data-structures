#pragma once

#include <limits>

#include "Utils.hpp"


/**
 * @brief Un tramo de calle que va de un vértice a otro, con su distancia y sus velocidades.
 */
class Edge {
 private:
  int source;
  int target;
  double distance;
  double theoricalSpeed;
  double realSpeed;
  Congestion congestion;

 public:
  /**
   * @brief Crea el tramo con su origen, destino, distancia, velocidades y congestión.
   */
  Edge(int source, int target, double distance, double theoricalSpeed, double realSpeed, Congestion congestion)
  : source(source), target(target), distance(distance), theoricalSpeed(theoricalSpeed), realSpeed(realSpeed), congestion(congestion) {}
  /**
   * @brief Destruye el tramo.
   */
  ~Edge() = default;

  /**
   * @brief Devuelve el id del vértice donde empieza el tramo.
   */
  inline int getSource() const {
    return this->source;
  }
  /**
   * @brief Devuelve el id del vértice donde termina el tramo.
   */
  inline int getTarget() const {
    return this->target;
  }
  /**
   * @brief Devuelve el largo del tramo en metros.
   */
  inline double getDistance() const {
    return this->distance;
  }
  /**
   * @brief Devuelve la velocidad real (VRT) en km/h, ya con la congestión aplicada.
   */
  inline double getRealSpeed() const {
    return this->realSpeed;
  }
  /**
   * @brief Devuelve la velocidad permitida (VTT) en km/h.
   */
  inline double getTheoricalSpeed() const {
    return this->theoricalSpeed;
  }
  /**
   * @brief Devuelve qué tipo de congestión tiene el tramo en este ciclo.
   */
  inline Congestion getCongestion() const {
    return this->congestion;
  }
  /**
   * @brief Calcula cuántos segundos se dura pasando el tramo con la velocidad real.
   */
  inline double getTET() const {
    if (this->realSpeed <= 0.0) {
      return std::numeric_limits<double>::infinity();
    }
    return this->distance / (this->realSpeed / KMH_PER_MS);
  }
  /**
   * @brief Calcula cuántos segundos se dura pasando el tramo con la velocidad permitida, o sea sin tráfico.
   */
  inline double getTTV() const {
    if (this->theoricalSpeed <= 0.0) {
      return std::numeric_limits<double>::infinity();
    }
    return this->distance / (this->theoricalSpeed / KMH_PER_MS);
  }
  /**
   * @brief Deja el tramo como nuevo: velocidad real igual a la permitida y sin congestión.
   */
  void reset() {
    this->realSpeed = this->theoricalSpeed;
    this->congestion = Congestion::None;
  }
  /**
   * @brief Le mete congestión al tramo y baja su velocidad real según el tipo.
   */
  void applyCongestion(Congestion c) {
    this->realSpeed = this->theoricalSpeed * congestionFactor(c);
    this->congestion = c;
  }

};