#ifndef VERIFICADOR_H
#define VERIFICADOR_H

#include "Grafo.h"
#include "Solucao.h"
#include <string>
using namespace std;

// Verificador: confere uma solução sem usar nenhum código dos algoritmos.
// Checa se:
//   - a árvore tem exatamente n-1 arestas;
//   - toda aresta existe no grafo e nenhuma se repete;
//   - a árvore liga todos os vértices (é conexa);
//   - o número de folhas informado na solução está certo (recalcula).
// Devolve true se estiver tudo certo. Se não, devolve false e escreve
// em "motivo" o que deu errado.
bool verificar(Grafo& g, Solucao& s, string& motivo);

#endif
