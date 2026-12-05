#include "Grafo.h"
#include <fstream>
#include <sstream>
using namespace std;

Grafo::Grafo() {
    n = 0;
    m = 0;
    graus = nullptr;
    vizinhos = nullptr;
    matriz = nullptr;
}

// Libera a memória criada com new em lerArquivo.
Grafo::~Grafo() {
    for (int v = 0; v < n; v++) {
        delete[] vizinhos[v];
        delete[] matriz[v];
    }
    delete[] graus;
    delete[] vizinhos;
    delete[] matriz;
}

bool Grafo::lerArquivo(string caminho) {
    ifstream arquivo(caminho);
    if (arquivo.is_open() == false) {
        return false;
    }

    // Linhas 1 e 2: "V: 30" e "E: 44"
    string rotulo;
    int totalArestas;
    arquivo >> rotulo >> n;
    arquivo >> rotulo >> totalArestas;

    // Termina a linha do "E:" e pula a linha "Edge_Id Vi Vj"
    string linha;
    getline(arquivo, linha);
    getline(arquivo, linha);

    // Cria os arrays: uma linha para cada vértice
    graus = new int[n];
    vizinhos = new int*[n];
    matriz = new bool*[n];
    for (int v = 0; v < n; v++) {
        graus[v] = 0;
        vizinhos[v] = new int[n];
        matriz[v] = new bool[n];
        for (int w = 0; w < n; w++) {
            matriz[v][w] = false;
        }
    }

    // Lê as arestas. A linha i começa com "e" + i, por exemplo "e7".
    // Pulamos esse começo pelo tamanho, porque no maior arquivo
    // o número da aresta às vezes gruda no primeiro vértice ("e10000001246").
    for (int i = 1; i <= totalArestas; i++) {
        getline(arquivo, linha);
        string inicio = "e" + to_string(i);
        string resto = linha.substr(inicio.length());

        stringstream leitor(resto);
        int u, v;
        leitor >> u >> v;

        adicionarAresta(u - 1, v - 1);   // arquivo vai de 1 a n; aqui de 0 a n-1
    }

    return true;
}

void Grafo::adicionarAresta(int u, int v) {
    vizinhos[u][graus[u]] = v;
    graus[u]++;
    vizinhos[v][graus[v]] = u;
    graus[v]++;
    matriz[u][v] = true;
    matriz[v][u] = true;
    m++;
}

int Grafo::numVertices() {
    return n;
}

int Grafo::numArestas() {
    return m;
}

int Grafo::grau(int v) {
    return graus[v];
}

int Grafo::vizinho(int v, int i) {
    return vizinhos[v][i];
}

bool Grafo::temAresta(int u, int v) {
    return matriz[u][v];
}
