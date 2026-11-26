#include <cmath>
#include <iomanip>
#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include "graph.h"
#include "decoder.h"
#include "BRKGA.h"
#include "MTRand.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Uso: ./brkga <caminho_da_instancia> [seed] [max_geracoes]" << std::endl;
        return 0;
    }

    std::string instancePath = argv[1];
    unsigned long seed = (argc >= 3) ? std::stoul(argv[2]) : 12345UL;
    unsigned maxGenerations = (argc >= 4) ? static_cast<unsigned>(std::stoul(argv[3])) : 100;

    auto startTime = std::chrono::steady_clock::now();

    Graph g;
    if (!g.loadFromFile(instancePath)) {
        std::cerr << "Erro ao abrir instancia: " << instancePath << std::endl;
        return 1;
    }

    if (g.n == 0) {
        std::cerr << "Grafo vazio." << std::endl;
        return 1;
    }

    // Parâmetros base do BRKGA (prontos para ajuste posterior com irace)
    const unsigned n = static_cast<unsigned>(g.n);
    const unsigned p = 100;        // tamanho da população
    const double pe = 0.20;      // fração de elite
    const double pm = 0.10;      // fração de mutantes
    const double rhoe = 0.70;    // probabilidade de herdar gene do pai elite
    const unsigned K = 1;        // número de populações independentes (ilhas)
    const unsigned MAX_THREADS = 1;

    WtssDecoder decoder(g);
    MTRand rng(seed);
    BRKGA<WtssDecoder, MTRand> algorithm(n, p, pe, pm, rhoe, decoder, rng, K, MAX_THREADS);

    double bestCost = algorithm.getBestFitness();

    for (unsigned gen = 0; gen < maxGenerations; ++gen) {
        algorithm.evolve();
        double currentBest = algorithm.getBestFitness();
        if (currentBest < bestCost) {
            bestCost = currentBest;
        }
    }

    std::vector<double> bestChromosome = algorithm.getBestChromosome();
    std::vector<int> bestSeed = decoder.decodeSeedSet(bestChromosome);

    // Validação da solução final
    bool isFeasible = g.isFeasibleSeed(bestSeed);
    double verifiedCost = 0.0;
    for (int u : bestSeed) {
        verifiedCost += g.cost[u];
    }

    auto endTime = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = endTime - startTime;

    if (!isFeasible || std::abs(verifiedCost - bestCost) > 1e-6) {
        std::cerr << "[ERRO DE VALIDACAO] Instancia: " << instancePath
                  << " | Viavel: " << (isFeasible ? "Sim" : "Nao")
                  << " | Custo BRKGA: " << bestCost
                  << " | Custo verificado: " << verifiedCost << std::endl;
        return 1;
    }

    std::cout << "Instancia: " << instancePath
              << " | Melhor custo: " << verifiedCost
              << " | Tamanho conjunto alvo: " << bestSeed.size()
              << " | Total de vertices: " << g.n
              << " | Viavel: Sim"
              << " | Tempo (s): " << elapsed.count() << std::endl;

    return 0;
}