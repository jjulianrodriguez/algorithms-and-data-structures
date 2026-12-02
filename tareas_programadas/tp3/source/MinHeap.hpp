#pragma once

#include <cstddef>
#include <vector>

/**
 * @brief Montículo binario de mínimos para la cola de prioridad de Dijkstra y A*.
 */
class MinHeap {
 private:
  /**
   * @brief Un elemento del montículo: el vértice y su llave (la distancia o el costo estimado).
   */
  struct Node {
    int vertice;
    double key;
  };

  std::vector<Node> heap;
  std::vector<int> position;

  /**
   * @brief Devuelve la posición del padre de i.
   */
  inline int parent(int i) const {
    return (i - 1) / 2;
  }
  /**
   * @brief Devuelve la posición del hijo izquierdo de i.
   */
  inline int left(int i) const {
    return 2 * i + 1;
  }
  /**
   * @brief Devuelve la posición del hijo derecho de i.
   */
  inline int right(int i) const {
    return 2 * i + 2;
  }

  /**
   * @brief Intercambia dos nodos y actualiza dónde quedó cada vértice.
   */
  void swapNodes(int i, int j);
  /**
   * @brief Sube el nodo mientras sea menor que su padre.
   */
  void siftUp(int i);
  /**
   * @brief Baja el nodo mientras alguno de sus hijos sea menor.
   */
  void siftDown(int i);

 public:
  /**
   * @brief Crea el montículo vacío con espacio para todos los vértices del grafo.
   */
  explicit MinHeap(size_t numVertices) : position(numVertices, -1) {
    this->heap.reserve(numVertices);
  }

  /**
   * @brief Dice si ya no quedan elementos.
   */
  inline bool isEmpty() const {
    return this->heap.empty();
  }
  /**
   * @brief Dice si el vértice está metido en el montículo ahorita.
   */
  inline bool contains(int vertice) const {
    return this->position[vertice] != -1;
  }
  /**
   * @brief Mete un vértice con su llave.
   */
  void insert(int vertice, double key);
  /**
   * @brief Saca y devuelve el vértice con la llave más pequeña.
   */
  int extractMin();
  /**
   * @brief Le baja la llave a un vértice que ya está adentro y lo acomoda.
   */
  void decreaseKey(int vertice, double newKey);
};
