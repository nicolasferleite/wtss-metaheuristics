#include "graph.h"
#include <algorithm>
#include <fstream>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

bool Graph::loadFromFile(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) return false;

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        // Remove espaços/quebras de linha nas pontas
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        size_t end = line.find_last_not_of(" \t\r\n");
        lines.push_back(line.substr(start, end - start + 1));
    }

    // Precisa ter pelo menos 1 aresta + linha de custos + linha de limiares
    if (lines.size() < 3) return false;

    size_t numEdgeLines = lines.size() - 2;
    std::vector<std::pair<int, int>> edges;
    edges.reserve(numEdgeLines);

    int maxNodeId = 0;
    for (size_t i = 0; i < numEdgeLines; ++i) {
        std::istringstream iss(lines[i]);
        int u, v;
        if (!(iss >> u >> v)) return false;
        edges.emplace_back(u, v);
        maxNodeId = std::max({maxNodeId, u, v});
    }

    // Nós vão de 0 até maxNodeId
    n = maxNodeId + 1;
    m = static_cast<int>(edges.size());

    adj.assign(n, {});
    cost.assign(n, 0.0);
    threshold.assign(n, 0);

    // Monta lista de adjacência (grafo não-direcionado por padrão no WTSS)
    for (const auto& [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Linha (m + 1): custos (b)
    {
        std::istringstream iss(lines[numEdgeLines]);
        for (int i = 0; i < n; ++i) {
            if (!(iss >> cost[i])) return false;
        }
    }

    // Linha (m + 2): limiares (g)
    {
        std::istringstream iss(lines[numEdgeLines + 1]);
        for (int i = 0; i < n; ++i) {
            if (!(iss >> threshold[i])) return false;
        }
    }

    return true;
}

bool Graph::isFeasibleSeed(const std::vector<int>& seedSet) const {
    if (n == 0) return false;

    std::vector<bool> active(n, false);
    std::vector<int> activeNeighbors(n, 0);
    std::queue<int> q;

    int activatedCount = 0;
    for (int u : seedSet) {
        if (u >= 0 && u < n && !active[u]) {
            active[u] = true;
            q.push(u);
            activatedCount++;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (!active[v]) {
                activeNeighbors[v]++;
                if (activeNeighbors[v] >= threshold[v]) {
                    active[v] = true;
                    q.push(v);
                    activatedCount++;
                }
            }
        }
    }

    return activatedCount == n;
}