#pragma once
#include "DoublyLinkedList.hpp"

template <typename DataType>
DLList<DataType>::~DLList() {
    DLListNode<DataType>* current = this->nil->next;
    while (current != this->nil) {
        DLListNode<DataType>* next = current->next;
        delete current;
        current = next;
    }
    delete this->nil;
}

template <typename DataType>
void DLList<DataType>::insert(const DataType& value) {
    DLListNode<DataType>* previous = this->nil->prev;
    DLListNode<DataType>* newNode = new DLListNode<DataType>(value, previous->next, previous);
    previous->next->prev = newNode;
    previous->next = newNode;
}

template <typename DataType>
DLListNode<DataType>* DLList<DataType>::search(const DataType& value) const {
    this->nil->key = value;
    DLListNode<DataType>* current = this->nil->next;
    while (current->key != value) {
        current = current->next;
    }
    return current == this->nil ? nullptr : current;
}

template <typename DataType>
void DLList<DataType>::remove(const DataType& value) {
    this->remove(this->search(value));
}

template <typename DataType>
void DLList<DataType>::remove(DLListNode<DataType>* node) {
    if (node == nullptr || node == this->nil) {
        return;
    }

    node->prev->next = node->next;
    node->next->prev = node->prev;
    delete node;
}
