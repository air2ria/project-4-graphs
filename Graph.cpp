#include "Graph.hpp"

#include <fstream>

Graph VertexCover::readFromFile(const std::string& filename) {
    std::ifstream fin(filename);
    if (fin.fail()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    Graph g;
    std::string line;
    while (std::getline(fin, line)) {
        size_t first = line.find("- ");
        size_t second = line.rfind("- ");
        if (first == std::string::npos) {
            continue;
        }

        Vertex from = line.substr(first + 2, 3);
        Vertex to = line.substr(second + 2, 3);

        g[from].insert(to);
        g[to].insert(from);
    }

    return g;
}

std::unordered_set<Vertex> VertexCover::cover_graph(Graph g) {
    std::unordered_set<Vertex> cover;

    while (true) {
        Vertex best;
        size_t maxDegree = 0;
        for (const auto& pair : g) {
            if (pair.second.size() > maxDegree) {
                best = pair.first;
                maxDegree = pair.second.size();
            }
        }

        if (maxDegree == 0) {
            break;
        }

        cover.insert(best);

        for (const Vertex& neighbor : g[best]) {
            if (neighbor != best) {
                g[neighbor].erase(best);
            }
        }
        g.erase(best);
    }

    return cover;
}
