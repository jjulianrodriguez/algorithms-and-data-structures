#pragma once

#include <string>
#include <vector>

#include "Graph.hpp"
#include "Request.hpp"
#include "User.hpp"

/**
 * @brief Lee los archivos CSV y arma con ellos el grafo, los usuarios y las solicitudes.
 */
class Parser {
 public:
  /**
   * @brief Crea el parser.
   */
  Parser() = default;
  /**
   * @brief Destruye el parser.
   */
  ~Parser() = default;

  /**
   * @brief Lee los vértices y las aristas y llena el grafo, devuelve false si algún archivo no se pudo abrir.
   */
  bool initGraph(const std::string& verticesPath, const std::string& edgesPath, Graph& graph);
  /**
   * @brief Lee los usuarios con su prioridad, las filas malas se saltan con un aviso.
   */
  bool initUsers(const std::string& path, std::vector<User>& users);
  /**
   * @brief Lee las solicitudes y solo guarda las que tienen usuario, origen y destino válidos.
   */
  bool initRequests(const std::string& path, const Graph& graph, const std::vector<User>& users,
                    std::vector<Request>& requests);

 private:
  /**
   * @brief Abre un CSV, se brinca el encabezado y devuelve las filas ya separadas.
   */
  bool readCsv(const std::string& path, std::vector<std::vector<std::string>>& rows);
  /**
   * @brief Parte una línea por comas.
   */
  std::vector<std::string> split(const std::string& line);
  /**
   * @brief Imprime en cerr por qué se descartó una fila.
   */
  void warn(const std::string& path, const std::vector<std::string>& row, const std::string& reason);

  /**
   * @brief Lee el archivo de vértices y los agrega al grafo.
   */
  bool loadVertices(const std::string& path, Graph& graph);
  /**
   * @brief Lee el archivo de aristas y las agrega al grafo, en uno o dos sentidos.
   */
  bool loadEdges(const std::string& path, Graph& graph);
};
