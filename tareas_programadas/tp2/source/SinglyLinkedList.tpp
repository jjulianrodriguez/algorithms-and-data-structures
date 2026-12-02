#pragma once
#include "SinglyLinkedList.hpp"

template <typename DataType>
SLList<DataType>::~SLList() {
    SLListNode<DataType>* current = this->nil->next;
    while (current != this->nil) {
        SLListNode<DataType>* next = current->next;
        delete current;
        current = next;
    }
    delete this->nil;
}

template <typename DataType>
void SLList<DataType>::insert(const DataType& value) {
    SLListNode<DataType>* previous = this->nil;
    SLListNode<DataType>* current = this->nil->next;
    SLListNode<DataType>* newNode = new SLListNode<DataType>(value, current);
    previous->next = newNode;
}

template <typename DataType>
SLListNode<DataType>* SLList<DataType>::search(const DataType& value) const {
    this->nil->key = value;
    SLListNode<DataType>* current = this->nil->next;
    while (current->key != value) {
        current = current->next;
    }
    return current == this->nil ? nullptr : current;
}

template <typename DataType>
void SLList<DataType>::remove(const DataType& value) {
    SLListNode<DataType>* previous = this->nil;
    SLListNode<DataType>* current = this->nil->next;

    while (current != this->nil && current->key != value) {
        previous = current;
        current = current->next;
    }

    if (current != this->nil) {
        previous->next = current->next;
        delete current;
    }
}
