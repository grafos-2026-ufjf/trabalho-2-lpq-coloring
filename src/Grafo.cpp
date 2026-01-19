#include "../include/Grafo.h"

Grafo::Grafo(int V, bool ehDirecionado) {
    this->numVertices = V;
    this->numArestas = 0;
    this->direcionado = ehDirecionado;
    listaAdj.resize(V);
}

void Grafo::adicionarAresta(int u, int v) {
    listaAdj[u].push_back(v);

    if (!direcionado) {
        listaAdj[v].push_back(u);
    }
    numArestas++;
}

int Grafo::getNumVertices() const {
    return numVertices;
}

int Grafo::getNumArestas() const {
    return numArestas;
}

const vector<int>& Grafo::getVizinhos(int u) const {
    return listaAdj[u];
}

void Grafo::imprimirResumo() const {
    cout << "\n--- Resumo do Grafo ---" << endl;
    cout << "Vertices: " << numVertices << endl;
    cout << "Arestas: " << numArestas << endl;
    
    int limite = (numVertices < 5) ? numVertices : 5;
    cout << "Amostra de vizinhanca (primeiros " << limite << "):" << endl;
    
    for (int i = 0; i < limite; i++) {
        cout << "V" << (i + 1) << ": ";
        for (int vizinho : listaAdj[i]) {
            cout << (vizinho + 1) << " ";
        }
        cout << endl;
    }
    cout << "-----------------------\n" << endl;
}