#include "Reativo.h"
#include "ProbabilidadesReativo.h"
#include <cstdlib>

namespace probabilidadesReativo {

std::vector<double> iniciar(int numAlfas) {
    if (numAlfas <= 0) {
        return {};
    }
    return std::vector<double>(numAlfas, 1.0 / numAlfas);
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
