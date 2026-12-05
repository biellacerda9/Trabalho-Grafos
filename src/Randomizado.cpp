#include "Randomizado.h"

// TODO (P2): implementar a escolha aleatória e o randomizado.

int escolhaAleatoria(int candidatos[], int, int[], double) {
    return candidatos[0];
}

Resultado randomizado(Grafo&, double, int) {
    Resultado r;
    r.melhor.numArestas = 0;
    r.melhor.folhas = 0;
    r.mediaFolhas = 0;
    r.melhorAlfa = -1;
    return r;
}
