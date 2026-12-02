#include "Dijkstra.hpp"

void Dijkstra::prepare() {
    this->reuseCount = 0;
    this->currentSource = -1;
    this->exhausted = false;
}

void Dijkstra::initializeSingleSource(int source) {
    for (NodeInfo& node : this->info) {
        node.d = INF;
        node.predecessor = -1;
    }
    std::fill(this->settled.begin(), this->settled.end(), 0);
    this->info[source].d = 0.0;

    while (!this->heap.isEmpty()) {
        this->heap.extractMin();
    }
    this->heap.insert(source, 0.0);
}

bool Dijkstra::relax(int u, const Edge& edge) {
    const double tet = edge.getTET();
    if (tet >= INF) {
        return false;
    }

    const int v = this->graph.getIndex(edge.getTarget());
    if (v < 0) {
        return false;
    }

    if (this->info[v].d > this->info[u].d + tet) {
        this->info[v].d = this->info[u].d + tet;
        this->info[v].predecessor = u;

        if (this->heap.contains(v)) {
            this->heap.decreaseKey(v, this->info[v].d);
        } else {
            this->heap.insert(v, this->info[v].d);
        }
        return true;
    }
    return false;
}

std::vector<int> Dijkstra::buildPath(int source, int target) const {
    std::vector<int> path;
    if (this->info[target].d >= INF) {
        return path;
    }

    int current = target;
    while (current != -1) {
        path.push_back(this->graph.getVertice(current).getId());
        if (current == source) {
            break;
        }
        current = this->info[current].predecessor;
    }

    if (current != source) {
        return {};
    }
    std::reverse(path.begin(), path.end());
    return path;
}

PathResult Dijkstra::findRoute(int source, int target) {
    const int s = this->graph.getIndex(source);
    const int t = this->graph.getIndex(target);
    if (s < 0 || t < 0) {
        return PathResult{};
    }

    if (s == this->currentSource) {
        ++this->reuseCount;
        if (this->settled[t] || this->exhausted) {
            return this->settled[t] ? this->makeResult(this->buildPath(s, t)) : PathResult{};
        }
    } else {
        this->initializeSingleSource(s);
        this->currentSource = s;
        this->exhausted = false;
    }

    while (!this->heap.isEmpty()) {
        const int u = this->heap.extractMin();
        this->settled[u] = 1;
        for (const Edge& edge : this->graph.getVertice(u).getEdges()) {
            this->relax(u, edge);
        }
        if (u == t) {
            break;
        }
    }
    if (this->heap.isEmpty()) {
        this->exhausted = true;
    }

    if (!this->settled[t]) {
        return PathResult{};
    }
    return this->makeResult(this->buildPath(s, t));
}
