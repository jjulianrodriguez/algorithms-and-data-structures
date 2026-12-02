#include "MinHeap.hpp"

#include <utility>

void MinHeap::swapNodes(int i, int j) {
    std::swap(this->heap[i], this->heap[j]);
    this->position[this->heap[i].vertice] = i;
    this->position[this->heap[j].vertice] = j;
}

void MinHeap::siftUp(int i) {
    while (i > 0 && this->heap[i].key < this->heap[this->parent(i)].key) {
        int p = this->parent(i);
        this->swapNodes(i, p);
        i = p;
    }
}

void MinHeap::siftDown(int i) {
    const int n = static_cast<int>(this->heap.size());
    while (true) {
        int smallest = i;
        int l = this->left(i);
        int r = this->right(i);

        if (l < n && this->heap[l].key < this->heap[smallest].key) {
            smallest = l;
        }
        if (r < n && this->heap[r].key < this->heap[smallest].key) {
            smallest = r;
        }
        if (smallest == i) {
            break;
        }
        this->swapNodes(i, smallest);
        i = smallest;
    }
}

void MinHeap::insert(int vertice, double key) {
    this->heap.push_back({vertice, key});
    int idx = static_cast<int>(this->heap.size()) - 1;
    this->position[vertice] = idx;
    this->siftUp(idx);
}

int MinHeap::extractMin() {
    if (this->isEmpty()) {
        return -1;
    }
    int minVertice = this->heap[0].vertice;
    int last = static_cast<int>(this->heap.size()) - 1;

    this->swapNodes(0, last);
    this->heap.pop_back();
    this->position[minVertice] = -1;  

    if (!this->heap.empty()) {
        this->siftDown(0);
    }
    return minVertice;
}

void MinHeap::decreaseKey(int vertice, double newKey) {
    int i = this->position[vertice];
    if (i == -1) {
        return;
    }
    if (newKey < this->heap[i].key) {
        this->heap[i].key = newKey;
        this->siftUp(i);
    }
}
