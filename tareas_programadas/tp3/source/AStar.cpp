#include "AStar.hpp"

void AStar::prepare() {
    this->cache.clear();
    this->reuseCount = 0;
    this->lastSource = -1;
    this->lastExhausted = false;
}

void AStar::initializeSingleSource(int source) {
    for (NodeInfo& node : this->info) {
        node.d = INF;
        node.predecessor = -1;
    }
    this->info[source].d = 0.0;

    while (!this->heap.isEmpty()) {
        this->heap.extractMin();
    }
    this->heap.insert(source, 0.0);
}

double AStar::heuristic(int u, int target) const {
    if (this->maxSpeedMs <= 0.0) {
        return 0.0;
    }

    const Vertice& a = this->graph.getVertice(u);
    const Vertice& b = this->graph.getVertice(target);
    return ::heuristic(a.getX(), a.getY(), b.getX(), b.getY()) / this->maxSpeedMs;
}

bool AStar::relax(int u, const Edge& edge, int target) {
    const double tet = edge.getTET();
    if (tet >= INF) {
        return false;
    }

    const int v = this->graph.getIndex(edge.getTarget());
    if (v < 0) {
        return false;
    }

    const double tentative = this->info[u].d + tet;
    if (tentative < this->info[v].d) {
        this->info[v].d = tentative;
        this->info[v].predecessor = u;
        const double f = tentative + this->heuristic(v, target);
        if (this->heap.contains(v)) {
            this->heap.decreaseKey(v, f);
        } else {
            this->heap.insert(v, f);
        }
        return true;
    }
    return false;
}

std::vector<int> AStar::buildPath(int source, int target) const {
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

PathResult AStar::findRoute(int source, int target) {
    const int s = this->graph.getIndex(source);
    const int t = this->graph.getIndex(target);
    if (s < 0 || t < 0) {
        return PathResult{};
    }

    const long long key = cacheKey(source, target);
    const auto hit = this->cache.find(key);
    if (hit != this->cache.end()) {
        ++this->reuseCount;
        return hit->second;
    }

    if (s == this->lastSource && this->lastExhausted) {
        ++this->reuseCount;
        const PathResult result = this->info[t].d >= INF
            ? PathResult{} : this->makeResult(this->buildPath(s, t));
        this->cache.emplace(key, result);
        return result;
    }

    this->initializeSingleSource(s);
    this->lastSource = s;

    bool reached = false;
    while (!this->heap.isEmpty()) {
        const int u = this->heap.extractMin();
        if (u == t) {
            reached = true;
            break;
        }
        for (const Edge& edge : this->graph.getVertice(u).getEdges()) {
            this->relax(u, edge, t);
        }
    }
    this->lastExhausted = !reached;

    const PathResult result = reached ? this->makeResult(this->buildPath(s, t)) : PathResult{};
    this->cache.emplace(key, result);
    return result;
}
