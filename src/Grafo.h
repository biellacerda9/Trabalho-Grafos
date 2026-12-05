#ifndef GRAFO_H
#define GRAFO_H

#include <string>
using namespace std;

// Grafo não direcionado e sem pesos.
// No arquivo os vértices vão de 1 a n; aqui dentro vão de 0 a n-1.
//
// ATENÇÃO: nunca copie o grafo. Passe sempre como Grafo& g
// (ele tem arrays criados com new, e uma cópia apagaria os arrays duas vezes).
class Grafo {
public:
    Grafo();
    ~Grafo();

    // Lê o arquivo da instância. Devolve false se não conseguir abrir.
    bool lerArquivo(string caminho);

    int numVertices();
    int numArestas();
    int grau(int v);               // quantos vizinhos v tem
    int vizinho(int v, int i);     // o i-ésimo vizinho de v (i vai de 0 a grau(v)-1)
    bool temAresta(int u, int v);  // u e v estão ligados?

private:
    int n;            // número de vértices
    int m;            // número de arestas
    int* graus;       // graus[v] = quantos vizinhos v tem
    int** vizinhos;   // vizinhos[v][i] = i-ésimo vizinho de v
    bool** matriz;    // matriz[u][v] = true se u e v estão ligados

    void adicionarAresta(int u, int v);
};

#endif
