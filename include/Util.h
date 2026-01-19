#ifndef UTIL_H
#define UTIL_H

#include "Grafo.h"
#include <string>
#include <vector>

unsigned int configurarSemente(int argc, char* argv[]);

Grafo* lerArquivoDIMACS(std::string nomeArquivo);

void salvarSolucao(const std::string& nomeInstancia, const std::vector<int>& cores, const Grafo& g);

std::string obterDataHora();

#endif // UTIL_H