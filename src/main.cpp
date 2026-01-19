#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include "../include/Grafo.h"
#include "../include/Util.h"
#include "../include/Algoritmos.h"

using namespace std;

const int NUM_EXECUCOES = 10;         // 10
const int ITERACOES_RANDOM = 30;      // 30
const int ITERACOES_REATIVO = 300;    // 300
const int BLOCO_REATIVO = 40;         // 40

void registrarCSV(ofstream& csv, string data, string instancia, string algo, 
                  string params, unsigned int seed, double tempo, int solucao) {
    csv << data << "," 
        << instancia << "," 
        << algo << "," 
        << params << "," 
        << seed << "," 
        << fixed << setprecision(4) << tempo << "," 
        << solucao << endl;
    
    csv.flush(); 
}

int main(int argc, char* argv[]) {
    system("mkdir -p result"); 

    vector<string> instancias = {
        "instancias/inst1.col",
        "instancias/inst2.col",
        "instancias/inst3.col"
    };

    ofstream csv("result/experimentos_detalhado.csv", ios::app);
    
    csv.seekp(0, ios::end);
    if (csv.tellp() == 0) {
        csv << "Data,Instancia,Algoritmo,Parametros,Semente,Tempo(s),MelhorSolucao" << endl;
    }

    int p = 2, q = 1;

    for (const auto& arquivo : instancias) {
        cout << ">>> Lendo Instancia: " << arquivo << "..." << endl;
        Grafo* g = lerArquivoDIMACS(arquivo);
        if (!g) continue;

        string nomeInst = arquivo;

        // ====================================================
        // 1. GULOSO ORIGINAL
        cout << "   [Algoritmo: Guloso]" << endl;
        for(int i=0; i<NUM_EXECUCOES; i++) {
            clock_t inicio = clock();
            vector<int> sol = gulosoOriginal(*g, p, q);
            clock_t fim = clock();
            
            double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
            int span = obterNumeroCores(sol);

            registrarCSV(csv, obterDataHora(), nomeInst, "Guloso", 
                         "N/A", 0, tempo, span);
        }

        // ====================================================
        // 2. GULOSO RANDOMIZADO
        float alphas[] = {0.1f, 0.2f, 0.3f};
        
        for (float alpha : alphas) {
            cout << "   [Algoritmo: Randomizado Alpha " << alpha << "]" << endl;
            
            for (int i = 0; i < NUM_EXECUCOES; i++) {
                unsigned int seed = configurarSemente(argc, argv); 
                
                clock_t inicio = clock();
                vector<int> sol = gulosoRandomizado(*g, p, q, alpha, ITERACOES_RANDOM);
                clock_t fim = clock();

                double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
                int span = obterNumeroCores(sol);

                string params = "Alpha=" + to_string(alpha) + ";Iter=" + to_string(ITERACOES_RANDOM);
                
                registrarCSV(csv, obterDataHora(), nomeInst, "Randomizado", 
                             params, seed, tempo, span);
                
                cout << "      Exec " << i+1 << "/" << NUM_EXECUCOES << " | Span: " << span << endl; 
            }
        }

        // ====================================================
        // 3. GULOSO REATIVO
        cout << "   [Algoritmo: Reativo]" << endl;
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            unsigned int seed = configurarSemente(argc, argv);
            
            clock_t inicio = clock();
            vector<int> sol = gulosoReativo(*g, p, q, ITERACOES_REATIVO, BLOCO_REATIVO);
            clock_t fim = clock();

            double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
            int span = obterNumeroCores(sol);

            string params = "Bloco=" + to_string(BLOCO_REATIVO) + ";Iter=" + to_string(ITERACOES_REATIVO);

            registrarCSV(csv, obterDataHora(), nomeInst, "Reativo", 
                         params, seed, tempo, span);
            
            cout << "      Exec " << i+1 << "/" << NUM_EXECUCOES << " | Span: " << span << endl;
        }

        delete g;
    }

    csv.close();
    cout << "\n=== FIM DOS EXPERIMENTOS ===" << endl;
    return 0;
}