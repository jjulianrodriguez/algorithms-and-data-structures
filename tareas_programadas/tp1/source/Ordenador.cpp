#include "Ordenador.hpp"

// MÉTODOS AUXILIARES

void Ordenador::swap(std::uint64_t i, std::uint64_t j, std::uint64_t *A) const {
    // Realizar el swap con una variable temporal
    std::uint64_t temp = A[i];
    A[i] = A[j];
    A[j] = temp;

}

bool Ordenador::verifyInput(const std::uint64_t *A, const std::uint64_t n) const {
    return A != nullptr && n != 0;
}

// ORDENAMIENTO POR SELECCIÓN

void Ordenador::ordenamientoPorSeleccion(std::uint64_t *A, std::uint64_t n) const {
    // Verificar entrada de datos!
    if (!Ordenador::verifyInput(A, n)) {
        return;
    }

    // Algoritmo
    for (std::uint64_t i = 0; i < n - 1; ++i) {
        std::uint64_t minIndex = i;
        for (std::uint64_t j = i + 1; j < n; ++j) {
            if (A[j] < A[minIndex]) {
                minIndex = j;
            }
        }
        // Swap con minIndex + optimizacion
        if (minIndex != i) {
            Ordenador::swap(i, minIndex, A);
        }
    }
}

// ORDENAMIENTO POR INSERCCIÓN

void Ordenador::ordenamientoPorInserccion(std::uint64_t *A, std::uint64_t n) const {
    // Verificar entrada de datos!
    if (!Ordenador::verifyInput(A, n)) {
        return;
    }

    // Algoritmo
    for (std::uint64_t i = 1; i < n; ++i) {
        std::uint64_t key = A[i];
        std::uint64_t j = i;

        while (j > 0 && A[j - 1] > key) {
            A[j] = A[j - 1];
            --j;
        }
        A[j] = key;
    }
}

// ORDENAMIENTO POR MEZCLA

void Ordenador::merge(std::uint64_t* A, std::uint64_t p, std::uint64_t q, std::uint64_t r) const {
    std::uint64_t len_l = q - p + 1;
    std::uint64_t len_r = r - q;
    std::uint64_t* le = new std::uint64_t[len_l];
    std::uint64_t* ri = new std::uint64_t[len_r];

    if (le == nullptr) {
        return;
    }

    if (ri == nullptr) {
        delete[] le;
        return;
    }

    for (std::uint64_t i = 0; i < len_l; ++i) {
        le[i] = A[p + i];
    }
    for (std::uint64_t i = 0; i < len_r; ++i) {
        ri[i] = A[q + i + 1];
    }

    std::uint64_t i = 0;
    std::uint64_t j = 0;
    std::uint64_t k = p;

    while (i < len_l && j < len_r) {
        if (le[i] <= ri[j]) {
            A[k] = le[i];
            ++i;
        } else {
            A[k] = ri[j];
            ++j;
        }
        ++k;
    }
    while (j < len_r) {
        A[k] = ri[j];
        ++j;
        ++k;
    }
    while (i < len_l) {
        A[k] = le[i];
        ++i;
        ++k;
    }
    delete[] le;
    delete[] ri;
}

void Ordenador::mergeSort(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const {
    if (p >= r) {
        return;
    }

    std::uint64_t q = (p + r) / 2;

    mergeSort(A, p, q);
    mergeSort(A, q + 1, r);
    merge(A, p, q, r);
}

void Ordenador::ordenamientoPorMezcla(std::uint64_t *A, std::uint64_t n) const {
    // Verificar entrada de datos!
    if (!Ordenador::verifyInput(A, n)) {
        return;
    }
    mergeSort(A, 0, n - 1);
}

// ORDENAMIENTO POR MONTÍCULOS

void Ordenador::buildMaxHeapify(std::uint64_t* A, std::uint64_t n) const {
    for (std::uint64_t i = n / 2; i  > 0; --i) {
        maxHeapify(A, i - 1, n);
    }
}

void Ordenador::maxHeapify(std::uint64_t* A, std::uint64_t i, std::uint64_t heapSize) const {
    std::uint64_t l = left(i);
    std::uint64_t r = right(i);
    std::uint64_t largest = i;

    if (l < heapSize && A[l] > A[i]) {
        largest = l;
    }
    if (r < heapSize && A[r] > A[largest]) {
        largest = r;
    } 
    if (largest != i) {
        swap(i, largest, A);
        maxHeapify(A, largest, heapSize);
    }
}

void Ordenador::ordenamientoPorMonticulos(std::uint64_t *A, std::uint64_t n) const {
    // Verificar los datos de entrada!
    if (!verifyInput(A, n)) {
        return;
    }

    buildMaxHeapify(A, n);
    std::uint64_t heapSize = n;

    for (std::uint64_t i = n - 1; i > 0; --i) {
        swap(0, i, A);
        --heapSize;
        maxHeapify(A, 0, heapSize);
    }
}

// ORDENAMIENTO RÁPIDO

std::uint64_t Ordenador::selectRandomPivot(std::uint64_t n) const {
    std::random_device rd;
    // Genera una semilla una unica vez
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<std::uint64_t> distrib(0, n - 1);
    return (std::uint64_t)distrib(gen);
}

std::uint64_t Ordenador::partitionRandomPivot(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const {
    std::uint64_t pivot = p + selectRandomPivot(r - p + 1);
    swap(pivot, r, A);
    return partition(A, p, r);
}

std::uint64_t Ordenador::partition(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const {
    std::uint64_t x = A[r];
    std::uint64_t i = p;

    for (std::uint64_t j = p; j < r; ++j) {
        if (A[j] <= x) {
            swap(i, j, A);
            ++i;
        }
    }
    swap(i, r, A);
    return i;
}

void Ordenador::quickSortRandomPivot(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const {
    if (p >= r) {
        return;
    }
    std::uint64_t q = partitionRandomPivot(A, p, r);
    if (q > p) {
        quickSortRandomPivot(A, p, q - 1);
    }
    if (q < r) {
        quickSortRandomPivot(A, q + 1, r);
    }
}

void Ordenador::quickSort(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const {
    if (p < r) {
        std::uint64_t q = partition(A, p, r);
        if (q > 0) {
            quickSort(A, p, q - 1);
        }
        quickSort(A, q + 1, r);
    }
}

void Ordenador::ordenamientoRapido(std::uint64_t *A, std::uint64_t n, std::uint64_t flag) const {
    // Verifica los datos de entrada!
    if (!verifyInput(A, n)) {
        return;
    }
    if (flag == 0) {
        quickSort(A, 0, n - 1);

    } else if (flag == 1) {
        quickSortRandomPivot(A, 0, n - 1);
    } else {
        return;
    }
}

// ORDENAMIENTO POR RESIDUOS

std::uint64_t Ordenador::getD(std::uint64_t* A, std::uint64_t n, std::uint64_t base) const {
    std::uint64_t max = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t d = 0;
    while(max > 0) {
        max /= base;
        ++d;
    }
    return d;
}

void Ordenador::countingSort(
    std::uint64_t* A, 
    std::uint64_t n, 
    std::uint64_t k,
    std::uint64_t base,
    std::uint64_t* B,
    std::uint64_t* C
    ) const {

    for (std::uint64_t i = 0; i < base; ++i) {
        C[i] = 0;
    }

    for (std::uint64_t i = 0; i < n; ++i) {
        std::uint64_t d = (A[i] / k) % base;
        C[d]++;
    }
    for (std::uint64_t j = 1; j < base; ++j) {
        C[j] += C[j - 1];
    }
    for (std::uint64_t j = n; j > 0; --j) {
        std::uint64_t value = A[j - 1];
        std::uint64_t d = (value / k) % base;
        B[C[d] - 1] = value;
        C[d]--;
    }
}


void Ordenador::radixSort(std::uint64_t* A, std::uint64_t n, std::uint64_t d, std::uint64_t base) const {
    std::uint64_t exp = 1;
    std::uint64_t* B = new std::uint64_t[n];
    std::uint64_t* C = new std::uint64_t[base];

    if (B == nullptr) {
        return;
    }

    if (C == nullptr) {
        delete[] B;
        return;
    }

    for (std::uint64_t i = 0; i < d; ++i) {
        countingSort(A, n, exp, base, B, C);
        for (std::uint64_t j = 0; j < n; ++j) {
            A[j] = B[j];
        }
        exp *= base;
    }
    delete[] B;
    delete[] C;
}

void Ordenador::ordenamientoPorResiduos(std::uint64_t *A, std::uint64_t n, std::uint64_t r) const {
    if (!verifyInput(A, n) || n < 2 || r < 1 || r > 20) {
        return;
    }
    std::uint64_t base = std::uint64_t{1} << r;
    std::uint64_t d = getD(A, n, base);
    radixSort(A, n, d, base);
}
