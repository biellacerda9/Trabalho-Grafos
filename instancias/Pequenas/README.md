# Instâncias pequenas com ótimos conhecidos

Os três grafos têm cinco vértices numerados de 1 a 5, como espera o leitor
de instâncias. Uma folha é um vértice de grau 1 na árvore geradora.

| Instância | Arestas de uma árvore ótima | Folhas da árvore | Máximo de folhas |
| --- | --- | --- | --- |
| [Estrela](estrela.txt) | (1, 2), (1, 3), (1, 4), (1, 5) | 2, 3, 4, 5 | 4 |
| [Caminho](caminho.txt) | (1, 2), (2, 3), (3, 4), (4, 5) | 1, 5 | 2 |
| [Ciclo](ciclo.txt) | (1, 2), (2, 3), (3, 4), (4, 5) | 1, 5 | 2 |

## Justificativas dos ótimos

- **Estrela.** Cada um dos vértices 2 a 5 tem uma única aresta incidente.
  Todas as quatro arestas são obrigatórias para cobrir esses vértices.
  Na única árvore geradora, os quatro vértices periféricos são folhas.
- **Caminho.** Remover qualquer aresta desconecta o grafo. A única árvore
  geradora é o próprio caminho, com folhas nas duas extremidades.
- **Ciclo.** A árvore geradora precisa usar quatro das cinco arestas.
  Retirar qualquer aresta do ciclo produz um caminho que cobre os cinco
  vértices e tem exatamente duas folhas.
