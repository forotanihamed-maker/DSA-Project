#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int /*number*/) {
    // TODO: first node becomes start_; reject duplicates.
    return false;
}

bool Graph::addEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: validate input; store in both directions.
    return false;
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

bool Graph::hasNode(int /*number*/) const {
    // TODO
    return false;
}

void Graph::printDfsOrder() {
    // TODO: space-separated, one line; open edges only; independent runs.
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
    // TODO: bump graphVersion_; stale caches are detected lazily.
}

void Graph::dfs(Node* /*node*/) {
    // TODO: skip closed edges; reset visited afterwards.
}