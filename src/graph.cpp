#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>
#include <functional>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.emplace(vertex, std::unordered_map<Vertex, int>{}).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);

    return adjacency_[from].emplace(to, weight).second;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.erase(vertex) == 0) {
        return false;
    }

    for (auto& [from, neighbors] : adjacency_) {
        neighbors.erase(vertex);
    }

    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    auto it = adjacency_.find(from);
    if (it == adjacency_.end()) {
        return false;
    }

    return it->second.erase(to) == 1;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    auto it = adjacency_.find(from);
    return it != adjacency_.end() && it->second.find(to) != it->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end()) {
        return result;
    }

    for (const auto& [neighbor, _] : it->second) {
        result.push_back(neighbor);
    }

    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    auto it = adjacency_.find(from);
    if (it == adjacency_.end()) {
        return 0; // or throw an exception
    }

    auto edge = it->second.find(to);
    return edge == it->second.end() ? 0 : edge->second; 
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    std::size_t count = 0;
    for (const auto& [from, neighbors] : adjacency_) {
        count += neighbors.count(vertex);
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    auto it = adjacency_.find(vertex);
    return it == adjacency_.end() ? 0 : it->second.size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> result;
    if (!containsVertex(start)) {
        return result;
    }

    std::unordered_set<Vertex> visited{start};
    std::queue<Vertex> queue;
    queue.push(start);

    while (!queue.empty()) {
        Vertex current = queue.front();
        queue.pop();
        result.push_back(current);

        for (const auto& next : neighbors(current)) {
            if (visited.insert(next).second) {
                queue.push(next);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Vertex> result;
    visited[vertex] = true;
    result.push_back(vertex);


    for (const auto& neighbor : neighbors(vertex)) {
        if (!visited[neighbor]) {
            auto subResult = dfsVisit(neighbor, visited);
            result.insert(result.end(), subResult.begin(), subResult.end());
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::unordered_map<Vertex, bool> visited;
    return dfsVisit(start, visited);
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    if (from == to) {
        return true;
    }

    std::unordered_set<Vertex> visited{from};
    std::queue<Vertex> queue;
    queue.push(from);

    while (!queue.empty()) {
        Vertex current = queue.front();
        queue.pop();

        for (const auto& [neighbor, _] : adjacency_.at(current)) {
            if (neighbor == to) {
                return true;
            }
            if (visited.insert(neighbor).second) {
                queue.push(neighbor);
            }
         }

    
    }

    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    if (from == to) {
        return {from};
    }

    using Entry = std::pair<long long, Vertex>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;

    std::unordered_map<Vertex, long long> distances;
    std::unordered_map<Vertex, Vertex> previous;

    distances[from] = 0;
    heap.push({0, from});

    while (!heap.empty()) {
        auto [currentDistance, currentVertex] = heap.top();
        heap.pop();

        if (currentDistance > distances[currentVertex]) {
            continue;
        }

        if (currentVertex == to) {
            break;
        }

        for (const auto& [next, weight] : adjacency_.at(currentVertex)) {
            long long edgeWeight = currentDistance + weight;
            auto it = distances.find(next);
            if (it == distances.end() || edgeWeight < it->second) {
                distances[next] = edgeWeight;
                previous[next] = currentVertex;
                heap.push({edgeWeight, next});
            }
        }
    }

    if (distances.find(to) == distances.end()) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex at = to; ; at = previous.at(at)){
        path.push_back(at);
        if (at == from) {
            break;
        }
    }
    std::reverse(path.begin(), path.end());
    return path;
}





std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    std::unordered_map<Vertex, bool> visited;
    std::vector<Vertex> finishedOrder;

    std::function<void(const Vertex&)> finishVisit = [&](const Vertex& vertex) {
        visited[vertex] = true;
        for (const auto& neighbor : neighbors(vertex)) {
            if (!visited[neighbor]) {
                finishVisit(neighbor);
            }
        }
        finishedOrder.push_back(vertex);
    };

    for (const auto& v : vertices()) {
        if (!visited[v]) {
            finishVisit(v);
        }
    }

    std::reverse(finishedOrder.begin(), finishedOrder.end());
    return finishedOrder;
}

Graph Graph::transpose() const {
    Graph reverse;

    for (const auto& [from, neighbors] : adjacency_) {
        reverse.addVertex(from);
    }

    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, weight] : neighbors) {
            reverse.addEdge(to, from, weight);
        }
    }

    return reverse;
}


std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    std::vector<std::vector<Vertex>> components;
    const auto order = topologicalOrder();
    const Graph transposedGraph = transpose();

    std::unordered_map<Vertex, bool> visited;
    for (const auto& vertex : order) {
        if (!visited[vertex]) {
            auto component = transposedGraph.dfsVisit(vertex, visited);
            std::sort(component.begin(), component.end());
            components.push_back(component);
        }
    }

    return components;
}



bool Graph::isStronglyConnected() const {
    if (empty()) {
        return false;
    }
    const Vertex& start = adjacency_.begin()->first;

    if (bfs(start).size() != vertexCount()) {
        return false;
    }

    return transpose().bfs(start).size() == vertexCount();
}
