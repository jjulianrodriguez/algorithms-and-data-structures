#pragma once
#include "Controller.hpp"

template <typename DataType>
Controller<DataType>::Controller()
    : bsTree(nullptr), chainedHashTable(nullptr), dlList(nullptr),
      openAddressHashTable(nullptr), rbTree(nullptr), slList(nullptr),
      gen(12345) {
    this->times.resize(6, std::vector<double>(6, 0.0));
}

template <typename DataType>
Controller<DataType>::~Controller() {
    this->clearStructures();
}

template <typename DataType>
int Controller<DataType>::run() {
    this->gen.seed(12345);

    for (int i = 0; i < ROUNDS; ++i) {
        std::cout << "RONDA #" << i + 1 << std::endl;
        this->generateValues();

        std::cout << "TIEMPOS DE EJECUCIÓN \nNúmeros pseudoaleatorios sin ordenar" << std::endl;
        this->runInsert(0);
        this->runSearch(1);
        this->runRemove(2);

        std::cout << "TIEMPOS DE EJECUCIÓN \nNúmeros pseudoaleatorios ordenados" << std::endl;
        this->runInsert(3);
        this->runSearch(4);
        this->runRemove(5);
    }

    this->clearStructures();
    return this->runCollisionStatistics();
}

template <typename DataType>
std::uint64_t Controller<DataType>::generateRandomNumber() {
    std::uniform_int_distribution<std::uint64_t> distrib;
    return distrib(this->gen);
}

template <typename DataType>
void Controller<DataType>::generateValues(std::vector<uint64_t>* vector, std::size_t size) {
    std::vector<uint64_t>& values = vector == nullptr ? this->values : *vector;
    
    values.clear();
    values.reserve(size);

    while (values.size() < size) {
        while (values.size() < size) {
            values.push_back(this->generateRandomNumber());
        }

        std::sort(values.begin(), values.end());

        std::size_t uniqueCount = 0;
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (uniqueCount == 0 ||
                values[i] != values[uniqueCount - 1]) {
                values[uniqueCount] = values[i];
                ++uniqueCount;
            }
        }
        values.resize(uniqueCount);
    }

    std::shuffle(values.begin(), values.end(), this->gen);
}

template <typename DataType>
void Controller<DataType>::clearStructures() {
    delete this->bsTree;
    this->bsTree = nullptr;
    delete this->chainedHashTable;
    this->chainedHashTable = nullptr;
    delete this->dlList;
    this->dlList = nullptr;
    delete this->openAddressHashTable;
    this->openAddressHashTable = nullptr;
    delete this->rbTree;
    this->rbTree = nullptr;
    delete this->slList;
    this->slList = nullptr;
}

template <typename DataType>
void Controller<DataType>::resetStructures() {
    this->clearStructures();

    this->bsTree = new BSTree<DataType>();
    this->chainedHashTable = new ChainedHashTable<DataType>(HASH_TABLE_SIZE);
    this->dlList = new DLList<DataType>();
    this->openAddressHashTable = new OpenAddressHashTable<DataType>(HASH_TABLE_SIZE);
    this->rbTree = new RBTree<DataType>();
    this->slList = new SLList<DataType>();
}





// RUN INSERT

template <typename DataType>
inline void Controller<DataType>::runInsert(const int op) {
    std::vector<std::uint64_t> insertionValues = this->values;

    if (op == 3) {
        std::sort(insertionValues.begin(), insertionValues.end());
    }

    this->resetStructures();

    // BSTree
    auto start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < insertionValues.size(); ++i) {
        this->bsTree->insert(insertionValues[i]);
    }

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;

    this->times[0][op] = duration.count();

    std::cout << "Tiempo BSTree inserción: " << duration.count() << " ms" << std::endl;

    // ChainedHashTable
    start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < insertionValues.size(); ++i) {
        this->chainedHashTable->insert(insertionValues[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;

    this->times[1][op] = duration.count();

    std::cout << "Tiempo ChainedHashTable inserción: " << duration.count() << " ms" << std::endl;

    // DLList
    start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < insertionValues.size(); ++i) {
        this->dlList->insert(insertionValues[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;

    this->times[2][op] = duration.count();

    std::cout << "Tiempo DLList inserción: " << duration.count() << " ms" << std::endl;

    // OpenAddressHashTable
    start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < insertionValues.size(); ++i) {
        this->openAddressHashTable->insert(insertionValues[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;

    this->times[3][op] = duration.count();

    std::cout << "Tiempo OpenAddressHashTable inserción: " << duration.count() << " ms" << std::endl;

    // RBTree
    start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < insertionValues.size(); ++i) {
        this->rbTree->insert(insertionValues[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;

    this->times[4][op] = duration.count();

    std::cout << "Tiempo RBTree inserción: " << duration.count() << " ms" << std::endl;

    // SLList
    start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < insertionValues.size(); ++i) {
        this->slList->insert(insertionValues[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;

    this->times[5][op] = duration.count();

    std::cout << "Tiempo SLList inserción: " << duration.count() << " ms" << std::endl;
}





// RUN SEARCH

template <typename DataType>
inline void Controller<DataType>::runSearch(const int op) {
    std::vector<uint64_t> valuesToSearch;
    this->generateValues(&valuesToSearch, M);
    uint64_t valuesFind = 0;
    uint64_t valuesNotFind = 0;
    
    // BSTree
    auto start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        if (this->bsTree->search(this->bsTree->getRoot(), valuesToSearch[i]) == nullptr) {
            ++valuesNotFind;
        } else {
            ++valuesFind;
        }
    }

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    
    this->times[0][op] = duration.count();

    std::cout << "Tiempo BSTree búsqueda: " << duration.count() << " ms" << std::endl;
    std::cout << "Valores encontrados: " << valuesFind << std::endl;
    std::cout << "Valores NO encontrados: " << valuesNotFind << std::endl;

    // ChainedHashTable
    valuesFind = 0;
    valuesNotFind = 0;
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        if (this->chainedHashTable->search(valuesToSearch[i]) == nullptr) {
            ++valuesNotFind;
        } else {
            ++valuesFind;
        }
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[1][op] = duration.count();

    std::cout << "Tiempo ChainedHashTable búsqueda: " << duration.count() << " ms" << std::endl;
    std::cout << "Valores encontrados: " << valuesFind << std::endl;
    std::cout << "Valores NO encontrados: " << valuesNotFind << std::endl;

    // DLList
    valuesFind = 0;
    valuesNotFind = 0;
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        if (this->dlList->search(valuesToSearch[i]) == nullptr) {
            ++valuesNotFind;
        } else {
            ++valuesFind;
        }
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[2][op] = duration.count();

    std::cout << "Tiempo DLList búsqueda: " << duration.count() << " ms" << std::endl;
    std::cout << "Valores encontrados: " << valuesFind << std::endl;
    std::cout << "Valores NO encontrados: " << valuesNotFind << std::endl;

    // OpenAddressHashTable
    valuesFind = 0;
    valuesNotFind = 0;
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        if (this->openAddressHashTable->search(valuesToSearch[i]) == static_cast<std::size_t>(-1)) {
            ++valuesNotFind;
        } else {
            ++valuesFind;
        }
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[3][op] = duration.count();

    std::cout << "Tiempo OpenAddressHashTable búsqueda: " << duration.count() << " ms" << std::endl;
    std::cout << "Valores encontrados: " << valuesFind << std::endl;
    std::cout << "Valores NO encontrados: " << valuesNotFind << std::endl;

    // RBTree
    valuesFind = 0;
    valuesNotFind = 0;
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        if (this->rbTree->search(this->rbTree->getRoot(), valuesToSearch[i]) == nullptr) {
            ++valuesNotFind;
        } else {
            ++valuesFind;
        }
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[4][op] = duration.count();

    std::cout << "Tiempo RBTree búsqueda: " << duration.count() << " ms" << std::endl;
    std::cout << "Valores encontrados: " << valuesFind << std::endl;
    std::cout << "Valores NO encontrados: " << valuesNotFind << std::endl;

    // SLList
    valuesFind = 0;
    valuesNotFind = 0;
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        if (this->slList->search(valuesToSearch[i]) == nullptr) {
            ++valuesNotFind;
        } else {
            ++valuesFind;
        }
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[5][op] = duration.count();

    std::cout << "Tiempo SLList búsqueda: " << duration.count() << " ms" << std::endl;
    std::cout << "Valores encontrados: " << valuesFind << std::endl;
    std::cout << "Valores NO encontrados: " << valuesNotFind << std::endl;
}












// RUN REMOVE

template <typename DataType>
inline void Controller<DataType>::runRemove(const int op) {
    std::vector<uint64_t> valuesToRemove;
    this->generateValues(&valuesToRemove, M);
    
    // BSTree
    auto start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        this->bsTree->remove(valuesToRemove[i]);
    }

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    
    this->times[0][op] = duration.count();

    std::cout << "Tiempo BSTree remover: " << duration.count() << " ms" << std::endl;

    // ChainedHashTable
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        this->chainedHashTable->remove(valuesToRemove[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[1][op] = duration.count();

    std::cout << "Tiempo ChainedHashTable remover: " << duration.count() << " ms" << std::endl;

    // DLList
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        this->dlList->remove(valuesToRemove[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[2][op] = duration.count();

    std::cout << "Tiempo DLList remover: " << duration.count() << " ms" << std::endl;

    // OpenAddressHashTable
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        this->openAddressHashTable->remove(valuesToRemove[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[3][op] = duration.count();

    std::cout << "Tiempo OpenAddressHashTable remover: " << duration.count() << " ms" << std::endl;

    // RBTree
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        this->rbTree->remove(valuesToRemove[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[4][op] = duration.count();

    std::cout << "Tiempo RBTree remover: " << duration.count() << " ms" << std::endl;

    // SLList
    start = std::chrono::steady_clock::now();

    for (uint64_t i = 0; i < M; ++i) {
        this->slList->remove(valuesToRemove[i]);
    }

    end = std::chrono::steady_clock::now();
    duration = end - start;
    
    this->times[5][op] = duration.count();

    std::cout << "Tiempo SLList remover: " << duration.count() << " ms" << std::endl;
}

template <typename DataType>
void Controller<DataType>::printStatistics(const char* metric,
    const Statistics& statistics, bool showTotal) const {
    std::cout << metric
              << "; operaciones=" << statistics.count;
    if (showTotal) {
        std::cout << "; total=" << statistics.total;
    }
    if (statistics.count == 0) {
        std::cout << "; minimo=N/D; maximo=N/D; promedio=N/D; desviacion_muestral=N/D\n";
        return;
    }
    std::cout << "; minimo=" << statistics.minimum
              << "; maximo=" << statistics.maximum
              << "; promedio=" << statistics.average;
    if (statistics.count > 1) {
        std::cout << "; desviacion_muestral=" << statistics.deviation << '\n';
    } else {
        std::cout << "; desviacion_muestral=N/D\n";
    }
}

template <typename DataType>
void Controller<DataType>::printInsertionStatistics(const char* table,
    const char* order, int round,
    const std::vector<std::uint64_t>& collisions, bool chained) const {
    const std::size_t limits[] = {
        HASH_TABLE_SIZE / 4,
        HASH_TABLE_SIZE / 2,
        3 * HASH_TABLE_SIZE / 4,
        collisions.size()
    };
    std::size_t begin = 0;
    for (int i = 0; i < 4; ++i) {
        std::size_t end = limits[i];
        if (end <= begin || end > collisions.size()) {
            continue;
        }
        std::cout << "ESTADISTICAS; ronda=" << round
                  << "; tabla=" << table << "; orden=" << order
                  << "; operacion=insercion; desde=" << begin + 1
                  << "; hasta=" << end
                  << "; alfa=" << static_cast<double>(end) / HASH_TABLE_SIZE
                  << '\n';
        Statistics statistics = calculateStatistics(collisions, begin, end);
        if (chained) {
            // Sección 5.13.1: solo total y promedio por tramo.
            std::cout << "Colisiones del tramo; operaciones=" << statistics.count
                      << "; total=" << statistics.total
                      << "; promedio=" << statistics.average << '\n';
        } else {
            this->printStatistics("Colisiones del tramo", statistics);
        }
        begin = end;
    }
}

template <typename DataType>
void Controller<DataType>::printOperationStatistics(const char* table,
    const char* order, int round, const char* operation,
    const std::vector<std::uint64_t>& collisions,
    const std::vector<std::uint64_t>& examined, bool chained) const {
    std::cout << "ESTADISTICAS; ronda=" << round
              << "; tabla=" << table << "; orden=" << order
              << "; operacion=" << operation
              << "; alfa_inicial="
              << static_cast<double>(this->values.size()) / HASH_TABLE_SIZE
              << '\n';
    Statistics statistics = calculateStatistics(collisions, 0, collisions.size());

    if (chained) {
        // Sección 5.13: total de colisiones y resumen de nodos revisados
        // únicamente en las operaciones donde hubo colisiones.
        std::cout << "Colisiones; operaciones=" << statistics.count
                  << "; total=" << statistics.total << '\n';
        std::vector<std::uint64_t> examinedWithCollisions;
        for (std::size_t i = 0; i < collisions.size(); ++i) {
            if (collisions[i] > 0) {
                examinedWithCollisions.push_back(examined[i]);
            }
        }
        this->printStatistics("Nodos revisados en operaciones con colisiones",
            calculateStatistics(examinedWithCollisions, 0,
                                examinedWithCollisions.size()), false);
    } else {
        this->printStatistics("Colisiones", statistics);
    }
}







template <typename DataType>
int Controller<DataType>::runCollisionStatistics() {
    this->gen.seed(12345);
    std::cout << "ESTADISTICAS DE COLISIONES\n";

    for (int round = 1; round <= ROUNDS; ++round) {
        this->generateValues();
        for (int ordered = 0; ordered < 2; ++ordered) {
            const char* order = ordered == 0 ? "aleatorio" : "ordenado";
            std::vector<std::uint64_t> insertionValues = this->values;
            if (ordered == 1) {
                std::sort(insertionValues.begin(), insertionValues.end());
            }
            std::vector<std::uint64_t> searchValues;
            std::vector<std::uint64_t> removeValues;
            this->generateValues(&searchValues, M);
            this->generateValues(&removeValues, M);

            ChainedHashTable<DataType> chained(HASH_TABLE_SIZE);
            OpenAddressHashTable<DataType> open(HASH_TABLE_SIZE);
            std::vector<std::uint64_t> chainedCollisions(insertionValues.size());
            std::vector<std::uint64_t> openCollisions(insertionValues.size());

            for (std::size_t i = 0; i < insertionValues.size(); ++i) {
                chained.insert(insertionValues[i]);
                chainedCollisions[i] = chained.getLastCollisions();
                open.insert(insertionValues[i]);
                openCollisions[i] = open.getLastCollisions();
            }
            this->printInsertionStatistics("ChainedHashTable", order, round,
                                           chainedCollisions, true);
            this->printInsertionStatistics("OpenAddressHashTable", order, round,
                                           openCollisions, false);

            chainedCollisions.resize(searchValues.size());
            openCollisions.resize(searchValues.size());
            std::vector<std::uint64_t> chainedExamined(searchValues.size());
            std::vector<std::uint64_t> openExamined(searchValues.size());
            for (std::size_t i = 0; i < searchValues.size(); ++i) {
                chained.search(searchValues[i]);
                chainedCollisions[i] = chained.getLastCollisions();
                chainedExamined[i] = chained.getLastExamined();
                open.search(searchValues[i]);
                openCollisions[i] = open.getLastCollisions();
                openExamined[i] = open.getLastExamined();
            }
            this->printOperationStatistics("ChainedHashTable", order, round,
                "busqueda", chainedCollisions, chainedExamined, true);
            this->printOperationStatistics("OpenAddressHashTable", order, round,
                "busqueda", openCollisions, openExamined, false);

            chainedCollisions.resize(removeValues.size());
            openCollisions.resize(removeValues.size());
            chainedExamined.resize(removeValues.size());
            openExamined.resize(removeValues.size());
            for (std::size_t i = 0; i < removeValues.size(); ++i) {
                chained.remove(removeValues[i]);
                chainedCollisions[i] = chained.getLastCollisions();
                chainedExamined[i] = chained.getLastExamined();
                open.remove(removeValues[i]);
                openCollisions[i] = open.getLastCollisions();
                openExamined[i] = open.getLastExamined();
            }
            this->printOperationStatistics("ChainedHashTable", order, round,
                "eliminacion", chainedCollisions, chainedExamined, true);
            this->printOperationStatistics("OpenAddressHashTable", order, round,
                "eliminacion", openCollisions, openExamined, false);
        }
    }
    return 0;
}
