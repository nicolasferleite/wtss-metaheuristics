#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

struct Graph {
    int n = 0;
    int m = 0;
    std::vector<std::vector<int>> adj;
    std::vector<double> cost;
    std::vector<int> threshold;

    bool loadFromFile(const std::string& filepath);
    bool isFeasibleSeed(const std::vector<int>& seedSet) const;
};

#endif // GRAPH_H
