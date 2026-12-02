#include "Algorithm.hpp"

PathResult Algorithm::makeResult(const std::vector<int>& path) const {
    PathResult result;
    if (path.empty()) {
        return result;
    }
    result.found = true;
    result.path = path;

    for (size_t i = 0; i + 1 < path.size(); ++i) {
        const int u = this->graph.getIndex(path[i]);
        const int targetId = path[i + 1];

        const Edge* best = nullptr;
        for (const Edge& edge : this->graph.getVertice(u).getEdges()) {
            if (edge.getTarget() == targetId &&
                (best == nullptr || edge.getTET() < best->getTET())) {
                best = &edge;
            }
        }
        if (best == nullptr) {
            return PathResult{};
        }

        result.tev += best->getTET();
        result.ttv += best->getTTV();
        result.distance += best->getDistance();
    }
    return result;
}
