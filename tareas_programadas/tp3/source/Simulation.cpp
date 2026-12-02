#include "Simulation.hpp"

/**
 * @brief Devuelve cuántos segundos han pasado desde el instante dado.
 */
double secondsSince(const std::chrono::steady_clock::time_point& start) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

Simulation::Simulation(Graph& graph, std::vector<User>& users, const std::vector<Request>& requests)
    : graph(graph), users(users), requests(requests), rng(std::random_device{}()),
      dijkstra(graph), astar(graph), floyd(graph) {
    for (size_t i = 0; i < this->users.size(); ++i) {
        this->userIndex[this->users[i].getId()] = static_cast<int>(i);
    }
}

void Simulation::resetPerturbations() {
    this->graph.resetEdges();
    for (User& user : this->users) {
        user.resetPriority();
    }
}

void Simulation::perturbUsers(double fraction) {
    std::vector<int> positions(this->users.size());
    for (size_t i = 0; i < positions.size(); ++i) {
        positions[i] = static_cast<int>(i);
    }
    std::shuffle(positions.begin(), positions.end(), this->rng);

    const size_t count = static_cast<size_t>(std::round(fraction * positions.size()));
    std::uniform_int_distribution<int> shift(1, 2);
    for (size_t i = 0; i < count; ++i) {
        this->users[positions[i]].perturbPriority(shift(this->rng));
    }
}

int Simulation::currentPriority(const Request& request) const {
    const auto it = this->userIndex.find(request.getUserId());
    if (it == this->userIndex.end()) {
        return LOW_PRIORITY;
    }
    const int priority = this->users[it->second].getPriority();
    return std::max(LOW_PRIORITY, std::min(HIGH_PRIORITY, priority));
}

std::vector<int> Simulation::orderRequests() const {
    std::vector<int> buckets[3];
    for (size_t i = 0; i < this->requests.size(); ++i) {
        buckets[this->currentPriority(this->requests[i])].push_back(static_cast<int>(i));
    }

    std::vector<int> order;
    order.reserve(this->requests.size());
    for (int priority = HIGH_PRIORITY; priority >= LOW_PRIORITY; --priority) {
        std::unordered_map<int, size_t> groupOf;
        std::vector<std::vector<int>> groups;
        for (int position : buckets[priority]) {
            const int source = this->requests[position].getSourceId();
            const auto it = groupOf.find(source);
            if (it == groupOf.end()) {
                groupOf[source] = groups.size();
                groups.push_back({position});
            } else {
                groups[it->second].push_back(position);
            }
        }
        for (const std::vector<int>& group : groups) {
            order.insert(order.end(), group.begin(), group.end());
        }
    }
    return order;
}

AlgorithmStats Simulation::runAlgorithm(Algorithm& algorithm, const std::vector<int>& order) {
    AlgorithmStats st;
    st.name = algorithm.getName();

    const auto prepareStart = std::chrono::steady_clock::now();
    algorithm.prepare();
    st.prepareTime = secondsSince(prepareStart);

    double routeTimeSum = 0.0;
    double tevSum = 0.0;
    double ttvSum = 0.0;
    size_t routesFound = 0;
    st.minRouteTime = INF;

    for (int position : order) {
        const Request& request = this->requests[position];
        const int priority = this->currentPriority(request);

        const auto start = std::chrono::steady_clock::now();
        const PathResult result = algorithm.findRoute(request.getSourceId(), request.getTargetId());
        const double elapsed = secondsSince(start);

        routeTimeSum += elapsed;
        st.timeByPriority[priority] += elapsed;
        st.minRouteTime = std::min(st.minRouteTime, elapsed);
        st.maxRouteTime = std::max(st.maxRouteTime, elapsed);

        if (request.getSourceId() == request.getTargetId() || !result.found) {
            continue;
        }

        const size_t edges = result.path.size() - 1;
        ++routesFound;
        tevSum += result.tev;
        ttvSum += result.ttv;
        st.maxDifference = std::max(st.maxDifference, result.tev - result.ttv);

        if (routesFound == 1) {
            st.minEdges = edges;
            st.maxEdges = edges;
        } else {
            st.minEdges = std::min(st.minEdges, edges);
            st.maxEdges = std::max(st.maxEdges, edges);
        }

        if (!st.minRoute.found || result.tev < st.minRoute.tev) {
            st.minRoute = result;
        }
        if (!st.maxRoute.found || result.tev > st.maxRoute.tev) {
            st.maxRoute = result;
        }
    }

    if (order.empty()) {
        st.minRouteTime = 0.0;
    } else {
        st.avgRouteTime = routeTimeSum / order.size();
    }
    if (routesFound > 0) {
        st.avgTev = tevSum / routesFound;
        st.avgTtv = ttvSum / routesFound;
    }
    st.totalTime = st.prepareTime + routeTimeSum;
    st.reuseCount = algorithm.getReuseCount();
    return st;
}

void Simulation::runCycle() {
    ++this->cycle;

    this->resetPerturbations();

    this->graph.perturbEdges(PERTURB_FRACTION, this->rng);
    this->perturbUsers(PERTURB_FRACTION);

    const std::vector<int> order = this->orderRequests();

    this->stats.clear();
    this->stats.push_back(this->runAlgorithm(this->dijkstra, order));
    this->stats.push_back(this->runAlgorithm(this->astar, order));
    this->stats.push_back(this->runAlgorithm(this->floyd, order));
}
