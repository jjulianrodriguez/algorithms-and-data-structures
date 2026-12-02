/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
*/
/**
 * @file DoublyLinkedList.hpp
 * @brief Lista doble circular: cada nodo apunta al anterior y al siguiente.
 */
#pragma once

template <typename DataType>
class DLList;

/**
 * @brief Nodo que guarda una llave y los enlaces al nodo anterior y al siguiente.
 * @tparam DataType Tipo de la llave guardada.
 */
template <typename DataType>
class DLListNode {
 public:
  friend class DLList<DataType>;

  /**
   * @brief Crea un nodo con los valores iniciales.
   */
  DLListNode() : key{}, next(nullptr), prev(nullptr) {}

  /**
   * @brief Crea un nodo con la llave y los enlaces indicados.
   * @param value Llave que se quiere guardar.
   * @param next Nodo que quedará como siguiente.
   * @param prev Nodo que quedará como anterior.
   */
  DLListNode(const DataType& value, DLListNode<DataType>* next = nullptr,
             DLListNode<DataType>* prev = nullptr)
            : key(value), next(next), prev(prev) {}

  /**
   * @brief Destruye este nodo sin destruir los nodos a los que apunta.
   */
  ~DLListNode() = default;

  /**
   * @brief Consulta la llave guardada en el nodo.
   * @return Copia de la llave.
   */
  inline DataType getKey() const { 
    return this->key; 
  }

  /**
   * @brief Consulta cuál es el nodo anterior.
   * @return Nodo anterior; en la lista, el primero apunta al centinela.
   */
  inline DLListNode<DataType>* getPrev() const { 
    return this->prev; 
  }

  /**
   * @brief Consulta cuál es el siguiente nodo.
   * @return Nodo siguiente; en la lista, el último apunta al centinela.
   */
  inline DLListNode<DataType>* getNext() const { 
    return this->next; 
  }

  /**
   * @brief Cambia la llave del nodo.
   * @param key Nueva llave del nodo.
   */
  inline void setKey(DataType key) { 
    this->key = key; 
  }

  /**
   * @brief Cambia el enlace al nodo anterior del nodo.
   * @param prev Nodo que quedará como anterior.
   */
  inline void setPrev(DLListNode<DataType>* prev) { 
    this->prev = prev; 
  }

  /**
   * @brief Cambia el enlace al siguiente nodo del nodo.
   * @param next Nodo que quedará como siguiente.
   */
  inline void setNext(DLListNode<DataType>* next) { 
    this->next = next; 
  }

 private:
  DataType key;
  DLListNode<DataType>* next;
  DLListNode<DataType>* prev;
};

/**
 * @brief Lista doble circular: cada nodo apunta al anterior y al siguiente.
 * @tparam DataType Tipo de llave copiable, asignable y comparable por igualdad.
 */
template <typename DataType>
class DLList {
 public:
  /**
   * @brief Crea una lista vacía con su nodo centinela.
   */
  DLList() : nil(new DLListNode<DataType>()) {
    this->nil->next = this->nil;
    this->nil->prev = this->nil;
  };

  /**
   * @brief Libera todos los nodos y el centinela.
   * @note Recorre los nodos sin recursión; usa O(n) tiempo y O(1) espacio auxiliar.
   */
  ~DLList();

  /**
   * @brief Impide copiar la estructura para que dos objetos no compartan los mismos
   * nodos.
   */
  DLList(const DLList&) = delete;

  /**
   * @brief Impide asignar una copia que comparta los nodos de otra estructura.
   */
  DLList& operator=(const DLList&) = delete;

  /**
   * @brief Agrega la llave al final de la lista en tiempo constante, Theta(1).
   * @param value Llave que se quiere guardar.
   */
  void insert(const DataType& value);

  /**
   * @brief Recorre la lista hasta encontrar la llave o llegar al centinela.
   * @param value Llave que se quiere buscar.
   * @return Nodo encontrado, o nullptr si la llave no está.
   */
  DLListNode<DataType>* search(const DataType& value) const;

  /**
   * @brief Busca la llave y la elimina si está guardada.
   * @param value Llave que se quiere eliminar.
   */
  void remove(const DataType& value);

  /**
   * @brief Desconecta y libera un nodo conocido en tiempo constante, Theta(1).
   * @param node Nodo sobre el que se realiza la operación.
   */
  void remove(DLListNode<DataType>* node);

  /**
   * @brief Da acceso al centinela de la estructura.
   * @return Nodo centinela; no representa una llave almacenada.
   */
  inline DLListNode<DataType>* getNil() const { 
    return this->nil; 
  }

 private:
  DLListNode<DataType>* nil;
};

#include "DoublyLinkedList.tpp"