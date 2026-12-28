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

void Graph::computeDijkstra(Node* source) {
    if (source == nullptr) {
        return;
    }

    struct State {
        Node* node;
        long long distance;
        bool finalized;
    };

    DynamicList<State> states;

    State initial;
    initial.node = source;
    initial.distance = 0;
    initial.finalized = false;
    states.pushBack(initial);

    while (true) {
        State* current = nullptr;
        for (DynamicList<State>::Item* item = states.head();
             item != nullptr;
             item = item->next) {
            if (!item->value.finalized &&
                (current == nullptr || item->value.distance < current->distance)) {
                current = &item->value;
            }
        }

        if (current == nullptr) {
            break;
        }

        current->finalized = true;
        Node* currentNode = current->node;
        long long currentDistance = current->distance;

        for (DynamicList<Edge>::Item* edgeItem = currentNode->edges.head();
             edgeItem != nullptr;
             edgeItem = edgeItem->next) {
            const Edge& edge = edgeItem->value;
            if (edge.closed) {
                continue;
            }

            Node* target = edge.target;
            long long candidate = currentDistance + static_cast<long long>(edge.cost);

            State* targetState = nullptr;
            for (DynamicList<State>::Item* stateItem = states.head();
                 stateItem != nullptr;
                 stateItem = stateItem->next) {
                if (stateItem->value.node == target) {
                    targetState = &stateItem->value;
                    break;
                }
            }

            if (targetState == nullptr) {
                State next;
                next.node = target;
                next.distance = candidate;
                next.finalized = false;
                states.pushBack(next);
            } else if (!targetState->finalized && candidate < targetState->distance) {
                targetState->distance = candidate;
            }
        }
    }

    // Replace the previous cached result list for this source.
    source->dijkstraResults.clear();
    for (DynamicList<State>::Item* item = states.head();
         item != nullptr;
         item = item->next) {
        DijkstraResult result;
        result.destination = item->value.node->number;
        result.distance = item->value.distance;
        source->dijkstraResults.pushBack(result);
    }
}

const DynamicList<DijkstraResult>& Graph::getDijkstraResults(Node* source) {
    if (source->dijkstraCacheVersion != graphVersion_) {
        computeDijkstra(source);
        source->dijkstraCacheVersion = graphVersion_;
    }
    return source->dijkstraResults;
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
