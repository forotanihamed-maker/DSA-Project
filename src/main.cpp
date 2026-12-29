#include <iostream>
#include <limits>
#include <sstream>
#include <string>

#include "Graph.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

int main() {
    int nodeCount = 0;
    int edgeCount = 0;
    if (!(std::cin >> nodeCount >> edgeCount) || nodeCount < 0 || edgeCount < 0) {
        std::cerr << "Error: invalid input header\n";
        return 1;
    }

    Graph graph;

    for (int i = 0; i < nodeCount; ++i) {
        int number = 0;
        if (!(std::cin >> number)) {
            std::cerr << "Error: incomplete node list\n";
            return 1;
        }
        if (!graph.addNode(number)) {
            std::cerr << "Error: invalid node\n";
            return 1;
        }
    }

    for (int i = 0; i < edgeCount; ++i) {
        int a = 0;
        int b = 0;
        int cost = 0;
        if (!(std::cin >> a >> b >> cost)) {
            std::cerr << "Error: incomplete edge list\n";
            return 1;
        }
        if (!graph.addEdge(a, b, cost)) {
            std::cerr << "Error: invalid edge\n";
            return 1;
        }
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    DynamicList<int> participants;

    auto invalidCommand = [](const std::string& command) {
        std::cerr << "Error: invalid command: " << command << '\n';
    };

    auto printResultIfParticipants = [&]() {
        if (!participants.isEmpty()) {
            graph.printFairMeetingNodes(participants);
        }
    };

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        if (!(input >> command)) {
            continue; // ignore empty lines
        }

        if (command == "exit") {
            std::string extra;
            if (input >> extra) {
                invalidCommand(command);
                continue;
            }
            break;
        }

        if (command == "test") {
            std::string extra;
            if (input >> extra) {
                invalidCommand(command);
                continue;
            }
            graph.printDfsOrder();
            continue;
        }

        if (command == "join") {
            int node = 0;
            std::string extra;
            if (!(input >> node) || (input >> extra) || !graph.hasNode(node)) {
                invalidCommand(command);
                continue;
            }
            participants.pushBack(node);
            graph.printFairMeetingNodes(participants);
            continue;
        }

        if (command == "left") {
            int node = 0;
            std::string extra;
            if (!(input >> node) || (input >> extra)) {
                invalidCommand(command);
                continue;
            }
            bool removed = participants.removeFirstIf([node](int value) {
                return value == node;
            });
            if (!removed) {
                invalidCommand(command);
                continue;
            }
            graph.printFairMeetingNodes(participants);
            continue;
        }

        if (command == "mode") {
            std::string mode;
            if (!(input >> mode)) {
                invalidCommand(command);
                continue;
            }

            if (mode == "fair") {
                std::string extra;
                if (input >> extra) {
                    invalidCommand(command);
                    continue;
                }
                graph.setFairMode();
                printResultIfParticipants();
            } else if (mode == "weighted") {
                double alpha = 0.0;
                std::string extra;
                if (!(input >> alpha) || (input >> extra) ||
                    !graph.setWeightedMode(alpha)) {
                    invalidCommand(command);
                    continue;
                }
                printResultIfParticipants();
            } else {
                invalidCommand(command);
            }
            continue;
        }

        if (command == "update") {
            int u = 0;
            int v = 0;
            int cost = 0;
            std::string extra;
            if (!(input >> u >> v >> cost) || (input >> extra) ||
                !graph.updateEdge(u, v, cost)) {
                invalidCommand(command);
                continue;
            }
            printResultIfParticipants();
            continue;
        }

        if (command == "close") {
            int u = 0;
            int v = 0;
            std::string extra;
            if (!(input >> u >> v) || (input >> extra) ||
                !graph.closeEdge(u, v)) {
                invalidCommand(command);
                continue;
            }
            printResultIfParticipants();
            continue;
        }

        if (command == "open") {
            int u = 0;
            int v = 0;
            std::string extra;
            if (!(input >> u >> v) || (input >> extra) ||
                !graph.openEdge(u, v)) {
                invalidCommand(command);
                continue;
            }
            printResultIfParticipants();
            continue;
        }

        if (command == "add") {
            int u = 0;
            int v = 0;
            int cost = 0;
            std::string extra;
            if (!(input >> u >> v >> cost) || (input >> extra) ||
                !graph.addEdge(u, v, cost)) {
                invalidCommand(command);
                continue;
            }
            printResultIfParticipants();
            continue;
        }

        if (command == "remove") {
            int u = 0;
            int v = 0;
            std::string extra;
            if (!(input >> u >> v) || (input >> extra) ||
                !graph.removeEdge(u, v)) {
                invalidCommand(command);
                continue;
            }
            printResultIfParticipants();
            continue;
        }

        invalidCommand(command);
    }

    return 0;
}
