#ifndef CONSTRUTIVO_H
#define CONSTRUTIVO_H

#include "Grafo.h"
#include "Solucao.h"
using namespace std;

// Formato de uma "função de escolha":
//   recebe os candidatos (vértices já na árvore que ainda têm vizinhos fora dela),
//   quantos candidatos são, o ganho de cada vértice (vizinhos fora da árvore)
//   e o alfa; devolve o vértice que será expandido.
typedef int (*FuncaoEscolha)(int candidatos[], int numCandidatos, int ganho[], double alfa);

// Motor: monta uma árvore geradora. A cada passo pergunta à função "escolher"
// qual vértice expandir e liga a ele todos os seus vizinhos que estão fora da árvore.
Solucao construir(Grafo& g, FuncaoEscolha escolher, double alfa);

// Guloso: sempre escolhe o candidato de maior ganho (ignora o alfa).
int escolhaGulosa(int candidatos[], int numCandidatos, int ganho[], double alfa);
Resultado guloso(Grafo& g);

#endif
