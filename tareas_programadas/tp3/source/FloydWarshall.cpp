#include "FloydWarshall.hpp"


std::vector<int> FloydWarshall::buildPath(int source, int target) const {
    std::vector<int> path;
    if (this->cell(source, target).next < 0) {
        return path;
    }

    int current = source;
    path.push_back(this->graph.getVertice(current).getId());
    while (current != target) {
        current = this->cell(current, target).next;
        if (current < 0 || path.size() > this->n) {
            return {};
        }
        path.push_back(this->graph.getVertice(current).getId());
    }
    return path;
}

void FloydWarshall::prepare() {
    this->reuseCount = 0;
    this->ready = false;
    const int size = static_cast<int>(this->n);

    for (Cell& c : this->cells) {
        c.dist = FLOAT_INF;
        c.next = -1;
    }
    for (int i = 0; i < size; ++i) {
        this->cell(i, i).dist = 0.0;
        this->cell(i, i).next = i;
        for (const Edge& edge : this->graph.getVertice(i).getEdges()) {
            const int j = this->graph.getIndex(edge.getTarget());
            const double tet = edge.getTET();
            if (j < 0 || tet >= INF) {
                continue;
            }
            if (tet < this->cell(i, j).dist) {
                this->cell(i, j).dist = static_cast<float>(tet);
                this->cell(i, j).next = j;
            }
        }
    }
    for (int k = 0; k < size; ++k) {
        for (int i = 0; i < size; ++i) {
            const float dik = this->cell(i, k).dist;
            if (dik >= FLOAT_INF) {
                continue;
            }
            const int nextIK = this->cell(i, k).next;
            for (int j = 0; j < size; ++j) {
                const float dkj = this->cell(k, j).dist;
                if (dkj >= FLOAT_INF) {
                    continue;
                }
                if (this->cell(i, j).dist > dik + dkj) {
                    this->cell(i, j).dist = dik + dkj;
                    this->cell(i, j).next = nextIK;
                }
            }
        }
    }
    this->ready = true;
}

PathResult FloydWarshall::findRoute(int source, int target) {
    const int s = this->graph.getIndex(source);
    const int t = this->graph.getIndex(target);
    if (s < 0 || t < 0) {
        return PathResult();
    }
    if (!this->ready) {
        this->prepare();
    }
    ++reuseCount;
    
    if (this->cell(s, t).dist >= FLOAT_INF) {
        return PathResult{};
    }
    return this->makeResult(this->buildPath(s, t));
}
