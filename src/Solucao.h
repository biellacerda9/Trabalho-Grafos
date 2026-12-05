#ifndef SOLUCAO_H
#define SOLUCAO_H

using namespace std;

// Maior número de vértices entre as instâncias (V2000).
const int MAX_VERTICES = 2000;

// Uma árvore geradora: a lista das suas arestas e quantas folhas ela tem.
// A aresta i liga os vértices origem[i] e destino[i] (de 0 a n-1).
// Pode ser copiada com = sem problema (os arrays têm tamanho fixo).
struct Solucao {
    int numArestas;
    int origem[MAX_VERTICES];
    int destino[MAX_VERTICES];
    int folhas;
};

// O que cada algoritmo devolve: a melhor árvore e os números para o CSV.
struct Resultado {
    Solucao melhor;
    double mediaFolhas;   // média das folhas de todas as iterações
    double melhorAlfa;    // α que deu a melhor árvore (só no reativo; nos outros, -1)
};

#endif
