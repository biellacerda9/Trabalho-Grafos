#include "Randomizado.h"
#include <cstdlib>
#include <vector>

// Escolhe um candidato da LRC e repete a construcao para guardar a melhor arvore.

int escolhaAleatoria(int candidatos[], int numCandidatos, int ganho[], double alfa)
{
    if (numCandidatos <= 0)
    {
        return -1;
    }

    // Garante que alfa fique no intervalo esperado: de 0 a 1.
    if (alfa < 0)
    {
        alfa = 0;
    }
    else if (alfa > 1)
    {
        alfa = 1;
    }

    int ganhoMax = ganho[candidatos[0]];
    int ganhoMin = ganho[candidatos[0]];

    for (int i = 1; i < numCandidatos; i++)
    {
        int ganhoAtual = ganho[candidatos[i]];

        if (ganhoAtual > ganhoMax)
        {
            ganhoMax = ganhoAtual;
        }
        if (ganhoAtual < ganhoMin)
        {
            ganhoMin = ganhoAtual;
        }
    }

    // A LRC contém os candidatos cujo ganho está próximo do maior ganho.
    double limite = ganhoMax - alfa * (ganhoMax - ganhoMin);
    vector<int> lrc;

    for (int i = 0; i < numCandidatos; i++)
    {
        int vertice = candidatos[i];
        if (ganho[vertice] >= limite)
        {
            lrc.push_back(vertice);
        }
    }

    int indiceSorteado = rand() % static_cast<int>(lrc.size());
    return lrc[indiceSorteado];
}

Resultado randomizado(Grafo &g, double alfa, int iteracoes)
{
    Resultado r;
    r.melhor.numArestas = 0;
    r.melhor.folhas = 0;
    r.mediaFolhas = 0;
    r.melhorAlfa = -1;

    if (iteracoes <= 0)
    {
        return r;
    }

    double somaFolhas = 0;

    for (int i = 0; i < iteracoes; i++)
    {
        Solucao atual = construir(g, escolhaAleatoria, alfa);
        somaFolhas += atual.folhas;

        // A primeira solução inicializa o melhor resultado; depois só trocamos
        // quando encontramos uma árvore com mais folhas.
        if (i == 0 || atual.folhas > r.melhor.folhas)
        {
            r.melhor = atual;
        }
    }

    r.mediaFolhas = somaFolhas / iteracoes;
    return r;
}
