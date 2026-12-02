/**
 * @file Controller.hpp
 * @brief Controlador de las mediciones de inserción, búsqueda y eliminación.
 */
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>
#include <chrono>
#include <iostream>

#include "Statistics.hpp"

#include "../source/BinarySearchTree.hpp"
#include "../source/ChainedHashTable.hpp"
#include "../source/DoublyLinkedList.hpp"
#include "../source/OpenAddressHashTable.hpp"
#include "../source/RedBlackTree.hpp"
#include "../source/SinglyLinkedList.hpp"

const std::size_t N = 1000000;
const std::size_t M = 100000;
const std::size_t HASH_TABLE_SIZE = 1ULL << 20;
const int ROUNDS = 3;

/** @brief Identifica las seis estructuras incluidas en las mediciones. */
enum class DataStructures {
    BSTree,
    ChainedHashTable,
    DoublyLinkedList,
    OpenAddressHashTable,
    RBTree,
    SinglyLinkedList,
};

/** @brief Ejecuta y mide operaciones con datos pseudoaleatorios y ordenados. @tparam DataType Usar std::uint64_t para los experimentos. */
template<typename DataType>
class Controller {
 public:
  /** @brief Inicializa los punteros, el generador y la matriz de tiempos. */
  Controller();
  /** @brief Libera las estructuras creadas por el controlador. */
  ~Controller();

  Controller(const Controller&) = delete;
  Controller& operator=(const Controller&) = delete;
  
  /** @brief Ejecuta ROUNDS rondas con datos nuevos en cada una y luego imprime las estadísticas de colisiones. @return Cero al finalizar. */
  int run();

  /** @brief Reproduce los datos de cada ronda de tiempos para contar colisiones, sin cronometrar. */
  int runCollisionStatistics();

 private:
  BSTree<DataType>* bsTree;
  ChainedHashTable<DataType>* chainedHashTable;
  DLList<DataType>* dlList;
  OpenAddressHashTable<DataType>* openAddressHashTable;
  RBTree<DataType>* rbTree;
  SLList<DataType>* slList;

  std::mt19937_64 gen;
  std::vector<std::uint64_t> values;
  // De 0 a 5 para cada estructura
  // de 0 a 5 para cada operacion tanto pseudorandom como ordenada
  std::vector<std::vector<double>> times;

  /** @brief Genera un entero pseudoaleatorio uniforme de 64 bits. */
  std::uint64_t generateRandomNumber();
  /** @brief Reemplaza el contenido por llaves distintas en orden pseudoaleatorio.
   * @param vector Vector de destino; nullptr selecciona el vector miembro values.
   * @param size Cantidad de llaves que se generan.
   */
  void generateValues(std::vector<uint64_t>* vector = nullptr, std::size_t size = N);
  /** @brief Libera las seis estructuras y deja sus punteros en nullptr. */
  void clearStructures();
  /** @brief Sustituye las estructuras actuales por estructuras vacías. */
  void resetStructures();
  /** @brief Mide la inserción y guarda milisegundos. @param op Columna: 0 pseudoaleatoria, 3 ordenada. */
  void runInsert(const int op);
  /** @brief Mide las búsquedas en las estructuras cargadas. @param op Columna: 1 tras inserción pseudoaleatoria, 4 tras ordenada. */
  void runSearch(const int op);
  /** @brief Mide las eliminaciones en las estructuras cargadas. @param op Columna: 2 tras inserción pseudoaleatoria, 5 tras ordenada. */
  void runRemove(const int op);

  /** @brief Imprime un resumen; omite el total si no se exige y usa N/D sin muestras suficientes. */
  void printStatistics(const char* metric, const Statistics& statistics,
      bool showTotal = true) const;
  /** @brief Informa las estadísticas exigidas por tramo de carga para cada tabla. */
  void printInsertionStatistics(const char* table, const char* order, int round,
      const std::vector<std::uint64_t>& collisions, bool chained) const;
  /** @brief Informa colisiones y, en encadenamiento, los revisados cuando hubo colisiones. */
  void printOperationStatistics(const char* table, const char* order, int round,
      const char* operation, const std::vector<std::uint64_t>& collisions,
      const std::vector<std::uint64_t>& examined, bool chained) const;
};

#include "Controller.tpp"
