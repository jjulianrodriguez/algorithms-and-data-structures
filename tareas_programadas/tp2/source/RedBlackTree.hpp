/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
*/

/**
 * @file RedBlackTree.hpp
 * @brief Árbol rojinegro que usa colores y rotaciones para mantenerse balanceado.
 */
#pragma once

/**
 * @brief Colores que puede tener un nodo del árbol rojinegro.
 */
enum colors { RED, BLACK };

template <typename DataType>
class RBTree;

/**
 * @brief Nodo que guarda una llave, sus enlaces al padre e hijos y su color.
 * @tparam DataType Tipo de la llave guardada.
 */
template <typename DataType>
class RBTreeNode {
 public:
  friend class RBTree<DataType>;

  /**
   * @brief Crea un nodo con los valores iniciales.
   */
  RBTreeNode() = default;

  /**
   * @brief Crea un nodo con la llave, los enlaces y el color indicados.
   * @param value Llave que se quiere guardar.
   * @param parent Nodo que quedará como padre.
   * @param left Nodo que quedará como hijo izquierdo.
   * @param right Nodo que quedará como hijo derecho.
   * @param c Color inicial del nodo; rojo por defecto.
   */
  RBTreeNode(const DataType &value, RBTreeNode<DataType> *parent = nullptr,
             RBTreeNode<DataType> *left = nullptr,
             RBTreeNode<DataType> *right = nullptr, enum colors c = RED)
             : key(value), parent(parent), left(left), right(right), color(c) {}

  /**
   * @brief Destruye este nodo sin destruir los nodos a los que apunta.
   */
  ~RBTreeNode() = default;

  /**
   * @brief Consulta la llave guardada en el nodo.
   * @return Copia de la llave.
   */
  inline DataType getKey() const {
    return this->key;
  }

  /**
   * @brief Consulta el padre del nodo.
   * @return Padre del nodo; en el árbol, la raíz tiene como padre al centinela.
   */
  inline RBTreeNode<DataType> *getParent() const {
    return this->parent;
  }

  /**
   * @brief Consulta el hijo izquierdo.
   * @return Hijo izquierdo, o el centinela si no hay hijo en el árbol.
   */
  inline RBTreeNode<DataType> *getLeft() const {
    return this->left;
  }

  /**
   * @brief Consulta el hijo derecho.
   * @return Hijo derecho, o el centinela si no hay hijo en el árbol.
   */
  inline RBTreeNode<DataType> *getRight() const {
    return this->right;
  }

  /**
   * @brief Cambia la llave del nodo.
   * @param key Nueva llave del nodo.
   */
  inline void setKey(DataType key) {
    this->key = key;
  }

  /**
   * @brief Cambia el enlace al padre del nodo.
   * @param parent Nodo que quedará como padre.
   */
  inline void setParent(RBTreeNode<DataType> *parent) {
    this->parent = parent;
  }

  /**
   * @brief Cambia el enlace al hijo izquierdo del nodo.
   * @param left Nodo que quedará como hijo izquierdo.
   */
  inline void setLeft(RBTreeNode<DataType> *left) {
    this->left = left;
  }

  /**
   * @brief Cambia el enlace al hijo derecho del nodo.
   * @param right Nodo que quedará como hijo derecho.
   */
  inline void setRight(RBTreeNode<DataType> *right) {
    this->right = right;
  }

  /**
   * @brief Cambia el color del nodo.
   * @param newColor Nuevo color del nodo: RED o BLACK.
   */
  inline void setColor(enum colors newColor) {
    this->color = newColor;
  }

 private:
  /**
   * @brief Consulta el color del nodo.
   * @return Color actual: RED o BLACK.
   */
  inline enum colors getColor() const {
    return this->color;
  }

  DataType key;
  RBTreeNode<DataType> *parent;
  RBTreeNode<DataType> *left;
  RBTreeNode<DataType> *right;
  enum colors color;
};


/**
 * @brief Árbol rojinegro que usa colores y rotaciones para mantenerse balanceado.
 * @tparam DataType Tipo de llave copiable, asignable y comparable por orden e igualdad.
 */
template <typename DataType>
class RBTree {
 public:
  /**
   * @brief Crea un árbol vacío y su centinela negro.
   */
  RBTree();

  /**
   * @brief Libera todos los nodos y el centinela.
   */
  ~RBTree();

  /**
   * @brief Impide copiar la estructura para que dos objetos no compartan los mismos
   * nodos.
   */
  RBTree(const RBTree&) = delete;

  /**
   * @brief Impide asignar una copia que comparta los nodos de otra estructura.
   */
  RBTree& operator=(const RBTree&) = delete;

  /**
   * @brief Agrega la llave si todavía no está en el árbol.
   * @param value Llave que se quiere guardar.
   */
  void insert(const DataType &value);

  /**
   * @brief Busca la llave y la elimina si está guardada.
   * @param value Llave que se quiere eliminar.
   */
  void remove(const DataType &value);

  /**
   * @brief Recorre el subárbol hasta encontrar la llave o llegar al final.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   * @param value Llave que se quiere buscar.
   * @return Nodo encontrado, o nullptr si la llave no está.
   */
  RBTreeNode<DataType> *search(const RBTreeNode<DataType> *rootOfSubtree,
                               const DataType &value) const;

  /**
   * @brief Busca la llave menor del subárbol sin usar recursión.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   * @return Nodo con la llave menor, o nullptr si el subárbol está vacío.
   */
  RBTreeNode<DataType> *getMinimum(
      const RBTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Busca la llave mayor del subárbol sin usar recursión.
   * @param rootOfSubtree Raíz del subárbol donde comienza la operación.
   * @return Nodo con la llave mayor, o nullptr si el subárbol está vacío.
   */
  RBTreeNode<DataType> *getMaximum(
      const RBTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Busca el nodo que sigue al indicado al ordenar las llaves de menor a mayor.
   * @param node Nodo sobre el que se realiza la operación.
   * @return Siguiente nodo, o nullptr si no existe o se recibe nullptr o el centinela.
   */
  RBTreeNode<DataType> *getSuccessor(const RBTreeNode<DataType> *node) const;

  /**
   * @brief Consulta la raíz del árbol.
   * @return Raíz, o el centinela si el árbol está vacío.
   */
  inline RBTreeNode<DataType> *getRoot() const {
    return this->root;
  }

  /**
   * @brief Da acceso al centinela de la estructura.
   * @return Nodo centinela; no representa una llave almacenada.
   */
  inline RBTreeNode<DataType> *getNil() const {
    return this->nil;
  }

 private:
  /**
   * @brief Ajusta colores y enlaces para recuperar el balance después de insertar.
   * @param node Nodo sobre el que se realiza la operación.
   */
  void insertFixUp(RBTreeNode<DataType> *node);
  /**
   * @brief Ajusta colores y enlaces para recuperar el balance después de eliminar.
   * @param node Nodo sobre el que se realiza la operación.
   */
  void removeFixUp(RBTreeNode<DataType> *node);
  /**
   * @brief Reemplaza un subárbol por otro y actualiza su enlace con el padre.
   * @param node1 Raíz del subárbol que se va a reemplazar.
   * @param node2 Raíz del subárbol que ocupará su lugar.
   */
  void transplant(RBTreeNode<DataType> *node1, RBTreeNode<DataType> *node2);
  /**
   * @brief Gira el subárbol hacia la derecha sin cambiar el orden de las llaves.
   * @param node Nodo sobre el que se realiza la operación.
   */
  void rightRotate(RBTreeNode<DataType> *node);
  /**
   * @brief Gira el subárbol hacia la izquierda sin cambiar el orden de las llaves.
   * @param node Nodo sobre el que se realiza la operación.
   */
  void leftRotate(RBTreeNode<DataType> *node);

  RBTreeNode<DataType> *root;
  RBTreeNode<DataType> *nil;
};

#include "RedBlackTree.tpp"
