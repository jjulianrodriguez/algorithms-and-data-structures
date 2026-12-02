#pragma once

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

constexpr int HIGH_PRIORITY = 2;
constexpr int MEDIUM_PRIORITY = 1;
constexpr int LOW_PRIORITY = 0;

const double EARTH_RADIUS = 6371000.0;
const double PI = 3.14159265358979;
const double KMH_PER_MS = 3.6;

/**
 * @brief Los tipos de congestión que puede tener una calle, desde libre hasta cerrada.
 */
enum class Congestion {
    None,
    Light,
    Medium,
    High,
    Closed,
};

/**
 * @brief Pasa un ángulo de grados a radianes.
 */
inline double toRadians(double degrees) {
    return degrees * PI / 180.0;
}

/**
 * @brief Heurística de A*: distancia aproximada en metros entre dos puntos con la fórmula
 * equirectangular optimizada.
 *
 * Calcula x = (diferencia de longitud) * cos(latitud media), y = diferencia de latitud
 * (ambas en radianes) y
 * h = R * sqrt(x² + y²), con R = EARTH_RADIUS.
 */
inline double heuristic(double lat1, double lon1, double lat2, double lon2) {
    const double meanLat = toRadians((lat1 + lat2) / 2.0);
    const double x = toRadians(lon2 - lon1) * std::cos(meanLat);
    const double y = toRadians(lat2 - lat1);
    return EARTH_RADIUS * std::sqrt(x * x + y * y);
}

/**
 * @brief Dice por cuánto se multiplica la velocidad según la congestión (1, 3/4, 1/2, 1/4 o 0).
 */
inline double congestionFactor(Congestion c) {
    switch (c) {
    case Congestion::None:
        return 1.0;
    
    case Congestion::Light:
        return 0.75;

    case Congestion::Medium:
        return 0.5;

    case Congestion::High:
        return 0.25;

    case Congestion::Closed:
        return 0.0;
    }
    return 0.0;
}

/**
 * @brief Convierte un número a texto con la cantidad de decimales indicada.
 */
inline std::string formatNumber(double value, int decimals) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(decimals) << value;
    return stream.str();
}
