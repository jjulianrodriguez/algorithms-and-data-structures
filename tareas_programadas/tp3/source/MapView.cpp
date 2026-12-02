#include "MapView.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Utils.hpp"


const float MAP_SIZE = 800.0f;
const float PANEL_WIDTH = 400.0f;
const float PANEL_LEFT = MAP_SIZE + 20.0f;
const float BUTTON_WIDTH = 360.0f;
const float BUTTON_HEIGHT = 34.0f;
const float BUTTON_GAP = 10.0f;
const float LINE_HEIGHT = 20.0f;
const unsigned int TEXT_SIZE = 15;
const float MARKER_RADIUS = 7.0f;
const float COLORED_EDGE_WIDTH = 3.0f;
const float ROUTE_WIDTH = 4.0f;
const double METERS_PER_DEGREE = 111320.0;
const float ZOOM_IN = 0.8f;
const float ZOOM_OUT = 1.25f;
const float MIN_VIEW_SIZE = 100.0f;
const float MAX_ZOOM_OUT = 2.0f;

enum ButtonId { NEW_CYCLE = 0, FIRST_ALGORITHM = 1, QUIT = 4, BUTTON_COUNT = 5 };

const sf::Color BACKGROUND(245, 245, 240);
const sf::Color GRAY(170, 170, 170);
const sf::Color PURPLE(140, 60, 190);
const sf::Color YELLOW(220, 180, 0);
const sf::Color ORANGE(245, 130, 20);
const sf::Color SKY_BLUE(100, 200, 240);
const sf::Color LIGHT_BLUE(70, 150, 255);
const sf::Color DARK_BLUE(10, 30, 140);
const sf::Color LIGHT_RED(255, 140, 140);
const sf::Color LIGHT_GREEN(140, 230, 140);
const sf::Color DARK_RED(150, 0, 0);
const sf::Color DARK_GREEN(0, 105, 0);

/**
 * @brief Devuelve el color con que se pinta un tramo según su tipo de congestión.
 */
sf::Color congestionColor(Congestion congestion) {
    switch (congestion) {
    case Congestion::Light:
        return PURPLE;
    case Congestion::Medium:
        return YELLOW;
    case Congestion::High:
        return ORANGE;
    case Congestion::Closed:
        return SKY_BLUE;
    case Congestion::None:
        break;
    }
    return GRAY;
}

MapView::MapView(const Graph& graph, const std::string& city)
    : graph(graph), city(city), edges(sf::Lines), coloredEdges(sf::Lines) {
    this->window.create(sf::VideoMode(static_cast<unsigned int>(MAP_SIZE + PANEL_WIDTH),
    static_cast<unsigned int>(MAP_SIZE)), "Simulador de rutas", sf::Style::Titlebar | sf::Style::Close);
    this->window.setFramerateLimit(60);

    for (int i = 0; i < BUTTON_COUNT; ++i) {
        this->buttons.emplace_back(PANEL_LEFT, 20.0f + i * (BUTTON_HEIGHT + BUTTON_GAP), BUTTON_WIDTH, BUTTON_HEIGHT);
    }

    this->computePositions();
    this->buildEdges();
}

bool MapView::loadFont(const std::string& path) {
    return this->font.loadFromFile(path);
}

bool MapView::isOpen() const {
    return this->window.isOpen();
}

void MapView::close() {
    this->window.close();
}

void MapView::computePositions() {
    const std::vector<Vertice>& vertices = this->graph.getVertices();
    if (vertices.empty()) {
        return;
    }

    double minLat = vertices[0].getX();
    double maxLat = minLat;
    double minLon = vertices[0].getY();
    double maxLon = minLon;
    for (const Vertice& vertice : vertices) {
        minLat = std::min(minLat, vertice.getX());
        maxLat = std::max(maxLat, vertice.getX());
        minLon = std::min(minLon, vertice.getY());
        maxLon = std::max(maxLon, vertice.getY());
    }

    const double lonScale = METERS_PER_DEGREE * std::cos(toRadians((minLat + maxLat) / 2.0));
    for (const Vertice& vertice : vertices) {
        this->positions.emplace_back(static_cast<float>((vertice.getY() - minLon) * lonScale),
            static_cast<float>((maxLat - vertice.getX()) * METERS_PER_DEGREE));
    }

    const float width = static_cast<float>((maxLon - minLon) * lonScale);
    const float height = static_cast<float>((maxLat - minLat) * METERS_PER_DEGREE);
    const float size = 1.05f * std::max({width, height, 1.0f});
    this->mapView.setCenter(width / 2.0f, height / 2.0f);
    this->mapView.setSize(size, size);
    this->fullSize = size;
    this->mapView.setViewport(sf::FloatRect(0.0f, 0.0f, MAP_SIZE / (MAP_SIZE + PANEL_WIDTH), 1.0f));
}

void MapView::buildEdges() {
    this->edges.clear();
    this->coloredEdges.clear();
    const std::vector<Vertice>& vertices = this->graph.getVertices();
    for (size_t i = 0; i < vertices.size(); ++i) {
        for (const Edge& edge : vertices[i].getEdges()) {
            const int target = this->graph.getIndex(edge.getTarget());
            if (target < 0) {
                continue;
            }
            this->edges.append(sf::Vertex(this->positions[i], GRAY));
            this->edges.append(sf::Vertex(this->positions[target], GRAY));
            if (edge.getCongestion() != Congestion::None) {
                const sf::Color color = congestionColor(edge.getCongestion());
                this->coloredEdges.append(sf::Vertex(this->positions[i], color));
                this->coloredEdges.append(sf::Vertex(this->positions[target], color));
            }
        }
    }
}

sf::Vector2f MapView::position(int verticeId) const {
    const int index = this->graph.getIndex(verticeId);
    if (index < 0) {
        return sf::Vector2f(0.0f, 0.0f);
    }
    return this->positions[index];
}

float MapView::pixelSize() const {
    return this->mapView.getSize().x / MAP_SIZE;
}

void MapView::zoomAt(int x, int y, float factor) {
    const float newSize = this->mapView.getSize().x * factor;
    if (newSize < MIN_VIEW_SIZE || newSize > MAX_ZOOM_OUT * this->fullSize) {
        return;
    }
    const sf::Vector2i pixel(x, y);
    const sf::Vector2f before = this->window.mapPixelToCoords(pixel, this->mapView);
    this->mapView.zoom(factor);
    const sf::Vector2f after = this->window.mapPixelToCoords(pixel, this->mapView);
    this->mapView.move(before - after);
}

MapView::Action MapView::handleClick(int x, int y) {
    for (size_t i = 0; i < this->buttons.size(); ++i) {
        if (!this->buttons[i].contains(static_cast<float>(x), static_cast<float>(y))) {
            continue;
        }
        if (i == NEW_CYCLE) {
            return Action::NewCycle;
        }
        if (i == QUIT) {
            return Action::Quit;
        }
        const int algorithm = static_cast<int>(i) - FIRST_ALGORITHM;
        if (algorithm < static_cast<int>(this->stats.size())) {
            this->selected = algorithm;
        }
    }
    return Action::None;
}

MapView::Action MapView::processEvents() {
    sf::Event event;
    while (this->window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            return Action::Quit;
        }
        if (event.type == sf::Event::MouseWheelScrolled && event.mouseWheelScroll.x < MAP_SIZE) {
            this->zoomAt(event.mouseWheelScroll.x, event.mouseWheelScroll.y,
                    event.mouseWheelScroll.delta > 0 ? ZOOM_IN : ZOOM_OUT);
        } else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            if (event.mouseButton.x < MAP_SIZE) {
                this->dragging = true;
                this->lastMouse = sf::Vector2i(event.mouseButton.x, event.mouseButton.y);
            } else {
                const Action action = this->handleClick(event.mouseButton.x, event.mouseButton.y);
                if (action != Action::None) {
                    return action;
                }
            }
        } else if (event.type == sf::Event::MouseButtonReleased) {
            this->dragging = false;
        } else if (event.type == sf::Event::MouseMoved && this->dragging) {
            const sf::Vector2i mouse(event.mouseMove.x, event.mouseMove.y);
            const sf::Vector2i delta = this->lastMouse - mouse;
            this->mapView.move(delta.x * this->pixelSize(), delta.y * this->pixelSize());
            this->lastMouse = mouse;
        }
    }
    return Action::None;
}

void MapView::discardEvents() {
    sf::Event event;
    while (this->window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            this->window.close();
        }
    }
    this->dragging = false;
}

void MapView::setResults(const std::vector<AlgorithmStats>& stats, size_t cycle) {
    this->stats = stats;
    this->cycle = cycle;
    this->buildEdges();
}

void MapView::drawText(const std::string& content, float x, float y, const sf::Color& color) {
    sf::Text text(content, this->font, TEXT_SIZE);
    text.setFillColor(color);
    text.setPosition(x, y);
    this->window.draw(text);
}

void MapView::drawButton(size_t index, const std::string& label, bool active) {
    const sf::FloatRect& bounds = this->buttons[index];
    sf::RectangleShape shape(sf::Vector2f(bounds.width, bounds.height));
    shape.setPosition(bounds.left, bounds.top);
    shape.setFillColor(active ? DARK_BLUE : sf::Color(225, 225, 225));
    shape.setOutlineColor(GRAY);
    shape.setOutlineThickness(1.0f);
    this->window.draw(shape);
    this->drawText(label, bounds.left + 12.0f, bounds.top + 7.0f, active ? sf::Color::White : sf::Color::Black);
}

void MapView::drawRoute(const PathResult& route, const sf::Color& color) {
    if (!route.found) {
        return;
    }
    sf::VertexArray lines(sf::Lines);
    for (size_t i = 0; i + 1 < route.path.size(); ++i) {
        lines.append(sf::Vertex(this->position(route.path[i]), color));
        lines.append(sf::Vertex(this->position(route.path[i + 1]), color));
    }
    this->window.draw(this->thickLines(lines, ROUTE_WIDTH));
}

sf::VertexArray MapView::thickLines(const sf::VertexArray& lines, float width) const {
    sf::VertexArray quads(sf::Quads);
    const float half = width * this->pixelSize() / 2.0f;
    for (size_t i = 0; i + 1 < lines.getVertexCount(); i += 2) {
        const sf::Vector2f from = lines[i].position;
        const sf::Vector2f to = lines[i + 1].position;
        const sf::Vector2f direction = to - from;
        const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (length <= 0.0f) {
            continue;
        }
        const sf::Vector2f normal(-direction.y / length * half, direction.x / length * half);
        const sf::Color color = lines[i].color;
        quads.append(sf::Vertex(from + normal, color));
        quads.append(sf::Vertex(to + normal, color));
        quads.append(sf::Vertex(to - normal, color));
        quads.append(sf::Vertex(from - normal, color));
    }
    return quads;
}

void MapView::drawMarker(int verticeId, const sf::Color& color) {
    const float radius = MARKER_RADIUS * this->pixelSize();
    sf::CircleShape marker(radius);
    marker.setOrigin(radius, radius);
    marker.setPosition(this->position(verticeId));
    marker.setFillColor(color);
    marker.setOutlineColor(sf::Color::Black);
    marker.setOutlineThickness(this->pixelSize());
    this->window.draw(marker);
}

void MapView::drawMap() {
    this->window.setView(this->mapView);
    this->window.draw(this->edges);
    this->window.draw(this->thickLines(this->coloredEdges, COLORED_EDGE_WIDTH));
    if (this->stats.empty()) {
        return;
    }

    const AlgorithmStats& current = this->stats[this->selected];
    this->drawRoute(current.maxRoute, DARK_BLUE);
    this->drawRoute(current.minRoute, LIGHT_BLUE);
    if (current.maxRoute.found) {
        this->drawMarker(current.maxRoute.path.front(), DARK_RED);
        this->drawMarker(current.maxRoute.path.back(), DARK_GREEN);
    }
    if (current.minRoute.found) {
        this->drawMarker(current.minRoute.path.front(), LIGHT_RED);
        this->drawMarker(current.minRoute.path.back(), LIGHT_GREEN);
    }
}

float MapView::drawPanel() {
    this->window.setView(this->window.getDefaultView());

    sf::RectangleShape panel(sf::Vector2f(PANEL_WIDTH, MAP_SIZE));
    panel.setPosition(MAP_SIZE, 0.0f);
    panel.setFillColor(sf::Color::White);
    this->window.draw(panel);

    const char* names[] = {"Dijkstra", "A*", "Floyd-Warshall"};
    this->drawButton(NEW_CYCLE, "Nuevo ciclo", false);
    for (int i = 0; i < 3; ++i) {
        const bool active = !this->stats.empty() && i == this->selected;
        this->drawButton(FIRST_ALGORITHM + i, names[i], active);
    }
    this->drawButton(QUIT, "Salir", false);

    float y = this->buttons[QUIT].top + BUTTON_HEIGHT + 20.0f;
    const auto line = [this, &y](const std::string& content, const sf::Color& color) {
        this->drawText(content, PANEL_LEFT, y, color);
        y += LINE_HEIGHT;
    };

    line("Ciudad: " + this->city + "   Ciclo: " + std::to_string(this->cycle), sf::Color::Black);
    if (!this->stats.empty()) {
        const AlgorithmStats& current = this->stats[this->selected];
        line("Algoritmo: " + current.name, sf::Color::Black);
        if (!current.minRoute.found) {
            line("Sin rutas encontradas.", sf::Color::Black);
        } else {
            line("Ruta de menor TEV: " + formatNumber(current.minRoute.tev, 4) + " s", LIGHT_BLUE);
            line("   DT(umin, vmin) = " + formatNumber(current.minRoute.distance, 2) + " m", sf::Color::Black);
            line("Ruta de mayor TEV: " + formatNumber(current.maxRoute.tev, 4) + " s", DARK_BLUE);
            line("   DT(umax, vmax) = " + formatNumber(current.maxRoute.distance, 2) + " m", sf::Color::Black);
        }
        line("Tiempo total: " + formatNumber(current.totalTime, 4) + " s", sf::Color::Black);
    }

    y += LINE_HEIGHT;
    line("Colores:", sf::Color::Black);
    line("Azul claro: ruta de menor TEV", LIGHT_BLUE);
    line("Azul oscuro: ruta de mayor TEV", DARK_BLUE);
    line("Morado: VRT = 3/4 VTT", PURPLE);
    line("Amarillo: VRT = 1/2 VTT", YELLOW);
    line("Naranja: VRT = 1/4 VTT", ORANGE);
    line("Celeste: VRT = 0", SKY_BLUE);
    line("Rojo claro / verde claro: umin / vmin", sf::Color::Black);
    line("Rojo oscuro / verde oscuro: umax / vmax", sf::Color::Black);
    return y;
}

void MapView::render() {
    this->window.clear(BACKGROUND);
    this->drawMap();
    this->drawPanel();
    this->window.display();
}

void MapView::showBusy(const std::string& message) {
    this->window.clear(BACKGROUND);
    this->drawMap();
    const float y = this->drawPanel();
    this->drawText(message, PANEL_LEFT, y + LINE_HEIGHT, sf::Color::Black);
    this->window.display();
}
