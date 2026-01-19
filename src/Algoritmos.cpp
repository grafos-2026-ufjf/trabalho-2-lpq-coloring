#include "../include/Algoritmos.h"
#include <algorithm>
#include <cmath>
#include <climits>
#include <iostream>
#include <random>

using namespace std;

bool ehSeguro(const Grafo& g, int u, int corTentativa, const vector<int>& cores, int p, int q) {
    const vector<int>& vizinhos = g.getVizinhos(u);
    
    for (int v : vizinhos) {
        if (cores[v] != -1) {
            if (abs(cores[v] - corTentativa) < p) return false;
        }
        
        const vector<int>& vizinhosDoVizinho = g.getVizinhos(v);
        for (int w : vizinhosDoVizinho) {
            if (w == u) continue;
            if (cores[w] != -1) {
                if (abs(cores[w] - corTentativa) < q) return false;
            }
        }
    }
    return true;
}

struct Candidato {
    int id;
    int grau;
};

bool compararGrau(const Candidato& a, const Candidato& b) {
    return a.grau > b.grau;
}

int obterNumeroCores(const vector<int>& cores) {
    int maxC = 0;
    for(int c : cores) if(c > maxC) maxC = c;
    return maxC;
}

vector<int> gulosoOriginal(const Grafo& g, int p, int q) {
    int n = g.getNumVertices();
    vector<int> cores(n, -1);
    vector<Candidato> ordem;

    for(int i=0; i<n; i++) ordem.push_back({i, (int)g.getVizinhos(i).size()});
    sort(ordem.begin(), ordem.end(), compararGrau);

    for (const auto& cand : ordem) {
        int u = cand.id;
        int cor = 0;
        while (true) {
            if (ehSeguro(g, u, cor, cores, p, q)) {
                cores[u] = cor;
                break;
            }
            cor++;
        }
    }
    return cores;
}

vector<int> gulosoRandomizado(const Grafo& g, int p, int q, float alpha, int maxIteracoes) {
    int n = g.getNumVertices();
    vector<int> melhorSolucao;
    int melhorSpan = INT_MAX;

    for (int iter = 0; iter < maxIteracoes; iter++) {
        if (iter % 10 == 0) {
            cout << "." << flush; 
        }
        vector<int> cores(n, -1);
        
        vector<Candidato> LC;
        for(int i=0; i<n; i++) LC.push_back({i, (int)g.getVizinhos(i).size()});
        sort(LC.begin(), LC.end(), compararGrau);

        while (!LC.empty()) {
            int maxGrau = LC.front().grau;
            int minGrau = LC.back().grau;
            float limite = maxGrau - alpha * (maxGrau - minGrau);

            vector<int> RCL;
            for (int i = 0; i < LC.size(); i++) {
                if (LC[i].grau >= limite) RCL.push_back(i);
                else break;
            }

            int indiceSorteado = RCL[rand() % RCL.size()];
            int u = LC[indiceSorteado].id;

            LC.erase(LC.begin() + indiceSorteado);

            int cor = 0;
            while (true) {
                if (ehSeguro(g, u, cor, cores, p, q)) {
                    cores[u] = cor;
                    break;
                }
                cor++;
            }
        }

        int spanAtual = obterNumeroCores(cores);
        if (spanAtual < melhorSpan) {
            melhorSpan = spanAtual;
            melhorSolucao = cores;
        }
    }
    return melhorSolucao;
}

vector<int> gulosoReativo(const Grafo& g, int p, int q, int maxIteracoes, int tamanhoBloco) {
    vector<float> alphas = {0.05f, 0.15f, 0.30f, 0.50f};
    int numAlphas = alphas.size();

    vector<double> probs(numAlphas, 1.0 / numAlphas);
    
    vector<double> medias(numAlphas, 0.0);
    vector<int> contadores(numAlphas, 0);

    vector<int> melhorSolucaoGlobal;
    int melhorSpanGlobal = INT_MAX;

    random_device rd;
    mt19937 gen(rd());

    for (int iter = 1; iter <= maxIteracoes; iter++) {
        if (iter % 50 == 0) {
            cout << "[Reativo Iter " << iter << "/" << maxIteracoes << "]" << endl;
        }
        
        discrete_distribution<int> roleta(probs.begin(), probs.end());
        int idxAlpha = roleta(gen);
        float alphaEscolhido = alphas[idxAlpha];

        vector<int> cores(g.getNumVertices(), -1);
        vector<Candidato> LC;
        for(int i=0; i<g.getNumVertices(); i++) LC.push_back({i, (int)g.getVizinhos(i).size()});
        sort(LC.begin(), LC.end(), compararGrau);

        while (!LC.empty()) {
            int maxGrau = LC.front().grau;
            int minGrau = LC.back().grau;
            if (LC.empty()) break;

            float limite = maxGrau - alphaEscolhido * (maxGrau - minGrau);

            vector<int> RCL;
            for (int i = 0; i < LC.size(); i++) {
                if (LC[i].grau >= limite) RCL.push_back(i);
                else break; 
            }

            if (RCL.empty()) RCL.push_back(0);
            uniform_int_distribution<> dis(0, RCL.size() - 1);
            int sorteadoIdx = RCL[dis(gen)];
            
            int u = LC[sorteadoIdx].id;
            LC.erase(LC.begin() + sorteadoIdx);

            int cor = 0;
            while (true) {
                if (ehSeguro(g, u, cor, cores, p, q)) {
                    cores[u] = cor;
                    break;
                }
                cor++;
            }
        }

        int spanAtual = obterNumeroCores(cores);

        if (spanAtual < melhorSpanGlobal) {
            melhorSpanGlobal = spanAtual;
            melhorSolucaoGlobal = cores;
        }

        contadores[idxAlpha]++;
        medias[idxAlpha] = medias[idxAlpha] + (spanAtual - medias[idxAlpha]) / contadores[idxAlpha];

        if (iter % tamanhoBloco == 0) {
            double somaQ = 0;
            vector<double> q_vals(numAlphas);

            for (int j = 0; j < numAlphas; j++) {
                if (contadores[j] == 0) {
                    q_vals[j] = 0.01;
                } else {
                    double custo = medias[j];
                    q_vals[j] = pow((double)melhorSpanGlobal / custo, 10);
                }
                somaQ += q_vals[j];
            }

            for (int j = 0; j < numAlphas; j++) {
                probs[j] = q_vals[j] / somaQ;
            }
        }
    }

    return melhorSolucaoGlobal;
}