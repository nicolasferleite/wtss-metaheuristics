#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "BRKGA.h"
#include "MTRand.h"
#include "decoder.h"
#include "graph.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Uso: ./brkga <caminho_da_instancia> [seed] [max_geracoes] [max_sem_melhoria]" << std::endl;
        return 0;
    }

    std::string instancePath = argv[1];
    unsigned long seed = (argc >= 3) ? std::stoul(argv[2]) : 12345UL;
    unsigned maxGenerations = (argc >= 4) ? static_cast<unsigned>(std::stoul(argv[3])) : 1000;
    unsigned maxNoImprove   = (argc >= 5) ? static_cast<unsigned>(std::stoul(argv[4])) : 300;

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

    // Parâmetros do BRKGA para os resultados preliminares (TCC1)
    const unsigned n = static_cast<unsigned>(g.n);
    const unsigned p = 200;        // tamanho da população
    const double pe = 0.20;      // fração de elite
    const double pm = 0.15;      // fração de mutantes
    const double rhoe = 0.70;    // probabilidade de herdar gene do pai elite
    const unsigned K = 1;        // número de populações independentes (ilhas)
    const unsigned MAX_THREADS = 12;

    WtssDecoder decoder(g);
    MTRand rng(seed);
    BRKGA<WtssDecoder, MTRand> algorithm(n, p, pe, pm, rhoe, decoder, rng, K, MAX_THREADS);

    double bestCost = algorithm.getBestFitness();
    unsigned generationsWithoutImprove = 0;
    unsigned executedGenerations = 0;

    for (unsigned gen = 0; gen < maxGenerations; ++gen) {
        algorithm.evolve();
        executedGenerations++;

        double currentBest = algorithm.getBestFitness();
        if (currentBest < bestCost - 1e-9) {
            bestCost = currentBest;
            generationsWithoutImprove = 0;
        } else {
            generationsWithoutImprove++;
        }

        if (generationsWithoutImprove >= maxNoImprove) {
            break;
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