#include "decoder.h"

#include <algorithm>
#include <queue>
#include <vector>

WtssDecoder::WtssDecoder(const Graph& graph) : g(graph) {}

std::vector<int> WtssDecoder::decodeSeedSet(std::vector<double>& chromosome) const {
    const int n = g.n;
    if (n == 0) return {};

    std::vector<bool> inGraph(n, true);
    std::vector<int> remDeg(n, 0);
    std::vector<int> remThresh(n, 0);

    std::queue<int> qZero;   // Caso 1: remThresh[u] <= 0 (já satisfeito)
    std::queue<int> qForced; // Caso 2: remDeg[u] < remThresh[u] (obrigatório em S)

    for (int u = 0; u < n; ++u) {
        remDeg[u] = static_cast<int>(g.adj[u].size());
        remThresh[u] = g.threshold[u];

        if (remThresh[u] <= 0) {
            qZero.push(u);
        } else if (remDeg[u] < remThresh[u]) {
            qForced.push(u);
        }
    }

    std::vector<int> seedSet;
    int remaining = n;

    // Remove vértice u do grafo residual G':
    // - addToSeed == true: u entra em S (Caso 2) -> reduz d(v) e k(v)
    // - satisfied == true: u já tem k(u) <= 0 (Caso 1) -> reduz d(v) e k(v)
    // - ambos false: u foi adiado (Caso 3) -> reduz apenas d(v)
    auto removeVertex = [&](int u, bool addToSeed, bool satisfied) {
        if (!inGraph[u]) return;
        inGraph[u] = false;
        --remaining;

        if (addToSeed) {
            seedSet.push_back(u);
        }

        const bool reducesThreshold = (addToSeed || satisfied);
        for (int v : g.adj[u]) {
            if (!inGraph[v]) continue;
            --remDeg[v];
            if (reducesThreshold) {
                --remThresh[v];
            }

            if (remThresh[v] <= 0) {
                qZero.push(v);
            } else if (remDeg[v] < remThresh[v]) {
                qForced.push(v);
            }
        }
    };

    const double numVertices = static_cast<double>(n);

    while (remaining > 0) {
        // Drena primeiro Caso 1 (k(u) <= 0) e depois Caso 2 (d(u) < k(u))
        if (!qZero.empty() || !qForced.empty()) {
            while (!qZero.empty() || !qForced.empty()) {
                if (!qZero.empty()) {
                    int u = qZero.front();
                    qZero.pop();
                    if (inGraph[u] && remThresh[u] <= 0) {
                        removeVertex(u, false, true);
                    }
                } else {
                    int u = qForced.front();
                    qForced.pop();
                    if (inGraph[u]) {
                        if (remThresh[u] <= 0) {
                            removeVertex(u, false, true);
                        } else if (remDeg[u] < remThresh[u]) {
                            removeVertex(u, true, false);
                        }
                    }
                }
            }
            continue;
        }

        // Caso 3: para todo u em V', vale 0 < k(u) <= d(u)
        // Escolhe argmax_{u in V'} w_u * f(u), com f(u) = (c(u) * |V|) / (d(u) * (d(u) + 1 - k(u)))
        int bestU = -1;
        double bestScore = -1.0;

        for (int u = 0; u < n; ++u) {
            if (!inGraph[u]) continue;

            const double d = static_cast<double>(remDeg[u]);
            const double k = static_cast<double>(remThresh[u]);
            const double c = static_cast<double>(g.cost[u]);
            const double denom = d * (d + 1.0 - k);

            if (d <= 0.0 || denom <= 0.0) continue;

            const double fu = (c * numVertices) / denom;
            const double score = chromosome[u] * fu;

            if (score > bestScore) {
                bestScore = score;
                bestU = u;
            }
        }

        if (bestU != -1) {
            removeVertex(bestU, false, false);
        } else {
            // Fallback de segurança caso algum nó isolado/residual fique sem candidato válido
            for (int u = 0; u < n; ++u) {
                if (inGraph[u]) {
                    removeVertex(u, true, false);
                    break;
                }
            }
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