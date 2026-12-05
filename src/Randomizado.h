#ifndef RANDOMIZADO_H
#define RANDOMIZADO_H

#include "Construtivo.h"
using namespace std;

// Escolha aleatória: monta a lista de bons candidatos (LRC), que são os que têm
//   ganho >= ganhoMax - alfa * (ganhoMax - ganhoMin),
// e sorteia um deles com rand().
int escolhaAleatoria(int candidatos[], int numCandidatos, int ganho[], double alfa);

// Guloso randomizado: roda o motor "iteracoes" vezes com a escolha aleatória
// e devolve a melhor árvore encontrada e a média de folhas.
Resultado randomizado(Grafo& g, double alfa, int iteracoes);

#endif
