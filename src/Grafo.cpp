#include "Grafo.h"

// TODO (P1, passo 2): implementar a leitura e as consultas.

Grafo::Grafo() {
    n = 0;
    m = 0;
    graus = nullptr;
    vizinhos = nullptr;
    matriz = nullptr;
}

Grafo::~Grafo() {
}

bool Grafo::lerArquivo(string) {
    return false;
}

int Grafo::numVertices() {
    return n;
}

int Grafo::numArestas() {
    return m;
}

int Grafo::grau(int) {
    return 0;
}

int Grafo::vizinho(int, int) {
    return 0;
}

bool Grafo::temAresta(int, int) {
    return false;
}

void Grafo::adicionarAresta(int, int) {
}
