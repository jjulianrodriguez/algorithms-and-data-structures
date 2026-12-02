/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
*/
/**
 * @file BinarySearchTree.hpp
 * @brief Árbol binario de búsqueda que guarda llaves sin repetir.
 */
#pragma once
#include <cstddef>
#include <iostream>

template <typename DataType>
class BSTree;

/**
 * @brief Nodo que guarda una llave y sus enlaces al padre y a los hijos.
 * @tparam DataType Tipo de la llave guardada.
 */
template <typename DataType>
class BSTreeNode {
 public:
  friend class BSTree<DataType>;

  /**
   * @brief Crea un nodo con los valores iniciales.
   */
  BSTreeNode() : key{}, parent(nullptr), left(nullptr), right(nullptr) {}

  /**
   * @brief Crea un nodo con la llave y los enlaces indicados.
   * @param value Llave que se quiere guardar.
   * @param parent Nodo que quedará como padre.
   * @param left Nodo que quedará como hijo izquierdo.
   * @param right Nodo que quedará como hijo derecho.
   */
  BSTreeNode(const DataType& value, BSTreeNode<DataType>* parent = nullptr,
             BSTreeNode<DataType>* left = nullptr,
             BSTreeNode<DataType>* right = nullptr)
            : key(value), parent(parent), left(left), right(right) {}

  /**
   * @brief Destruye este nodo sin destruir los nodos a los que apunta.
   */
  ~BSTreeNode() = default;

  /**
   * @brief Consulta la llave guardada en el nodo.
   * @return Copia de la llave.
   */
  inline DataType getKey() const { 
    return this->key; 
  }

  /**
   * @brief Consulta el padre del nodo.
   * @return Padre del nodo; la raíz tiene nullptr.
   */
  inline BSTreeNode<DataType>* getParent() const { 
    return this->parent; 
  }

  /**
   * @brief Consulta el hijo izquierdo.
   * @return Hijo izquierdo, o nullptr si no hay hijo.
   */
  inline BSTreeNode<DataType>* getLeft() const { 
    return this->left; 
  }

  /**
   * @brief Consulta el hijo derecho.
   * @return Hijo derecho, o nullptr si no hay hijo.
   */
  inline BSTreeNode<DataType>* getRight() const { 
    return this->right; 
  }

  /**
   * @brief Cambia el enlace al padre del nodo.
   * @param parent Nodo que quedará como padre.
   */
  inline void setParent(BSTreeNode<DataType>* parent) { 
    this->parent = parent; 
  }

  /**
   * @brief Cambia el enlace al hijo izquierdo del nodo.
   * @param left Nodo que quedará como hijo izquierdo.
   */
  inline void setLeft(BSTreeNode<DataType>* left) { 
    this->left = left; 
  }

  /**
   * @brief Cambia el enlace al hijo derecho del nodo.
   * @param right Nodo que quedará como hijo derecho.
   */
  inline void setRight(BSTreeNode<DataType>* right) { 
    this->right = right; 
  }

 private:
  DataType key;
  BSTreeNode<DataType>* parent;
  BSTreeNode<DataType>* left;
  BSTreeNode<DataType>* right;
};

/**
 * @brief Árbol binario de búsqueda que guarda llaves sin repetir.
 * @tparam DataType Tipo de llave copiable, asignable y comparable por orden e igualdad.
 */
template <typename DataType>
class BSTree {
 public:
  /**
   * @brief Crea un árbol vacío.
   */
  BSTree() : root(nullptr) {}

  /**
   * @brief Libera todos los nodos del árbol.
   */
  ~BSTree();

  /**
   * @brief Impide copiar la estructura para que dos objetos no compartan los mismos
   * nodos.
   */
  BSTree(const BSTree&) = delete;

  /**
   * @brief Impide asignar una copia que comparta los nodos de otra estructura.
   */
  BSTree& operator=(const BSTree&) = delete;

  /**
   * @brief Agrega la llave si todavía no está en el árbol.
   * @param value Llave que se quiere guardar.
   */
  void insert(const DataType& value);

  /**
   * @brief Busca la llave y la elimina si está guardada.
   * @param value Llave que se quiere eliminar.
   */
  void remove(const DataType& value);

  /**
   * @brief Imprime las llaves del subárbol en el orden izquierda, raíz y derecha.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   */
  void inorderWalk(BSTreeNode<DataType>* rootOfSubtree) const;

  /**
   * @brief Imprime las llaves del subárbol en el orden raíz, izquierda y derecha.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   */
  void preorderWalk(BSTreeNode<DataType>* rootOfSubtree) const;

  /**
   * @brief Imprime las llaves del subárbol en el orden izquierda, derecha y raíz.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   */
  void postorderWalk(BSTreeNode<DataType>* rootOfSubtree) const;

  /**
   * @brief Recorre el subárbol hasta encontrar la llave o llegar al final.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   * @param value Llave que se quiere buscar.
   * @return Nodo encontrado, o nullptr si la llave no está.
   */
  BSTreeNode<DataType>* search(const BSTreeNode<DataType>* rootOfSubtree,
                               const DataType& value) const;

  /**
   * @brief Busca la llave menor del subárbol sin usar recursión.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   * @return Nodo con la llave menor, o nullptr si el subárbol está vacío.
   */
  BSTreeNode<DataType>* getMinimum(
      const BSTreeNode<DataType>* rootOfSubtree) const;

  /**
   * @brief Busca la llave mayor del subárbol sin usar recursión.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   * @return Nodo con la llave mayor, o nullptr si el subárbol está vacío.
   */
  BSTreeNode<DataType>* getMaximum(
      const BSTreeNode<DataType>* rootOfSubtree) const;

  /**
   * @brief Busca el nodo que sigue al indicado al ordenar las llaves de menor a mayor.
   * @param node Nodo sobre el que se realiza la operación.
   * @return Siguiente nodo, o nullptr si no existe o se recibe nullptr.
   */
  BSTreeNode<DataType>* getSuccessor(const BSTreeNode<DataType>* node) const;

  /**
   * @brief Consulta la raíz del árbol.
   * @return Raíz, o nullptr si el árbol está vacío.
   */
  inline BSTreeNode<DataType>* getRoot() const { 
    return this->root; 
  }

  // Not implemented
  void fastInsert(size_t n);

 private:
  /**
   * @brief Reemplaza un subárbol por otro y actualiza su enlace con el padre.
   * @param node1 Raíz del subárbol que se va a reemplazar.
   * @param node2 Raíz del subárbol que ocupará su lugar.
   */
  void transplant(BSTreeNode<DataType>* node1, BSTreeNode<DataType>* node2);

  BSTreeNode<DataType>* root;
};

#include "BinarySearchTree.tpp"
