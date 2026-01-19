#include "../include/Util.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

unsigned int configurarSemente(int argc, char* argv[]) {
    unsigned int seed;
    if (argc > 1) {
        seed = (unsigned int)atoi(argv[1]);
        cout << "Seed manual: " << seed << endl;
    } else {
        seed = (unsigned int)time(NULL);
    }
    srand(seed);
    return seed;
}

Grafo* lerArquivoDIMACS(string nomeArquivo) {
    ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        cerr << "ERRO: Nao foi possivel abrir " << nomeArquivo << endl;
        return nullptr;
    }

    Grafo* grafo = nullptr;
    string linha;

    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;
        stringstream ss(linha);
        char tipo;
        ss >> tipo;

        if (tipo == 'p') {
            string formato;
            int V, E;
            ss >> formato >> V >> E;
            grafo = new Grafo(V, false);
        } else if (tipo == 'e') {
            int u, v;
            ss >> u >> v;
            if (grafo) grafo->adicionarAresta(u - 1, v - 1);
        }
    }
    arquivo.close();
    return grafo;
}

void salvarSolucao(const string& nomeArquivoOriginal, const vector<int>& cores, const Grafo& g) {
    if (!fs::exists("solucao_instancias")) {
        fs::create_directories("solucao_instancias");
    }

    string nomeBase = fs::path(nomeArquivoOriginal).filename().string();
    string nomeSaida = "solucao_instancias/solucao_" + nomeBase;

    ofstream arquivo(nomeSaida);
    if (!arquivo.is_open()) return;

    arquivo << "--- SOLUCAO PARA: " << nomeBase << " ---" << endl;
    int maxCor = 0;
    for (int c : cores) if(c > maxCor) maxCor = c;
    arquivo << "Span: " << maxCor << endl;

    for (int i = 0; i < g.getNumVertices(); i++) {
        arquivo << "V" << (i + 1) << " Cor: " << cores[i] << endl;
    }
    arquivo.close();
}

string obterDataHora() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    stringstream ss;
    ss << 1900 + ltm->tm_year << "-" << 1 + ltm->tm_mon << "-" << ltm->tm_mday 
       << "_" << ltm->tm_hour << ":" << ltm->tm_min;
    return ss.str();
}