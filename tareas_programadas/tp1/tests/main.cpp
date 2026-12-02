#include <iostream>
#include <cstdint>
#include <random>
#include <vector>
#include <chrono>
#include <string>
#include <limits>

#include "../source/Ordenador.hpp"

const std::uint64_t MIL = 1000;
const std::uint64_t DIEZMIL = 10000;
const std::uint64_t CIENMIL = 100000;
const std::uint64_t MILLON = 1000000;

bool verify(std::uint64_t* A, std::uint64_t n) {
    for (std::uint64_t i = 0; i < n; ++i) {
        if (i == n - 1) {
            break;
        }
        if (A[i] > A[i + 1]) {
            return false;
        }
    }
    return true;
}

std::uint64_t* generate_random_array(std::uint64_t n) {
    std::uint64_t* array = new std::uint64_t[n]();

    std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<std::uint64_t> dist(
        0,
        std::numeric_limits<std::uint64_t>::max()
    );

    for (std::uint64_t i = 0; i < n; ++i) {
        array[i] = dist(gen);
    }

    return array;
}

std::uint64_t* copyArray(std::uint64_t* array, std::uint64_t n) {
    std::uint64_t* clone = new std::uint64_t[n]();

    for (std::uint64_t i = 0; i < n; ++i) {
        clone[i] = array[i];
    }
    return clone;
}

void printArray(std::uint64_t* array, std::uint64_t n) {
    std::cout << "[";
    for (std::uint64_t i = 0; i < n; ++i) {
        std::cout << array[i] << (i != (n - 1) ? ", " : "");

    }
    std::cout << "]\n";
}

struct Test {
    std::string name;
    void (Ordenador::*function)(std::uint64_t*, std::uint64_t) const;
};

struct QuickTest {
    std::uint64_t flag;
    std::string name;
    void (Ordenador::*function)(std::uint64_t*, std::uint64_t, std::uint64_t) const;
};

struct RadixTest {
    std::uint64_t r;
    std::string name;
    void (Ordenador::*function)(std::uint64_t*, std::uint64_t, std::uint64_t) const;
};

std::vector<Test> sorts = {
    {"Selection sort", &Ordenador::ordenamientoPorSeleccion},
    {"Insertion sort", &Ordenador::ordenamientoPorInserccion},
    {"Merge sort", &Ordenador::ordenamientoPorMezcla},
    {"Heap sort", &Ordenador::ordenamientoPorMonticulos},
};

std::vector<QuickTest> quickSorts = {
    {0, "Quick sort - Lomuto partition", &Ordenador::ordenamientoRapido},
    {1, "Quick sort - Random pivot", &Ordenador::ordenamientoRapido},
};

std::vector<RadixTest> radixSorts = {
    {9, "Radix sort - r=9", &Ordenador::ordenamientoPorResiduos},
    {13, "Radix sort - r=13", &Ordenador::ordenamientoPorResiduos},
    {16, "Radix sort - r=16", &Ordenador::ordenamientoPorResiduos},
    {19, "Radix sort - r=19 ", &Ordenador::ordenamientoPorResiduos},
};

void run(    
    std::uint64_t* mil,
    std::uint64_t* diezMil,
    std::uint64_t* cienMil,
    std::uint64_t* millon) {
    Ordenador ordenador;


    std::cout << "MIl\n";
    for (auto& sort : sorts) {
        std::uint64_t* copy = copyArray(mil, MIL);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, MIL);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, MIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : quickSorts) {
        std::uint64_t* copy = copyArray(mil, MIL);
        std::uint64_t flag = sort.flag == 0 ? 0 : 1;
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, MIL, flag);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, MIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : radixSorts) {
        std::uint64_t* copy = copyArray(mil, MIL);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, MIL, sort.r);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, MIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    std::cout << "DIEZ MIl\n";
    for (auto& sort : sorts) {
        std::uint64_t* copy = copyArray(diezMil, DIEZMIL);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, DIEZMIL);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, DIEZMIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : quickSorts) {
        std::uint64_t* copy = copyArray(diezMil, DIEZMIL);
        std::uint64_t flag = sort.flag == 0 ? 0 : 1;
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, DIEZMIL, flag);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, DIEZMIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : radixSorts) {
        std::uint64_t* copy = copyArray(diezMil, DIEZMIL);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, DIEZMIL, sort.r);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, DIEZMIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    std::cout << "CIEN MIL\n";
    for (auto& sort : sorts) {
        std::uint64_t* copy = copyArray(cienMil, CIENMIL);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, CIENMIL);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, CIENMIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : quickSorts) {
        std::uint64_t* copy = copyArray(cienMil, CIENMIL);
        std::uint64_t flag = sort.flag == 0 ? 0 : 1;
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, CIENMIL, flag);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, CIENMIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : radixSorts) {
        std::uint64_t* copy = copyArray(cienMil, CIENMIL);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, CIENMIL, sort.r);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, CIENMIL)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    std::cout << "MILLON\n";
    for (auto& sort : sorts) {
        std::uint64_t* copy = copyArray(millon, MILLON);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, MILLON);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, MILLON)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : quickSorts) {
        std::uint64_t* copy = copyArray(millon, MILLON);
        std::uint64_t flag = sort.flag == 0 ? 0 : 1;
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, MILLON, flag);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, MILLON)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }

    for (auto& sort : radixSorts) {
        std::uint64_t* copy = copyArray(millon, MILLON);
        std::cout << sort.name << std::endl;
        auto start = std::chrono::steady_clock::now();
        (ordenador.*(sort.function))(copy, MILLON, sort.r);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;
        std::cout << "Duracion: " << duration.count() << " ms\n";
        if (!verify(copy, MILLON)) {
            std::cout << "No se pudo ordenar el arreglo\n\n";
        }
        delete[] copy;
    }
}

int main() {
    std::uint64_t* mil = generate_random_array(MIL);
    std::uint64_t* diezMil = generate_random_array(DIEZMIL);
    std::uint64_t* cienMil = generate_random_array(CIENMIL);
    std::uint64_t* millon = generate_random_array(MILLON);

    run(mil, diezMil, cienMil, millon);
    run(mil, diezMil, cienMil, millon);
    run(mil, diezMil, cienMil, millon);

    delete[] mil;
    delete[] diezMil;
    delete[] cienMil;
    delete[] millon;
    return 0;
}