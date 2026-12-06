#include "Verificador.h"
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void carregar(Grafo& grafo, const std::string& caminho) {
    if (!grafo.lerArquivo(caminho)) {
        std::cerr << "Falha ao carregar " << caminho << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void conferir(const std::string& caso, Grafo& grafo, Solucao solucao,
              const std::string& erroEsperado = "") {
    std::string motivo = "motivo anterior";
    const bool aceita = verificar(grafo, solucao, motivo);
    const bool resultadoEsperado = erroEsperado.empty()
        ? aceita && motivo.empty()
        : !aceita && motivo.find(erroEsperado) != std::string::npos;

    if (!resultadoEsperado) {
        std::cerr << "Falha em " << caso << ": esperava "
                  << (erroEsperado.empty() ? "aceitacao sem motivo" : erroEsperado)
                  << ", recebeu " << (aceita ? "aceitacao" : "rejeicao")
                  << " com motivo \"" << motivo << "\"\n";
        std::exit(EXIT_FAILURE);
    }
    std::cout << "OK: " << caso << '\n';
}

}  // namespace

int main() {
    Grafo estrela;
    Grafo caminho;
    Grafo ciclo;
    Grafo desconexo;
    carregar(estrela, "instancias/Pequenas/estrela.txt");
    carregar(caminho, "instancias/Pequenas/caminho.txt");
    carregar(ciclo, "instancias/Pequenas/ciclo.txt");
    carregar(desconexo, "testes/instancias/ciclo_com_vertice_isolado.txt");

    // As soluções usam os índices em base zero do leitor.
    const Solucao arvoreEstrela{4, {0, 0, 0, 0}, {1, 2, 3, 4}, 4};
    const Solucao arvoreCaminho{4, {0, 1, 2, 3}, {1, 2, 3, 4}, 2};
    conferir("estrela com quatro folhas", estrela, arvoreEstrela);
    conferir("caminho com duas folhas", caminho, arvoreCaminho);
    conferir("arvore geradora do ciclo com duas folhas", ciclo, arvoreCaminho);

    Solucao invalida = arvoreCaminho;
    --invalida.numArestas;
    conferir("aresta faltando", caminho, invalida, "n-1");

    invalida = arvoreCaminho;
    invalida.destino[3] = caminho.numVertices();
    conferir("vertice fora do intervalo", caminho, invalida, "vertice fora");

    invalida = arvoreCaminho;
    invalida.destino[0] = 2;
    conferir("aresta inexistente", caminho, invalida, "nao existe");

    invalida = arvoreCaminho;
    invalida.origem[1] = arvoreCaminho.destino[0];
    invalida.destino[1] = arvoreCaminho.origem[0];
    conferir("aresta repetida em sentido inverso", caminho, invalida, "repetida");

    const Solucao cicloComIsolado{4, {0, 1, 2, 3}, {1, 2, 3, 0}, 0};
    conferir("ciclo com vertice isolado", desconexo, cicloComIsolado, "nao conecta");

    invalida = arvoreCaminho;
    ++invalida.folhas;
    conferir("contagem de folhas incorreta", caminho, invalida, "difere do recalculado");
}
