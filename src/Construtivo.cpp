#include "Construtivo.h"

// TODO (P1, passos 3 e 4): implementar o motor e o guloso.

Solucao construir(Grafo&, FuncaoEscolha, double) {
    Solucao s;
    s.numArestas = 0;
    s.folhas = 0;
    return s;
}

int escolhaGulosa(int candidatos[], int, int[], double) {
    return candidatos[0];
}

Resultado guloso(Grafo&) {
    Resultado r;
    r.melhor.numArestas = 0;
    r.melhor.folhas = 0;
    r.mediaFolhas = 0;
    r.melhorAlfa = -1;
    return r;
}
