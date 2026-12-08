#ifndef REATIVO_H
#define REATIVO_H

#include "Randomizado.h"
using namespace std;

// Guloso randomizado reativo.
// Recebe uma lista de valores de alfa (array "alfas" com "numAlfas" valores).
// A cada iteração sorteia um alfa conforme as probabilidades e roda o motor
// com a escolha aleatória usando esse alfa. A cada "bloco" iterações,
// atualiza as probabilidades: alfas que deram árvores melhores ficam mais prováveis.
// Devolve a melhor árvore, a média de folhas e o alfa que deu a melhor árvore.
// Em empate, mantém a primeira melhor árvore. Para parâmetros inválidos
// ou grafo sem árvore geradora, devolve resultado vazio com melhorAlfa = -1.
Resultado reativo(Grafo& g, double alfas[], int numAlfas, int iteracoes, int bloco);

#endif
