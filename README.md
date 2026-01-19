# Problema de Coloração L(p,q) - Abordagens Heurísticas

Este repositório contém a implementação de algoritmos heurísticos para resolução do problema de coloração de grafos $L(p,q)$, desenvolvido como trabalho prático da disciplina de **Teoria dos Grafos (DCC059)** da UFJF.

O objetivo é minimizar o *span* (maior cor utilizada) respeitando as restrições de distância $p$ e $q$.

## 🚀 Algoritmos Implementados

1.  **Algoritmo Guloso (Construtivo):** Baseado na heurística de ordenação por maior grau (Welsh-Powell).
2.  **Algoritmo Guloso Randomizado (GRASP):** Utiliza uma Lista Restrita de Candidatos (RCL) controlada por um parâmetro $\alpha$.
3.  **Algoritmo Guloso Randomizado Reativo:** Ajusta dinamicamente as probabilidades de escolha do $\alpha$ durante a execução.

## 📂 Estrutura do Projeto

```text
.
├── src/           # Implementação (.cpp)
├── include/       # Cabeçalhos (.h)
├── instancias/    # Arquivos de entrada (.col / DIMACS)
├── result/        # Saída dos logs de execução (.csv)
└── bin/           # Executável (gerado após compilação)
```

## 🛠️ Como Compilar

O projeto utiliza C++17. Certifique-se de ter o g++ instalado.

No terminal, na raiz do projeto, execute:

```bash
# 1. Cria a pasta para o executável (caso não exista)
mkdir -p bin

# 2. Compila o código
g++ -std=c++17 -I include src/*.cpp -o bin/projeto
```

## ▶️ Como Rodar

Para executar os testes definidos no `main.cpp`:

```bash
./bin/projeto
```

### Configuração

As instâncias a serem testadas e os parâmetros de execução (número de iterações, valores de p e q) podem ser configurados editando diretamente o arquivo `src/main.cpp`.