#include "Reativo.h"
#include "ProbabilidadesReativo.h"
#include <cstdlib>

namespace probabilidadesReativo {

void EstatisticaAlfa::registrar(int folhas) {
    somaFolhas += folhas;
    ++tentativas;
}

std::vector<double> iniciar(int numAlfas) {
    if (numAlfas <= 0) {
        return {};
    }
    return std::vector<double>(numAlfas, 1.0 / numAlfas);
}

std::vector<double> atualizar(const std::vector<EstatisticaAlfa>& estatisticas) {
    const int numAlfas = static_cast<int>(estatisticas.size());
    std::vector<double> pesos(numAlfas, 0.0);
    double somaMedias = 0.0;
    int alfasObservados = 0;
    for (int i = 0; i < numAlfas; ++i) {
        const auto& atual = estatisticas[i];
        if (atual.tentativas > 0) {
            pesos[i] = static_cast<double>(atual.somaFolhas) / atual.tentativas;
            somaMedias += pesos[i];
            ++alfasObservados;
        }
    }
    if (somaMedias == 0.0) {
        return iniciar(numAlfas);
    }

    // Na regra de maximização com delta = 1, o melhor valor é um
    // divisor comum e cancela na normalização. Para um alfa sem amostra,
    // usamos a média dos alfas observados para manter a chance de testá-lo.
    const double pesoSemAmostra = somaMedias / alfasObservados;
    const double somaPesos = somaMedias + (numAlfas - alfasObservados) * pesoSemAmostra;
    for (int i = 0; i < numAlfas; ++i) {
        if (estatisticas[i].tentativas == 0) {
            pesos[i] = pesoSemAmostra;
        }
        pesos[i] /= somaPesos;
    }
    return pesos;
}

int sortearIndice(const std::vector<double>& probabilidades) {
    const double sorteio = std::rand() / (static_cast<double>(RAND_MAX) + 1.0);
    double acumulada = 0.0;
    int ultimoPositivo = -1;
    for (int i = 0; i < static_cast<int>(probabilidades.size()); ++i) {
        if (probabilidades[i] > 0.0) {
            ultimoPositivo = i;
            acumulada += probabilidades[i];
            if (sorteio < acumulada) {
                return i;
            }
        }
    }
    // A soma pode ficar ligeiramente abaixo de 1 por arredondamento.
    return ultimoPositivo;
}

}  // namespace probabilidadesReativo

// TODO (P3): implementar o reativo.

Resultado reativo(Grafo&, double[], int, int, int) {
    Resultado r;
    r.melhor.numArestas = 0;
    r.melhor.folhas = 0;
    r.mediaFolhas = 0;
    r.melhorAlfa = -1;
    return r;
}
