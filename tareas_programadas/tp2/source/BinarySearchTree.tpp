#include "BinarySearchTree.hpp"

template <typename DataType>
BSTree<DataType>::~BSTree() {
    BSTreeNode<DataType>* current = this->root;
    while (current != nullptr) {
        if (current->left != nullptr) {
            current = current->left;
        } else if (current->right != nullptr) {
            current = current->right;
        } else {
            BSTreeNode<DataType>* parent = current->parent;
            if (parent != nullptr) {
                if (current == parent->left) {
                    parent->left = nullptr;
                } else {
                    parent->right = nullptr;
                }
            }
            delete current;
            current = parent;
        }
    }
    this->root = nullptr;
}

template <typename DataType>
void BSTree<DataType>::insert(const DataType& value) {
    BSTreeNode<DataType>* parent = nullptr;
    BSTreeNode<DataType>* current = this->root;
    bool insertLeft = false;
    while (current != nullptr) {
        parent = current;
        if (value < current->key) {
            insertLeft = true;
            current = current->left;
        } else if (current->key < value) {
            insertLeft = false;
            current = current->right;
        } else {
            return; 
        }
    }

    BSTreeNode<DataType>* newNode = new BSTreeNode<DataType>(value, parent);
    if (parent == nullptr) {
        this->root = newNode;
    } else if (insertLeft) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
}

template <typename DataType>
void BSTree<DataType>::remove(const DataType& value) {
    BSTreeNode<DataType>* current = this->search(this->root, value);
    if (current == nullptr) {
        return;
    }

    if (current->left == nullptr) {
        this->transplant(current, current->right);
    } else if (current->right == nullptr) {
        this->transplant(current, current->left);
    } else {
        BSTreeNode<DataType>* successor = this->getMinimum(current->right);
        if (successor != current->right) {
            this->transplant(successor, successor->right);
            successor->right = current->right;
            successor->right->parent = successor;
        }
        this->transplant(current, successor);
        successor->left = current->left;
        successor->left->parent = successor;
    }

    delete current;
}

template <typename DataType>
void BSTree<DataType>::inorderWalk(BSTreeNode<DataType>* rootOfSubtree) const {
    BSTreeNode<DataType>* current = this->getMinimum(rootOfSubtree);
    BSTreeNode<DataType>* last = this->getMaximum(rootOfSubtree);

    while (current != nullptr) {
        std::cout << "[" << current->key << "]";
        if (current == last) {
            break;
        }
        current = this->getSuccessor(current);
    }
}

template <typename DataType>
void BSTree<DataType>::preorderWalk(BSTreeNode<DataType>* rootOfSubtree) const {
    BSTreeNode<DataType>* current = rootOfSubtree;

    while (current != nullptr) {
        std::cout << "[" << current->key << "]";
        if (current->left != nullptr) {
            current = current->left;
        } else if (current->right != nullptr) {
            current = current->right;
        } else {
            while (current != rootOfSubtree &&
                   (current->parent->right == nullptr ||
                    current == current->parent->right)) {
                current = current->parent;
            }
            if (current == rootOfSubtree) {
                break;
            }
            current = current->parent->right;
        }
    }
}

template <typename DataType>
void BSTree<DataType>::postorderWalk(BSTreeNode<DataType>* rootOfSubtree) const {
    if (rootOfSubtree == nullptr) {
        return;
    }

    BSTreeNode<DataType>* current = rootOfSubtree;
    BSTreeNode<DataType>* previous = rootOfSubtree->parent;
    BSTreeNode<DataType>* boundary = rootOfSubtree->parent;

    while (current != boundary) {
        BSTreeNode<DataType>* next = nullptr;

        if (previous == current->parent) {
            if (current->left != nullptr) {
                next = current->left;
            } else if (current->right != nullptr) {
                next = current->right;
            } else {
                std::cout << "[" << current->key << "]";
                next = current->parent;
            }
        } else if (previous == current->left && current->right != nullptr) {
            next = current->right;
        } else {
            std::cout << "[" << current->key << "]";
            next = current->parent;
        }

        previous = current;
        current = next;
    }
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::search(
    const BSTreeNode<DataType>* rootOfSubtree, const DataType& value) const {
    const BSTreeNode<DataType>* current = rootOfSubtree;
    while (current != nullptr && current->key != value) {
        current = value < current->key ? current->left : current->right;
    }
    return const_cast<BSTreeNode<DataType>*>(current);
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getMinimum(
    const BSTreeNode<DataType>* rootOfSubtree) const {
    const BSTreeNode<DataType>* current = rootOfSubtree;
    if (current == nullptr) {
        return nullptr;
    }
    while (current->left != nullptr) {
        current = current->left;
    }
    return const_cast<BSTreeNode<DataType>*>(current);
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getMaximum(
    const BSTreeNode<DataType>* rootOfSubtree) const {
    const BSTreeNode<DataType>* current = rootOfSubtree;
    if (current == nullptr) {
        return nullptr;
    }
    while (current->right != nullptr) {
        current = current->right;
    }
    return const_cast<BSTreeNode<DataType>*>(current);
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getSuccessor(
    const BSTreeNode<DataType>* node) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (node->right != nullptr) {
        return this->getMinimum(node->right);
    }
    const BSTreeNode<DataType>* current = node;
    BSTreeNode<DataType>* parent = current->parent;
    while (parent != nullptr && current == parent->right) {
        current = parent;
        parent = parent->parent;
    }
    return parent;
}

template <typename DataType>
void BSTree<DataType>::transplant(BSTreeNode<DataType>* node1,
                                  BSTreeNode<DataType>* node2) {
    if (node1->parent == nullptr) {
        this->root = node2;
    } else if (node1 == node1->parent->left) {
        node1->parent->left = node2;
    } else {
        node1->parent->right = node2;
    }
    if (node2 != nullptr) {
        node2->parent = node1->parent;
    }
}
