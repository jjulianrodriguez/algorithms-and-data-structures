#pragma once

#include <string>

/**
 * @brief Una persona que pide rutas, con su prioridad original y la que tiene en este ciclo.
 */
class User {
 private:
  int id;
  std::string name;
  int basePriority;
  int priority;

 public:
  /**
   * @brief Crea el usuario; la prioridad actual arranca igual a la original.
   */
  User(int id, const std::string& name, int priority) :
  id(id), name(name), basePriority(priority), priority(priority) {}

  /**
   * @brief Devuelve el id del usuario.
   */
  inline int getId() const {
    return this->id;
  }
  /**
   * @brief Devuelve el nombre del usuario.
   */
  inline const std::string& getName() const {
    return this->name;
  }
  /**
   * @brief Devuelve la prioridad que tiene en este ciclo (0 a 2, donde 2 es la más alta).
   */
  inline int getPriority() const {
    return this->priority;
  }
  /**
   * @brief Le cambia la prioridad a (original + shift) mod 3.
   */
  inline void perturbPriority(int shift) {
    this->priority = (basePriority + shift) % 3;
  }
  /**
   * @brief Le devuelve al usuario su prioridad original.
   */
  inline void resetPriority() {
    this->priority = basePriority;
  }
  
};