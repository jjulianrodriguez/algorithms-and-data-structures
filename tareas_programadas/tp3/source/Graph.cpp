#include "Graph.hpp"

#include <algorithm>
#include <cmath>

bool Graph::hasVertice(int id) const {
    return this->ids.find(id) != this->ids.end();
}

int Graph::getIndex(int id) const {
    const auto it = this->ids.find(id);
    if (it == this->ids.end()) {
        return -1;
    }
    return it->second;
}

bool Graph::addVertice(int id, const std::string &name, double x, double y) {
    if (this->ids.find(id) != this->ids.end()) {
        return false;
    }
    this->ids.emplace(id, this->vertices.size());
    this->vertices.emplace_back(id, name, x, y);
    return true;
}

bool Graph::addEdge(int sourceId, int targetId, double distance, double speed, bool bidirectional) {
    if (sourceId == targetId || distance <= 0.0 || speed <= 0.0) {
        return false;
    }

    const auto source = this->ids.find(sourceId);
    const auto target = this->ids.find(targetId);

    if (source == this->ids.end() || target  == this->ids.end()) {
        return false;
    }

    this->vertices[source->second].addEdge(
        Edge(sourceId, targetId, distance, speed, speed, Congestion::None)
    );
    ++this->edgeCount;

    if (bidirectional) {
        this->vertices[target->second].addEdge(
            Edge(targetId, sourceId, distance, speed, speed, Congestion::None)
        );
        ++this->edgeCount;
    }

    this->maxSpeed = std::max(this->maxSpeed, speed);
    return true;
}

void Graph::perturbEdges(double fraction, std::mt19937 &rng) {
    std::vector<Edge*> perturbedEdges;
    for (Vertice& v : this->vertices) {
        for (Edge& e : v.getEdges()) {
            perturbedEdges.push_back(&e);
        }
    }

    std::shuffle(perturbedEdges.begin(), perturbedEdges.end(), rng);

    const size_t count = static_cast<size_t>(std::round(fraction * perturbedEdges.size()));
    std::uniform_int_distribution<int> type(static_cast<int>(Congestion::Light), static_cast<int>(Congestion::Closed));
    for (size_t i = 0; i < count; ++i) {
        perturbedEdges[i]->applyCongestion(static_cast<Congestion>(type(rng)));
    }
}

void Graph::resetEdges() {
    for (Vertice& v : this->vertices) {
        v.resetEdges();
    }
}
