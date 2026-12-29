#include "Graph.hpp"
#include <cmath>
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

bool Graph::updateEdge(int a, int b, int cost) {
    if (a == b || cost < 0) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* forward = findEdge(nodeA, nodeB);
    Edge* backward = findEdge(nodeB, nodeA);
    if (forward == nullptr || backward == nullptr) {
        return false;
    }

    if (forward->cost == cost && backward->cost == cost) {
        return true; // valid command, no real change
    }

    forward->cost = cost;
    backward->cost = cost;
    invalidateDijkstraCache();
    return true;
}

bool Graph::closeEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* forward = findEdge(nodeA, nodeB);
    Edge* backward = findEdge(nodeB, nodeA);
    if (forward == nullptr || backward == nullptr) {
        return false;
    }

    if (forward->closed && backward->closed) {
        return true; // valid command, already closed
    }

    forward->closed = true;
    backward->closed = true;
    invalidateDijkstraCache();
    return true;
}

bool Graph::openEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);
    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* forward = findEdge(nodeA, nodeB);
    Edge* backward = findEdge(nodeB, nodeA);
    if (forward == nullptr || backward == nullptr) {
        return false;
    }

    if (!forward->closed && !backward->closed) {
        return true; // valid command, already open
    }

    forward->closed = false;
    backward->closed = false;
    invalidateDijkstraCache();
    return true;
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

void Graph::printFairMeetingNodes(const DynamicList<int>& participants) {
    const int participantCount = participants.size();
    if (participantCount == 0) {
        std::cout << "None\n";
        return;
    }

    DynamicList<Node*> sources;
    for (DynamicList<int>::Item* item = participants.head();
         item != nullptr;
         item = item->next) {
        Node* node = nodes_.find(item->value);
        if (node == nullptr) {
            std::cout << "None\n";
            return;
        }
        sources.pushBack(node);
    }

    struct Candidate {
        int number;
        double score;
    };

    DynamicList<Candidate> candidates;

    nodes_.forEach([&](Node* cafe) {
        DynamicList<long long> distances;
        long long distanceSum = 0;

        for (DynamicList<Node*>::Item* sourceItem = sources.head();
             sourceItem != nullptr;
             sourceItem = sourceItem->next) {
            Node* source = sourceItem->value;
            const DynamicList<DijkstraResult>& results = getDijkstraResults(source);

            bool found = false;
            long long distance = 0;
            for (DynamicList<DijkstraResult>::Item* resultItem = results.head();
                 resultItem != nullptr;
                 resultItem = resultItem->next) {
                if (resultItem->value.destination == cafe->number) {
                    distance = resultItem->value.distance;
                    found = true;
                    break;
                }
            }

            if (!found) {
                return; // cafe is unreachable for at least one participant
            }

            distances.pushBack(distance);
            distanceSum += distance;
        }

        double fairScore = 0.0;
        if (participantCount > 1) {
            double pairDifferenceSum = 0.0;
            for (DynamicList<long long>::Item* first = distances.head();
                 first != nullptr;
                 first = first->next) {
                for (DynamicList<long long>::Item* second = first->next;
                     second != nullptr;
                     second = second->next) {
                    long long diff = first->value - second->value;
                    if (diff < 0) {
                        diff = -diff;
                    }
                    pairDifferenceSum += static_cast<double>(diff);
                }
            }
            double pairCount =
                static_cast<double>(participantCount) * (participantCount - 1) / 2.0;
            fairScore = pairDifferenceSum / pairCount;
        }

        double averageDistance =
            static_cast<double>(distanceSum) / static_cast<double>(participantCount);
        double score = alpha_ * fairScore + (1.0 - alpha_) * averageDistance;

        Candidate candidate;
        candidate.number = cafe->number;
        candidate.score = score;
        candidates.pushBack(candidate);
    });

    if (candidates.isEmpty()) {
        std::cout << "None\n";
        return;
    }

    double bestScore = candidates.head()->value.score;
    for (DynamicList<Candidate>::Item* item = candidates.head();
         item != nullptr;
         item = item->next) {
        if (item->value.score < bestScore) {
            bestScore = item->value.score;
        }
    }

    DynamicList<int> winners;
    for (DynamicList<Candidate>::Item* item = candidates.head();
         item != nullptr;
         item = item->next) {
        if (item->value.score <= bestScore + kScoreTolerance) {
            winners.pushBack(item->value.number);
        }
    }

    // Print winners in ascending order without using STL sorting.
    bool firstPrinted = true;
    while (!winners.isEmpty()) {
        int smallest = winners.head()->value;
        for (DynamicList<int>::Item* item = winners.head();
             item != nullptr;
             item = item->next) {
            if (item->value < smallest) {
                smallest = item->value;
            }
        }

        if (!firstPrinted) {
            std::cout << ' ';
        }
        std::cout << smallest;
        firstPrinted = false;

        winners.removeFirstIf([smallest](int value) {
            return value == smallest;
        });
    }
    std::cout << '\n';
}

void Graph::setFairMode() {
    alpha_ = 1.0;
}

bool Graph::setWeightedMode(double alpha) {
    if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0) {
        return false;
    }
    alpha_ = alpha;
    return true;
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
