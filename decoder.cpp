#include "decoder.h"
#include <algorithm>
#include <numeric>
#include <queue>
#include <vector>

WtssDecoder::WtssDecoder(const Graph& graph) : g(graph) {}

std::vector<int> WtssDecoder::decodeSeedSet(std::vector<double>& chromosome) const {
    if (g.n == 0) return {};

    std::vector<int> order(g.n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        return chromosome[a] < chromosome[b];
    });

    std::vector<bool> active(g.n, false);
    std::vector<int> activeNeighbors(g.n, 0);
    std::queue<int> q;
    std::vector<int> seedSet;
    int activatedCount = 0;

    auto propagate = [&]() {
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : g.adj[u]) {
                if (!active[v]) {
                    activeNeighbors[v]++;
                    if (activeNeighbors[v] >= g.threshold[v]) {
                        active[v] = true;
                        q.push(v);
                        activatedCount++;
                    }
                }
            }
        }
    };

    for (int v = 0; v < g.n; ++v) {
        if (!active[v] && g.threshold[v] <= 0) {
            active[v] = true;
            q.push(v);
            activatedCount++;
        }
    }
    propagate();

    for (int u : order) {
        if (activatedCount == g.n) break;
        if (!active[u]) {
            seedSet.push_back(u);
            active[u] = true;
            q.push(u);
            activatedCount++;
            propagate();
        }
    }

    return pruneSeedSet(seedSet);
}

double WtssDecoder::decode(std::vector<double>& chromosome) const {
    std::vector<int> seedSet = decodeSeedSet(chromosome);
    double totalCost = 0.0;
    for (int u : seedSet) {
        totalCost += g.cost[u];
    }
    return totalCost;
}

std::vector<int> WtssDecoder::pruneSeedSet(std::vector<int> seedSet) const {
    // Ordena do maior custo para o menor para tentar remover os mais caros primeiro
    std::sort(seedSet.begin(), seedSet.end(), [&](int a, int b) {
        return g.cost[a] > g.cost[b];
    });

    std::vector<int> current = seedSet;
    for (size_t i = 0; i < current.size(); ) {
        std::vector<int> trial;
        trial.reserve(current.size() - 1);
        for (size_t j = 0; j < current.size(); ++j) {
            if (i != j) trial.push_back(current[j]);
        }

        if (g.isFeasibleSeed(trial)) {
            current = std::move(trial);
        } else {
            ++i;
        }
    }
    return current;
}