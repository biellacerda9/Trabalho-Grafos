# Instâncias pequenas com ótimos conhecidos

Os vértices são numerados a partir de 1, como espera o leitor de instâncias.
Uma folha é um vértice de grau 1 na árvore geradora.

| Instância | Arestas de uma árvore ótima | Folhas da árvore | Máximo de folhas |
| --- | --- | --- | --- |
| [Estrela](estrela.txt) | (1, 2), (1, 3), (1, 4), (1, 5) | 2, 3, 4, 5 | 4 |
| [Caminho](caminho.txt) | (1, 2), (2, 3), (3, 4), (4, 5) | 1, 5 | 2 |
| [Ciclo](ciclo.txt) | (1, 2), (2, 3), (3, 4), (4, 5) | 1, 5 | 2 |
| [Contraexemplo do guloso](pegadinha_guloso.txt) | (1, 2), (2, 3), (2, 5), (4, 5), (5, 6) | 1, 3, 4, 6 | 4 |

## Justificativas dos ótimos

- **Estrela.** Cada um dos vértices 2 a 5 tem uma única aresta incidente.
  Todas as quatro arestas são obrigatórias para cobrir esses vértices.
  Na única árvore geradora, os quatro vértices periféricos são folhas.
- **Caminho.** Remover qualquer aresta desconecta o grafo. A única árvore
  geradora é o próprio caminho, com folhas nas duas extremidades.
- **Ciclo.** A árvore geradora precisa usar quatro das cinco arestas.
  Retirar qualquer aresta do ciclo produz um caminho que cobre os cinco
  vértices e tem exatamente duas folhas.
- **Contraexemplo do guloso.** Uma árvore de seis vértices com cinco folhas
  teria de ser uma estrela com centro de grau 5. O maior grau no grafo é 3,
  então qualquer árvore geradora tem no máximo quatro folhas. A árvore da
  tabela atinge esse limite usando 2 e 5 como vértices internos.

## Execução do guloso no contraexemplo

Os vértices 1, 2 e 5 empatam com grau 3. O guloso começa pelo vértice 1,
que tem o menor identificador.

| Passo | Candidatos (vértice, ganho) | Escolhido | Arestas inseridas |
| --- | --- | --- | --- |
| 1 | (1, 3) | 1 | (1, 2), (1, 3), (1, 4) |
| 2 | (2, 1), (4, 1) | 2 | (2, 5) |
| 3 | (5, 1) | 5 | (5, 6) |

A árvore construída tem três folhas (3, 4 e 6) e três vértices internos
(1, 2 e 5). Na árvore ótima da tabela, o vértice 1 é folha e apenas
2 e 5 são internos.
