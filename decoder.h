#ifndef DECODER_H
#define DECODER_H

#pragma once
#include "graph.h"
#include <vector>

class WtssDecoder {
public:
    explicit WtssDecoder(const Graph& graph);

    std::vector<int> decodeSeedSet(std::vector<double>& chromosome) const;
    double decode(std::vector<double>& chromosome) const;

private:
    const Graph& g;
    std::vector<int> pruneSeedSet(std::vector<int> seedSet) const;
};

#endif // DECODER_H
