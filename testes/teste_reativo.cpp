#include "Reativo.h"
#include "Verificador.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

constexpr unsigned int SEMENTE = 42;
constexpr int ITERACOES = 300;
constexpr int BLOCO = 40;

Resultado executar(Grafo& grafo) {
    double alfas[]{0.2, 0.5, 1.0};
    std::srand(SEMENTE);
    return reativo(grafo, alfas, 3, ITERACOES, BLOCO);
}

void exigir(bool condicao, const std::string& caminho, const std::string& mensagem) {
    if (!condicao) {
        std::cerr << caminho << ": " << mensagem << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void conferir(const std::string& caminho, int folhasEsperadas = -1) {
    Grafo grafo;
    exigir(grafo.lerArquivo(caminho), caminho, "falha ao ler a instancia");

    auto resultado = executar(grafo);
    std::string motivo;
    const bool valida = verificar(grafo, resultado.melhor, motivo);
    exigir(valida, caminho, "arvore invalida: " + motivo);

    const int folhas = resultado.melhor.folhas;
    const double alfa = resultado.melhorAlfa;
    exigir(alfa == 0.2 || alfa == 0.5 || alfa == 1.0, caminho, "alfa fora da lista");
    exigir(resultado.mediaFolhas >= 2.0 && resultado.mediaFolhas <= folhas,
           caminho, "media de folhas fora do intervalo esperado");
    if (folhasEsperadas >= 0) {
        exigir(folhas == folhasEsperadas && resultado.mediaFolhas == folhasEsperadas,
               caminho, "contagem de folhas diferente da esperada");
    }

    const auto repetido = executar(grafo);
    const auto& arvore = resultado.melhor;
    const auto& outra = repetido.melhor;
    exigir(outra.numArestas == arvore.numArestas && outra.folhas == folhas &&
               repetido.mediaFolhas == resultado.mediaFolhas && repetido.melhorAlfa == alfa &&
               std::equal(arvore.origem, arvore.origem + arvore.numArestas, outra.origem) &&
               std::equal(arvore.destino, arvore.destino + arvore.numArestas, outra.destino),
           caminho, "a execucao com a mesma semente apresentou outro resultado");

    std::cout << "OK: " << caminho << " | folhas: " << folhas
              << " | media: " << resultado.mediaFolhas << " | alfa: " << alfa << '\n';
}

}  // namespace

int main() {
    conferir("instancias/Pequenas/estrela.txt", 4);
    conferir("instancias/Pequenas/caminho.txt", 2);
    conferir("instancias/Pequenas/ciclo.txt", 2);
    // O motor fixa a raiz no vértice 1. O ótimo de quatro folhas exige
    // que esse vértice seja folha, mas a expansão inicial já lhe dá grau 3.
    conferir("instancias/Pequenas/pegadinha_guloso.txt", 3);
    conferir("instancias/Existing_Instances/V0030_d10.txt");
    conferir("instancias/Arasbaran_Real_Case/Arasbaran_Real_Case.txt");
}
