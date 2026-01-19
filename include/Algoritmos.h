#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "Grafo.h"
#include <vector>

std::vector<int> gulosoOriginal(const Grafo& g, int p, int q);

std::vector<int> gulosoRandomizado(const Grafo& g, int p, int q, float alpha, int maxIteracoes);

std::vector<int> gulosoReativo(const Grafo& g, int p, int q, int maxIteracoes, int tamanhoBloco);

int obterNumeroCores(const std::vector<int>& cores);

#endif // ALGORITMOS_H