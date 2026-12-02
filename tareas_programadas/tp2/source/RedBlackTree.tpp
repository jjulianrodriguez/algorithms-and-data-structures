#include "RedBlackTree.hpp"

template <typename DataType>
inline RBTree<DataType>::RBTree() {
    this->nil = new RBTreeNode<DataType>(DataType{}, nullptr, nullptr, nullptr, BLACK);
    this->nil->parent = this->nil;
    this->nil->left = this->nil;
    this->nil->right = this->nil;
    this->root = this->nil;
}

template <typename DataType>
RBTree<DataType>::~RBTree() {
    RBTreeNode<DataType>* current = this->root;

    while (current != this->nil) {
        if (current->left != this->nil) {
            current = current->left;
        } else if (current->right != this->nil) {
            current = current->right;
        } else {
            RBTreeNode<DataType>* parent = current->parent;
            if (parent != this->nil) {
                if (current == parent->left) {
                    parent->left = this->nil;
                } else {
                    parent->right = this->nil;
                }
            }
            delete current;
            current = parent;
        }
    }
    delete this->nil;
}

template <typename DataType>
void RBTree<DataType>::insert(const DataType &value)
{
    RBTreeNode<DataType>* current = this->root;
    RBTreeNode<DataType>* parent = this->nil;

    while (current != this->nil) {
        parent = current;
        if (value < current->key) {
            current = current->left;
        } else if (value > current->key) {
            current = current->right;
        } else {
            return;
        }
    }

    RBTreeNode<DataType>* newNode = new RBTreeNode<DataType>(
        value, parent, this->nil, this->nil, RED);

    if (parent == this->nil) {
        this->root = newNode;
    } else if (newNode->key < parent->key) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    this->insertFixUp(newNode);
}

template <typename DataType>
void RBTree<DataType>::insertFixUp(RBTreeNode<DataType> *node) {
    RBTreeNode<DataType>* uncle = nullptr;

    while (node->parent->color == RED) {
        if (node->parent == node->parent->parent->left) {
            uncle = node->parent->parent->right;
            if (uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    this->leftRotate(node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                this->rightRotate(node->parent->parent);
            }
        } else {
            uncle = node->parent->parent->left;
            if (uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    node = node->parent;
                    this->rightRotate(node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                this->leftRotate(node->parent->parent);
            }
        }
    }
    this->root->color = BLACK;
}

template <typename DataType>
void RBTree<DataType>::remove(const DataType &value) {
    RBTreeNode<DataType> *node = this->search(this->root, value);
    if (node == nullptr || node == this->nil) {
        return;
    }
    RBTreeNode<DataType> *y = node;
    RBTreeNode<DataType> *x = nullptr;
    enum colors originalColor = y->color;
    if (node->left == this->nil) {
        x = node->right;
        this->transplant(node, node->right);
    } else if (node->right == this->nil) {
        x = node->left;
        this->transplant(node, node->left);
    } else {
        y = this->getMinimum(node->right);
        originalColor = y->color;
        x = y->right;
        if (y != node->right) {
            this->transplant(y, y->right);
            y->right = node->right;
            y->right->parent = y;
        } else {
            x->parent = y;
        }
        this->transplant(node, y);
        y->left = node->left;
        y->left->parent = y;
        y->color = node->color;
    }
    if (originalColor == BLACK) {
        this->removeFixUp(x);
    }
    delete node;
}

template <typename DataType>
void RBTree<DataType>::removeFixUp(RBTreeNode<DataType> *node) {
    RBTreeNode<DataType> *w = nullptr;
    while (node != this->root && node->color == BLACK) {
        if (node == node->parent->left) {
            w = node->parent->right;
            if (w->color == RED) {
                w->color = BLACK;
                node->parent->color = RED;
                this->leftRotate(node->parent);
                w = node->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                node = node->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    this->rightRotate(w);
                    w = node->parent->right;
                }
                w->color = node->parent->color;
                node->parent->color = BLACK;
                w->right->color = BLACK;
                this->leftRotate(node->parent);
                node = this->root;
            }
        } else {
            w = node->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                node->parent->color = RED;
                this->rightRotate(node->parent);
                w = node->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                node = node->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    this->leftRotate(w);
                    w = node->parent->left;
                }
                w->color = node->parent->color;
                node->parent->color = BLACK;
                w->left->color = BLACK;
                this->rightRotate(node->parent);
                node = this->root;
            }
        }
    }
    node->color = BLACK;
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::search(
    const RBTreeNode<DataType>* rootOfSubtree, const DataType& value) const {
    const RBTreeNode<DataType>* current = rootOfSubtree;
    while (current != nullptr && current != this->nil && current->key != value) {
        current = value < current->key ? current->left : current->right;
    }
    if (current == this->nil) {
        return nullptr;
    }
    return const_cast<RBTreeNode<DataType>*>(current);
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getMinimum(
    const RBTreeNode<DataType>* rootOfSubtree) const {
    const RBTreeNode<DataType>* current = rootOfSubtree;
    if (current == nullptr || current == this->nil) {
        return nullptr;
    }
    while (current->left != this->nil) {
        current = current->left;
    }
    return const_cast<RBTreeNode<DataType>*>(current);
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getMaximum(
    const RBTreeNode<DataType>* rootOfSubtree) const {
    const RBTreeNode<DataType>* current = rootOfSubtree;
    if (current == nullptr || current == this->nil) {
        return nullptr;
    }
    while (current->right != this->nil) {
        current = current->right;
    }
    return const_cast<RBTreeNode<DataType>*>(current);
}

template <typename DataType>
RBTreeNode<DataType>* RBTree<DataType>::getSuccessor(
    const RBTreeNode<DataType>* node) const {
    if (node == nullptr || node == this->nil) {
        return nullptr;
    }
    if (node->right != this->nil) {
        return this->getMinimum(node->right);
    }
    const RBTreeNode<DataType>* current = node;
    RBTreeNode<DataType>* parent = current->parent;
    while (parent != this->nil && current == parent->right) {
        current = parent;
        parent = parent->parent;
    }
    if (parent == this->nil) {
        return nullptr;
    }
    return parent;
}

template <typename DataType>
void RBTree<DataType>::transplant(RBTreeNode<DataType> *node1, RBTreeNode<DataType> *node2) {
    if (node1->parent == this->nil) {
        this->root = node2;
    } else if (node1 == node1->parent->left) {
        node1->parent->left = node2;
    } else {
        node1->parent->right = node2;
    }
    node2->parent = node1->parent;
}

template <typename DataType>
void RBTree<DataType>::leftRotate(RBTreeNode<DataType> *node) {
    RBTreeNode<DataType> *y = node->right;
    node->right = y->left;
    if (y->left != this->nil) {
        y->left->parent = node;
    }
    y->parent = node->parent;
    if (node->parent == this->nil) {
        this->root = y;
    } else if (node == node->parent->left) {
        node->parent->left = y;
    } else {
        node->parent->right = y;
    }
    y->left = node;
    node->parent = y;
}

template <typename DataType>
void RBTree<DataType>::rightRotate(RBTreeNode<DataType> *node) {
    RBTreeNode<DataType> *y = node->left;
    node->left = y->right;
    if (y->right != this->nil) {
        y->right->parent = node;
    }
    y->parent = node->parent;
    if (node->parent == this->nil) {
        this->root = y;
    } else if (node == node->parent->right) {
        node->parent->right = y;
    } else {
        node->parent->left = y;
    }
    y->right = node;
    node->parent = y;
}