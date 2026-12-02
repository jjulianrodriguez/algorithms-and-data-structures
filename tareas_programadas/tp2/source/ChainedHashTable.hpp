/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
 */

/**
 * @file ChainedHashTable.hpp
 * @brief Tabla hash que guarda en una lista doble las llaves que caen en la misma
 * posición.
 */
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
#include <cmath>

#include "DoublyLinkedList.hpp"

/**
 * @brief Tabla hash que guarda en una lista doble las llaves que caen en la misma
 * posición.
 * @tparam DataType Tipo de llave convertible a uint64_t, copiable y comparable por
 * igualdad.
 */
template <typename DataType>

class ChainedHashTable {
 public:
  /**
   * @brief Crea una tabla vacía y deja los contadores en cero.
   * @param size Cantidad de posiciones; debe ser 2^20 con las funciones hash actuales.
   */
  ChainedHashTable(size_t size)
      : size(size), table(size), lastCollisions(0), lastExamined(0) {};

  /**
   * @brief Libera el almacenamiento de la tabla y sus listas.
   */
  ~ChainedHashTable() {};

  /**
   * @brief Agrega la llave a la lista de su posición hash en Theta(1).
   * @param value Llave que se quiere guardar.
   */
  void insert(const DataType& value) {
    this->lastCollisions = 0;
    this->lastExamined = 0;
    size_t index = this->hashFunction(value);
    DLListNode<DataType>* nil = this->table[index].getNil();
    if (nil->getNext() != nil) {
      ++this->lastCollisions;
    }
    this->table[index].insert(value);
  }

  /**
   * @brief Busca la llave en la lista de su posición hash.
   * @param value Llave que se quiere buscar.
   * @return Nodo encontrado, o nullptr si la llave no está.
   */
  DLListNode<DataType>* search(const DataType& value) const {
    this->lastCollisions = 0;
    this->lastExamined = 0;
    size_t index = this->hashFunction(value);
    DLListNode<DataType>* nil = this->table[index].getNil();
    DLListNode<DataType>* current = nil->getNext();

    while (current != nil) {
      ++this->lastExamined;
      if (current->getKey() == value) {
        return current;
      }
      ++this->lastCollisions;
      current = current->getNext();
    }
    return nullptr;
  }

  /**
   * @brief Busca la llave y la elimina si está guardada.
   * @param value Llave que se quiere eliminar.
   */
  void remove(const DataType& value) {
    // search cuenta el recorrido; eliminar por nodo no vuelve a buscar.
    DLListNode<DataType>* node = this->search(value);
    this->table[this->hashFunction(value)].remove(node);
  }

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
   * @brief Consulta cuántos nodos se compararon.
   * @return Nodos reales revisados en la última búsqueda o eliminación, sin el
   * centinela.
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
  inline size_t hashFunction(const DataType& value) const {
    return (size_t)(((std::uint64_t)((std::uint64_t)value * 
           (std::uint64_t)this->oddNumber)) >> 44);
  }

  size_t oddNumber = 18973;
  size_t size;
  std::vector<DLList<DataType>> table;
  mutable std::uint64_t lastCollisions;
  mutable std::uint64_t lastExamined;
};
