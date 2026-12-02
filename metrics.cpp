#include <iomanip>
#include <iostream>
#include <string>
#include "graph.h"

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        Graph g;
        std::string path = argv[i];
        if (!g.loadFromFile(path)) {
            std::cerr << "Erro ao abrir: " << path << "\n";
            continue;
        }

        double v = static_cast<double>(g.n);
        double e = static_cast<double>(g.m);
        double dens = (g.n > 1) ? (2.0 * e) / (v * (v - 1.0)) : 0.0;
        double gm = (2 * g.m) / g.n;

        std::cout << path
                  << " | |V|=" << g.n
                  << " | |E|=" << g.m
                  << " | dens=" << std::fixed << std::setprecision(6) << dens
                  << " | grau medio=" << std::fixed << std::setprecision(2) << gm
                  << " (" << std::setprecision(4) << (dens * 100.0) << "%)\n";
    }
    return 0;
}