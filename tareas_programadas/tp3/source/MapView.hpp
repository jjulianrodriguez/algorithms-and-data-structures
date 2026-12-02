#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "Algorithm.hpp"
#include "Graph.hpp"
#include "Simulation.hpp"

/**
 * @brief La ventana con SFML que dibuja el mapa, las rutas y el panel con los botones.
 */
class MapView {
 public:
  /**
   * @brief Lo que el usuario pidió con un clic: nada, un nuevo ciclo o salir.
   */
  enum class Action { None, NewCycle, Quit };

 private:
  const Graph& graph;
  std::string city;

  sf::RenderWindow window;
  sf::View mapView;
  float fullSize = 1.0f;
  sf::Font font;

  std::vector<sf::Vector2f> positions;
  sf::VertexArray edges;
  sf::VertexArray coloredEdges;
  std::vector<sf::FloatRect> buttons;

  std::vector<AlgorithmStats> stats;
  size_t cycle = 0;
  int selected = 0;

  bool dragging = false;
  sf::Vector2i lastMouse;

  /**
   * @brief Pasa la latitud y longitud de cada vértice a coordenadas del dibujo y centra la vista.
   */
  void computePositions();
  /**
   * @brief Arma las líneas de todos los tramos: grises las normales y de color las perturbadas.
   */
  void buildEdges();
  /**
   * @brief Devuelve dónde se dibuja la intersección con ese id.
   */
  sf::Vector2f position(int verticeId) const;
  /**
   * @brief Dice cuánto mide un pixel en unidades del mapa con el zoom actual.
   */
  float pixelSize() const;
  /**
   * @brief Hace zoom dejando fijo el punto del mapa que está bajo el mouse, sin pasarse de los límites.
   */
  void zoomAt(int x, int y, float factor);
  /**
   * @brief Revisa qué botón se tocó y cambia de algoritmo o devuelve la acción.
   */
  Action handleClick(int x, int y);

  /**
   * @brief Escribe un texto en la ventana.
   */
  void drawText(const std::string& content, float x, float y, const sf::Color& color);
  /**
   * @brief Dibuja un botón, resaltado si está activo.
   */
  void drawButton(size_t index, const std::string& label, bool active);
  /**
   * @brief Convierte líneas finas en rectángulos con el grosor dado, para que se vean mejor.
   */
  sf::VertexArray thickLines(const sf::VertexArray& lines, float width) const;
  /**
   * @brief Dibuja una ruta encontrada con el color dado.
   */
  void drawRoute(const PathResult& route, const sf::Color& color);
  /**
   * @brief Dibuja un círculo de color sobre una intersección.
   */
  void drawMarker(int verticeId, const sf::Color& color);
  /**
   * @brief Dibuja el mapa con los tramos, las rutas y los marcadores del algoritmo escogido.
   */
  void drawMap();
  /**
   * @brief Dibuja el panel de la derecha y devuelve dónde quedó la última línea.
   */
  float drawPanel();

 public:
  /**
   * @brief Abre la ventana, crea los botones y prepara el dibujo del mapa.
   */
  MapView(const Graph& graph, const std::string& city);

  /**
   * @brief Carga la fuente de los textos; se usa la de assets/ para que se vea igual en cualquier máquina.
   */
  bool loadFont(const std::string& path);
  /**
   * @brief Dice si la ventana sigue abierta.
   */
  bool isOpen() const;
  /**
   * @brief Atiende el mouse (zoom, arrastre y botones) y devuelve si se pidió algo.
   */
  Action processEvents();
  /**
   * @brief Dibuja un cuadro completo de la ventana.
   */
  void render();
  /**
   * @brief Dibuja la ventana con un aviso de que se está calculando.
   */
  void showBusy(const std::string& message);
  /**
   * @brief Bota los eventos que se acumularon mientras se calculaba.
   */
  void discardEvents();
  /**
   * @brief Recibe los resultados del ciclo y vuelve a armar los colores de los tramos.
   */
  void setResults(const std::vector<AlgorithmStats>& stats, size_t cycle);
  /**
   * @brief Cierra la ventana.
   */
  void close();
};
