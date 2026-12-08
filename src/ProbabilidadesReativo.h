#ifndef PROBABILIDADES_REATIVO_H
#define PROBABILIDADES_REATIVO_H

#include <vector>

namespace probabilidadesReativo {

struct EstatisticaAlfa {
    long long somaFolhas = 0;
    int tentativas = 0;

    void registrar(int folhas);
};

std::vector<double> iniciar(int numAlfas);

// Recalcula as probabilidades com as médias acumuladas até o fim do bloco.
std::vector<double> atualizar(const std::vector<EstatisticaAlfa>& estatisticas);

// Recebe probabilidades não negativas e normalizadas. Usa a semente do main.
// Devolve o índice sorteado, ou -1 se não houver probabilidade positiva.
int sortearIndice(const std::vector<double>& probabilidades);

}  // namespace probabilidadesReativo

#endif
