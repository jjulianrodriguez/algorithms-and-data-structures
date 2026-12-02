#pragma once

/**
 * @brief Una solicitud de ruta, qué usuario la pide y entre cuáles intersecciones.
 */
class Request {
 private:
  int id;
  int userId;
  int sourceId;
  int targetId;

 public:
  /**
   * @brief Crea la solicitud con su id, el usuario y los ids de origen y destino.
   */
  Request(int id, int userId, int sourceId, int targetId) :
  id(id), userId(userId), sourceId(sourceId), targetId(targetId) {}

  /**
   * @brief Devuelve el id de la solicitud.
   */
  inline int getId() const {
    return this->id;
  }
  /**
   * @brief Devuelve el id del usuario que la pidió.
   */
  inline int getUserId() const {
    return this->userId;
  }
  /**
   * @brief Devuelve el id de la intersección de salida.
   */
  inline int getSourceId() const {
    return this->sourceId;
  }
  /**
   * @brief Devuelve el id de la intersección de llegada.
   */
  inline int getTargetId() const {
    return this->targetId;
  }
};