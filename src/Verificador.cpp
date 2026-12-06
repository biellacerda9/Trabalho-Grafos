#include "Verificador.h"
#include <algorithm>
#include <queue>
#include <set>
#include <utility>
#include <vector>

bool verificar(Grafo& g, Solucao& s, string& motivo) {
    motivo.clear();
    const int n = g.numVertices();
    if (n <= 0 || n > MAX_VERTICES) {
        motivo = "numero de vertices fora do intervalo suportado";
        return false;
    }
    if (s.numArestas != n - 1) {
        motivo = "a solucao deve ter exatamente n-1 arestas";
        return false;
    }

    std::set<std::pair<int, int>> arestas;
    std::vector<std::vector<int>> vizinhos(n);
    for (int i = 0; i < s.numArestas; ++i) {
        const int u = s.origem[i];
        const int v = s.destino[i];
        if (u < 0 || u >= n || v < 0 || v >= n) {
            motivo = "vertice fora do intervalo na aresta " + std::to_string(i + 1);
            return false;
        }
        if (!g.temAresta(u, v)) {
            motivo = "aresta " + std::to_string(i + 1) + " nao existe no grafo";
            return false;
        }
        if (!arestas.emplace(std::min(u, v), std::max(u, v)).second) {
            motivo = "aresta repetida na posicao " + std::to_string(i + 1);
            return false;
        }
        vizinhos[u].push_back(v);
        vizinhos[v].push_back(u);
    }

    std::vector<bool> visitados(n, false);
    std::queue<int> fila;
    visitados[0] = true;
    fila.push(0);
    int alcancados = 0;
    while (!fila.empty()) {
        const int u = fila.front();
        fila.pop();
        ++alcancados;
        for (int v : vizinhos[u]) {
            if (!visitados[v]) {
                visitados[v] = true;
                fila.push(v);
            }
        }
    }
    // Com n-1 arestas, a conectividade basta para garantir que é uma árvore.
    if (alcancados != n) {
        motivo = "a solucao nao conecta todos os vertices";
        return false;
    }

    const auto folhas = std::count_if(vizinhos.begin(), vizinhos.end(),
                                     [](const auto& lista) { return lista.size() == 1; });
    if (folhas != s.folhas) {
        motivo = "numero de folhas informado (" + std::to_string(s.folhas)
                 + ") difere do recalculado (" + std::to_string(folhas) + ")";
        return false;
    }
    return true;
}
