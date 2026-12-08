#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>

// The graph is directed. adjacency_ lists each vertex's outgoing neighbors and
// weights_ stores the weight of each edge.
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
    return adjacency_.try_emplace(vertex).second;
}

// Missing endpoints are added. Duplicate edges are rejected.
bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (containsEdge(from, to)) {
        return false;
    }
    addVertex(from);
    addVertex(to);
    adjacency_[from].push_back(to);
    weights_[{from, to}] = weight;
    return true;
}

// Removes the vertex along with every edge going into or out of it.
bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }
    for (const auto& to : adjacency_[vertex]) {
        weights_.erase({vertex, to});
    }
    adjacency_.erase(vertex);
    for (auto& [from, list] : adjacency_) {
        list.erase(std::remove(list.begin(), list.end(), vertex), list.end());
        weights_.erase({from, vertex});
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsEdge(from, to)) {
        return false;
    }
    auto& list = adjacency_[from];
    list.erase(std::remove(list.begin(), list.end(), to), list.end());
    weights_.erase({from, to});
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.count(vertex) > 0;
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    return weights_.count({from, to}) > 0;
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    auto entry = adjacency_.find(vertex);
    if (entry == adjacency_.end()) {
        return {};
    }
    return entry->second;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    auto entry = weights_.find({from, to});
    if (entry == weights_.end()) {
        throw std::out_of_range("Edge does not exist");
    }
    return entry->second;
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
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

// Visits vertices level by level using a queue.
std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> order;
    if (!containsVertex(start)) {
        return order;
    }
    std::queue<Vertex> pending;
    std::unordered_set<Vertex> visited{start};
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        order.push_back(current);
        for (const auto& next : adjacency_.at(current)) {
            if (visited.insert(next).second) {
                pending.push(next);
            }
        }
    }
    return order;
}

// Follows one branch as far as possible before backtracking, using a stack.
std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    std::vector<Vertex> order;
    if (!containsVertex(start)) {
        return order;
    }
    std::stack<Vertex> pending;
    std::unordered_set<Vertex> visited;
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.top();
        pending.pop();
        if (!visited.insert(current).second) {
            continue;
        }
        order.push_back(current);
        // Push in reverse so neighbors are visited in the order they were added.
        const auto& list = adjacency_.at(current);
        for (auto next = list.rbegin(); next != list.rend(); ++next) {
            if (visited.count(*next) == 0) {
                pending.push(*next);
            }
        }
    }
    return order;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    std::vector<Vertex> reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

// Dijkstra's algorithm: lowest total weight, assuming no negative weights.
// Returns an empty vector when there is no path.
std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }
    using Entry = std::pair<long long, Vertex>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    std::unordered_map<Vertex, long long> distance{{from, 0}};
    std::unordered_map<Vertex, Vertex> previous;
    std::unordered_set<Vertex> done;
    pending.push({0, from});

    while (!pending.empty()) {
        Vertex current = pending.top().second;
        pending.pop();
        if (!done.insert(current).second) {
            continue;
        }
        if (current == to) {
            break;
        }
        for (const auto& next : adjacency_.at(current)) {
            long long candidate = distance[current] + weight(current, next);
            if (done.count(next) == 0 && (distance.count(next) == 0 || candidate < distance[next])) {
                distance[next] = candidate;
                previous[next] = current;
                pending.push({candidate, next});
            }
        }
    }

    if (done.count(to) == 0) {
        return {};
    }
    // Walk backwards from the destination, then reverse.
    std::vector<Vertex> path{to};
    while (path.back() != from) {
        path.push_back(previous.at(path.back()));
    }
    std::reverse(path.begin(), path.end());
    return path;
}
