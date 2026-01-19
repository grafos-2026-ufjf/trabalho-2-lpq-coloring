#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include <iostream>

using namespace std;

class Grafo {
private:
    int numVertices;
    int numArestas;
    bool direcionado;
    vector<vector<int>> listaAdj;

public:
    Grafo(int V, bool ehDirecionado = false);

    void adicionarAresta(int u, int v);

    int getNumVertices() const;
    int getNumArestas() const;
    const vector<int>& getVizinhos(int u) const;

    void imprimirResumo() const;
};

#endif // GRAFO_H