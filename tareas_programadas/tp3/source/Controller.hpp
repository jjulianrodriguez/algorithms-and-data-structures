#pragma once

#include <string>
#include <utility>
#include <vector>

#include "Graph.hpp"
#include "Request.hpp"
#include "Simulation.hpp"
#include "User.hpp"

/**
 * @brief Une todo: carga los datos, crea la simulación y maneja la consola o la ventana.
 */
class Controller {
 private:
  using Row = std::pair<std::string, std::vector<std::string>>;

  std::string city;
  bool consoleMode;

  Graph graph;
  std::vector<User> users;
  std::vector<Request> requests;

  /**
   * @brief Carga los cuatro CSV de la ciudad e imprime cuánto se leyó.
   */
  bool loadData();
  /**
   * @brief Arma las filas de la tabla de estadísticas, una columna por algoritmo.
   */
  std::vector<Row> buildRows(const std::vector<const AlgorithmStats*>& stats) const;
  /**
   * @brief Imprime la tabla de estadísticas bien alineada.
   */
  void printTable(const std::vector<const AlgorithmStats*>& stats) const;
  /**
   * @brief Guarda los resultados del ciclo en un CSV dentro de resultados/.
   */
  bool exportCycle(const Simulation& simulation, std::string& fileName) const;
  /**
   * @brief Lee una opción del teclado hasta que sea válida.
   */
  int readOption(int min, int max) const;
  /**
   * @brief Imprime el menú principal de la consola.
   */
  void showMainMenu() const;
  /**
   * @brief Muestra el submenú para ver los resultados de cada algoritmo o de los tres.
   */
  void showResults(const Simulation& simulation) const;
  /**
   * @brief Corre un ciclo, avisa cuando termina y exporta los resultados.
   */
  void runCycle(Simulation& simulation) const;
  /**
   * @brief Maneja el programa con el menú de texto hasta que el usuario salga.
   */
  void runConsole(Simulation& simulation) const;
  /**
   * @brief Abre la ventana del mapa y atiende los botones hasta que se cierre.
   */
  int runGui(Simulation& simulation) const;

 public:
  /**
   * @brief Guarda la ciudad y si se usa la consola o la ventana.
   */
  Controller(const std::string& city, bool consoleMode);

  /**
   * @brief Arranca el programa principal.
   */
  int run();
};
