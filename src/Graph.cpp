#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int number) {
    if (nodes_.find(number) != nullptr) {
        return false;
    }

    Node* node = new Node(number);
    nodes_.insert(node);

    if (start_ == nullptr) {
        start_ = node;
    }

    return true;
}

bool Graph::addEdge(int a, int b, int cost) {
    if (a == b || cost < 0) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    if (findEdge(nodeA, nodeB) != nullptr || findEdge(nodeB, nodeA) != nullptr) {
        return false;
    }

    Edge forward;
    forward.target = nodeB;
    forward.cost = cost;
    forward.closed = false;

    Edge backward;
    backward.target = nodeA;
    backward.cost = cost;
    backward.closed = false;

    nodeA->edges.pushBack(forward);
    nodeB->edges.pushBack(backward);

    invalidateDijkstraCache();
    return true;
}

bool Graph::updateEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: keep open/closed state; invalidate cache on real change.
    return false;
}

bool Graph::closeEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::openEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::removeEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    if (findEdge(nodeA, nodeB) == nullptr || findEdge(nodeB, nodeA) == nullptr) {
        return false;
    }

    nodeA->edges.removeFirstIf([nodeB](const Edge& edge) {
        return edge.target == nodeB;
    });
    nodeB->edges.removeFirstIf([nodeA](const Edge& edge) {
        return edge.target == nodeA;
    });

    invalidateDijkstraCache();
    return true;
}

bool Graph::hasNode(int number) const {
    return nodes_.find(number) != nullptr;
}

void Graph::printDfsOrder() {
    visitedNodes_.clear();
    dfsFirst_ = true;

    if (start_ != nullptr) {
        dfs(start_);
    }

    std::cout << '\n';

    // Reset visited only for nodes visited in this traversal.
    for (DynamicList<Node*>::Item* item = visitedNodes_.head();
         item != nullptr;
         item = item->next) {
        if (item->value != nullptr) {
            item->value->visited = false;
        }
    }
    visitedNodes_.clear();
}

void Graph::printFairMeetingNodes(const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/) {
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache() {
    ++graphVersion_;
}

void Graph::dfs(Node* node) {
    if (node == nullptr || node->visited) {
        return;
    }

    node->visited = true;
    visitedNodes_.pushBack(node);

    if (!dfsFirst_) {
        std::cout << ' ';
    }
    std::cout << node->number;
    dfsFirst_ = false;

    for (DynamicList<Edge>::Item* item = node->edges.head();
         item != nullptr;
         item = item->next) {
        if (!item->value.closed) {
            dfs(item->value.target);
        }
    }
}

Edge* Graph::findEdge(Node* from, Node* to) {
    if (from == nullptr || to == nullptr) {
        return nullptr;
    }

    for (DynamicList<Edge>::Item* item = from->edges.head();
         item != nullptr;
         item = item->next) {
        if (item->value.target == to) {
            return &item->value;
        }
    }

    return nullptr;
}
