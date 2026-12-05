#include "Construtivo.h"
using namespace std;

// Coloca o vértice v na árvore e avisa os vizinhos dele:
// cada vizinho passa a ter uma vizinha a menos fora da árvore (ganho diminui 1).
void colocarNaArvore(Grafo& g, int v, bool naArvore[], int ganho[]) {
    naArvore[v] = true;
    for (int i = 0; i < g.grau(v); i++) {
        int w = g.vizinho(v, i);
        ganho[w]--;
    }
}

Solucao construir(Grafo& g, FuncaoEscolha escolher, double alfa) {
    int n = g.numVertices();

    bool naArvore[MAX_VERTICES];    // naArvore[v] = true se v já está na árvore
    int ganho[MAX_VERTICES];        // ganho[v] = quantos vizinhos de v estão fora da árvore
    int grauNaArvore[MAX_VERTICES]; // quantas ligações v tem na árvore (para contar as folhas)
    int candidatos[MAX_VERTICES];   // vértices da árvore com ganho > 0

    // No começo ninguém está na árvore, então o ganho de cada vértice é o seu grau.
    for (int v = 0; v < n; v++) {
        naArvore[v] = false;
        ganho[v] = g.grau(v);
        grauNaArvore[v] = 0;
    }

    Solucao s;
    s.numArestas = 0;

    // Raiz: o vértice com mais vizinhos.
    int raiz = 0;
    for (int v = 1; v < n; v++) {
        if (g.grau(v) > g.grau(raiz)) {
            raiz = v;
        }
    }
    colocarNaArvore(g, raiz, naArvore, ganho);
    int foraDaArvore = n - 1;

    while (foraDaArvore > 0) {
        // Monta a lista de candidatos (em ordem crescente de número).
        int numCandidatos = 0;
        for (int v = 0; v < n; v++) {
            if (naArvore[v] == true && ganho[v] > 0) {
                candidatos[numCandidatos] = v;
                numCandidatos++;
            }
        }

        // Grafo desconexo: não dá para continuar. O verificador vai acusar.
        if (numCandidatos == 0) {
            break;
        }

        // Pergunta à função de escolha qual candidato expandir.
        int escolhido = escolher(candidatos, numCandidatos, ganho, alfa);

        // Liga ao escolhido todas as vizinhas dele que estão fora da árvore.
        for (int i = 0; i < g.grau(escolhido); i++) {
            int w = g.vizinho(escolhido, i);
            if (naArvore[w] == false) {
                s.origem[s.numArestas] = escolhido;
                s.destino[s.numArestas] = w;
                s.numArestas++;

                grauNaArvore[escolhido]++;
                grauNaArvore[w]++;

                colocarNaArvore(g, w, naArvore, ganho);
                foraDaArvore--;
            }
        }
    }

    // Folhas: vértices com exatamente uma ligação na árvore.
    s.folhas = 0;
    for (int v = 0; v < n; v++) {
        if (grauNaArvore[v] == 1) {
            s.folhas++;
        }
    }

    return s;
}

// Guloso: o candidato de maior ganho. Em caso de empate fica o primeiro
// da lista, que é o de menor número (a lista é montada em ordem crescente).
// O alfa não é usado aqui; ele só existe para a função ter o mesmo formato das outras.
int escolhaGulosa(int candidatos[], int numCandidatos, int ganho[], double /* alfa */) {
    int melhor = candidatos[0];
    for (int i = 1; i < numCandidatos; i++) {
        int v = candidatos[i];
        if (ganho[v] > ganho[melhor]) {
            melhor = v;
        }
    }
    return melhor;
}

// Algoritmo guloso: roda o motor uma única vez com a escolha gulosa.
Resultado guloso(Grafo& g) {
    Resultado r;
    r.melhor = construir(g, escolhaGulosa, 0);
    r.mediaFolhas = r.melhor.folhas;
    r.melhorAlfa = -1;
    return r;
}
