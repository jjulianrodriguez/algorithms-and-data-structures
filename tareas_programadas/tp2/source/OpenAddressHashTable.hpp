/*
 Credits
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
 */

/**
 * @file OpenAddressHashTable.hpp
 * @brief Tabla hash que usa doble hash para buscar otra posición cuando hay una
 * colisión.
 */
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

/**
 * @brief Estado de cada posición: libre, ocupada o eliminada.
 */
enum STATES {
  LIBRE,
  OCUPADO,
  ELIMINADO
};

/**
 * @brief Tabla hash que usa doble hash para buscar otra posición cuando hay una
 * colisión.
 * @tparam DataType Tipo de llave convertible a uint64_t, copiable y comparable por
 * igualdad.
 */
template <typename DataType>
class OpenAddressHashTable {
 public:
  /**
   * @brief Crea una tabla vacía y deja los contadores en cero.
   * @param size Cantidad de posiciones; debe ser 2^20 con las funciones hash actuales.
   */
  OpenAddressHashTable(size_t size)
      : size(size), table(size), states(size, LIBRE),
        lastCollisions(0), lastExamined(0) {};

  /**
   * @brief Libera los vectores de llaves y estados.
   */
  ~OpenAddressHashTable() {};

  /**
   * @brief Busca una posición libre o eliminada y guarda ahí la llave.
   * @param value Llave que se quiere guardar.
   */
  void insert(const DataType& value);

  /**
   * @brief Busca la llave siguiendo las posiciones del doble hash.
   * @param value Llave que se quiere buscar.
   * @return Índice de la llave, o static_cast<size_t>(-1) si no está.
   */
  size_t search(const DataType& value) const;

  /**
   * @brief Busca la llave y la elimina si está guardada.
   * @param value Llave que se quiere eliminar.
   * @note Si la llave no está, la estructura queda igual.
   * La posición se marca como ELIMINADO para no cortar futuras búsquedas.
   */
  void remove(const DataType& value);

  /**
   * @brief Consulta el tamaño de la tabla.
   * @return Cantidad de posiciones, no de llaves guardadas.
   */
  inline size_t getSize() const {
    return this->size;
  }

  /**
   * @brief Consulta las colisiones de la última operación.
   * @return Cantidad de colisiones; no es un acumulado entre operaciones.
   */
  inline std::uint64_t getLastCollisions() const {
    return this->lastCollisions;
  }

  /**
   * @brief Consulta cuántos sondeos se hicieron.
   * @return Posiciones visitadas en la última operación, incluidas las libres y
   * eliminadas.
   */
  inline std::uint64_t getLastExamined() const {
    return this->lastExamined;
  }

 private:
  /**
   * @brief Calcula la posición inicial de la llave en la tabla.
   * @param value Llave cuyo índice se quiere calcular.
   * @return Índice entre 0 y 2^20 - 1.
   */
  size_t hashFunction(const DataType& value) const;

  /**
   * @brief Calcula la posición que se visita en un intento de doble hash.
   * @param value Llave que se está insertando, buscando o eliminando.
   * @param index Número de intento, empezando en cero.
   * @return Índice entre 0 y 2^20 - 1.
   */
  size_t doubleHashFunction(const DataType& value, size_t index) const;

  size_t size;
  std::vector<DataType> table;
  std::vector<STATES> states;
  mutable std::uint64_t lastCollisions;
  mutable std::uint64_t lastExamined;
};

#include "OpenAddressHashTable.tpp"
