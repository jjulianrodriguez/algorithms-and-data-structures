#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

/** @brief Resumen de un conjunto de mediciones por operación. */
struct Statistics {
    std::size_t count = 0;
    std::uint64_t total = 0;
    std::uint64_t minimum = 0;
    std::uint64_t maximum = 0;
    double average = 0.0;
    double deviation = 0.0;
};

/** @brief Resume el intervalo [begin, end); incluye las muestras iguales a cero.
 * Calcula la desviación estándar muestral, dividiendo entre count - 1.
 * Un intervalo vacío deja todos los campos en cero; con una sola muestra
 * la desviación no está definida y se conserva en cero para evitar dividir.
 */
Statistics calculateStatistics(const std::vector<std::uint64_t>& values,
                               std::size_t begin, std::size_t end);
