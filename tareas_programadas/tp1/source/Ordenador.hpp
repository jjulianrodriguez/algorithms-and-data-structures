#include <cstdint>
#include <random>
#include <limits>
#pragma once

/*
Credits
Author: Prof. Arturo Camacho, ECCI-Universidad de Costa Rica
 
Modified by: Prof. Allan Berrocal, ECCI-Universidad de Costa Rica
*/

class Ordenador {
   private:
    // Defina aquí los métodos auxiliares de los algoritmos de ordenamiento solamente.
    // Puede definir cuantos métodos quiera.

    // Hace un swap entre el elemento i con el elemento j
    void swap(std::uint64_t i, std::uint64_t j, std::uint64_t* A) const;

    // Verifica los datos
    bool verifyInput(const std::uint64_t* A, const std::uint64_t n) const;

    // Funciones auxiliares para el ordenamiento por mezcla
    void merge(std::uint64_t* A, std::uint64_t p, std::uint64_t q, std::uint64_t r) const;
    void mergeSort(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const;

    // Funciones auxiliares para el ordenamiento por montículos
    void buildMaxHeapify(std::uint64_t* A, std::uint64_t n) const;
    void maxHeapify(std::uint64_t* A, std::uint64_t i, std::uint64_t heapSize) const;
    // Funciones inline
    inline std::uint64_t left(std::uint64_t i) const {
      return 2 * i + 1;
    }
    inline std::uint64_t right(std::uint64_t i) const {
      return 2 * i + 2;
    }

    // Funciones auxiliares para el ordenamiento rápido
    std::uint64_t selectRandomPivot(std::uint64_t n) const;
    std::uint64_t partition(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const;
    void quickSort(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const;
    // Funciones para la version de pivote aleatorio
    std::uint64_t partitionRandomPivot(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const;
    void quickSortRandomPivot(std::uint64_t* A, std::uint64_t p, std::uint64_t r) const;


    // Función auxiliar para el ordenamiento por residuos
    std::uint64_t getD(std::uint64_t* A, std::uint64_t n, std::uint64_t base = 10) const;
    void radixSort(std::uint64_t* A, std::uint64_t n, std::uint64_t d, std::uint64_t base = 10) const;
    void countingSort(std::uint64_t* A, std::uint64_t n, std::uint64_t k,
                      std::uint64_t base, std::uint64_t* B, std::uint64_t* C) const;
    public:
    Ordenador() = default;
    ~Ordenador() = default;
    /* Nota:
     - Si no planea implementar algunos de los métodos de ordenamiento, no los borre.
     - Simplemente déjelos con el cuerpo vacío para evitar errores de compilación, ya
       que se ejecutará el mismo main para todas las tareas.
     - Recuerde hacer uso de programación defensiva y documentar los métodos con formato Doxygen, por ejemplo.
     - No cambié la firma de los métodos de la clase Ordenador.
     - No lance excepciones para el manejo de errores.
       Ante un error, basta con que el método no modifique el arreglo original y que no cause la caída del programa.
    */ 
  
    void ordenamientoPorSeleccion(std::uint64_t *A, std::uint64_t n) const;
    void ordenamientoPorInserccion(std::uint64_t *A, std::uint64_t n) const;
    void ordenamientoPorMezcla(std::uint64_t *A, std::uint64_t n) const;
    void ordenamientoPorMonticulos(std::uint64_t *A, std::uint64_t n) const;
    void ordenamientoRapido(std::uint64_t *A, std::uint64_t n, std::uint64_t flag = 0) const;
    void ordenamientoPorResiduos(std::uint64_t *A, std::uint64_t n, std::uint64_t r = 13) const;

};