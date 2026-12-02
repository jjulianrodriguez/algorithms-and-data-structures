/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
*/
/**
 * @file SinglyLinkedList.hpp
 * @brief Lista simple circular: cada nodo apunta al siguiente.
 */
#pragma once

template <typename DataType>
class SLList;

/**
 * @brief Nodo que guarda una llave y el enlace al siguiente nodo.
 * @tparam DataType Tipo de la llave guardada.
 */
template <typename DataType>
class SLListNode {
 public:
  friend class SLList<DataType>;

  /**
   * @brief Crea un nodo con los valores iniciales.
   */
  SLListNode() : key{}, next(nullptr) {}

  /**
   * @brief Crea un nodo con la llave y los enlaces indicados.
   * @param value Llave que se quiere guardar.
   * @param next Nodo que quedará como siguiente.
   */
  SLListNode(const DataType& value, SLListNode<DataType>* next = nullptr)
      : key(value), next(next) {}

  /**
   * @brief Destruye este nodo sin destruir los nodos a los que apunta.
   */
  ~SLListNode() = default;

  /**
   * @brief Consulta la llave guardada en el nodo.
   * @return Copia de la llave.
   */
  inline DataType getKey() const { 
    return this->key; 
  }

  /**
   * @brief Consulta cuál es el siguiente nodo.
   * @return Nodo siguiente; en la lista, el último apunta al centinela.
   */
  inline SLListNode<DataType>* getNext() const { 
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
   * @brief Cambia el enlace al siguiente nodo del nodo.
   * @param newNode Nodo que quedará como siguiente.
   */
  inline void setNext(SLListNode<DataType>* newNode) { 
    this->next = newNode; 
  }

 private:
  DataType key;
  SLListNode<DataType>* next;
};

/**
 * @brief Lista simple circular: cada nodo apunta al siguiente.
 * @tparam DataType Tipo de llave copiable, asignable y comparable por igualdad.
 */
template <typename DataType>
class SLList {
 public:
  /**
   * @brief Crea una lista vacía con su nodo centinela.
   */
  SLList() : nil(new SLListNode<DataType>()) {
    this->nil->next = this->nil;
  };

  /**
   * @brief Libera todos los nodos y el centinela.
   */
  ~SLList();

  /**
   * @brief Impide copiar la estructura para que dos objetos no compartan los mismos
   * nodos.
   */
  SLList(const SLList&) = delete;

  /**
   * @brief Impide asignar una copia que comparta los nodos de otra estructura.
   */
  SLList& operator=(const SLList&) = delete;

  /**
   * @brief Agrega la llave al inicio de la lista en tiempo constante, Theta(1).
   * @param value Llave que se quiere guardar.
   */
  void insert(const DataType& value);

  /**
   * @brief Recorre la lista hasta encontrar la llave o llegar al centinela.
   * @param value Llave que se quiere buscar.
   * @return Nodo encontrado, o nullptr si la llave no está.
   */
  SLListNode<DataType>* search(const DataType& value) const;

  /**
   * @brief Busca la llave y la elimina si está guardada.
   * @param value Llave que se quiere eliminar.
   */
  void remove(const DataType& value);

  /**
   * @brief Da acceso al centinela de la estructura.
   * @return Nodo centinela; no representa una llave almacenada.
   */
  inline SLListNode<DataType>* getNil() const { 
    return this->nil; 
  }

 private:
  SLListNode<DataType>* nil;
};

#include "SinglyLinkedList.tpp"