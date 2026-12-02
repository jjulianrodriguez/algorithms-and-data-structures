#include "OpenAddressHashTable.hpp"

template <typename DataType>
void OpenAddressHashTable<DataType>::insert(const DataType& value) {
    this->lastCollisions = 0;
    this->lastExamined = 0;
    size_t i = 0;
    while (i < this->size) {
        size_t index = this->doubleHashFunction(value, i);
        ++this->lastExamined;
        if (this->states[index] != OCUPADO) {
            this->table[index] = value;
            this->states[index] = OCUPADO;
            return;
        }
        ++this->lastCollisions;
        ++i;
    }
}

template <typename DataType>
size_t OpenAddressHashTable<DataType>::search(const DataType &value) const {
  this->lastCollisions = 0;
  this->lastExamined = 0;
  size_t i = 0;
  while (i < this->size) {
    size_t index = this->doubleHashFunction(value, i);
    ++this->lastExamined;
    if (this->states[index] == LIBRE) {
      return static_cast<size_t>(-1);
    }
    if (this->states[index] == OCUPADO && this->table[index] == value) {
        return index;
    }
    if (this->states[index] == OCUPADO) {
      ++this->lastCollisions;
    }
    ++i;
  }
  return static_cast<size_t>(-1);
}

template <typename DataType>
void OpenAddressHashTable<DataType>::remove(const DataType &value) {
  this->lastCollisions = 0;
  this->lastExamined = 0;
  size_t i = 0;
  while (i < this->size) {
    size_t index = this->doubleHashFunction(value, i);
    ++this->lastExamined;
    if (this->states[index] == LIBRE) {
      return;
    }
    if (this->states[index] == OCUPADO && this->table[index] == value) {
      this->table[index] = 0;
      this->states[index] = ELIMINADO;
      return;
    }
    if (this->states[index] == OCUPADO) {
      ++this->lastCollisions;
    }
    ++i;
  }
}

template <typename DataType>
size_t OpenAddressHashTable<DataType>::hashFunction(const DataType &value) const {
  std::uint64_t key = (std::uint64_t)value;
  key *= key;
  key += 0xB5AD4ECEDA1CE2A9ULL;
  return (size_t)((key >> 22) & ((1ULL << 20) - 1));
}

template <typename DataType>
size_t OpenAddressHashTable<DataType>::doubleHashFunction(const DataType &value, size_t index) const {
    constexpr std::uint64_t m = 1ULL << 20;
    const std::uint64_t key = (std::uint64_t)value;

    const std::uint64_t h1 = hashFunction(value);
    const std::uint64_t h2 = 2 * (key % (m / 2)) + 1;

    return static_cast<size_t>((h1 + index * h2) % m);
}
