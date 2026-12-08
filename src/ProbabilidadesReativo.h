#ifndef PROBABILIDADES_REATIVO_H
#define PROBABILIDADES_REATIVO_H

#include <vector>

namespace probabilidadesReativo {

std::vector<double> iniciar(int numAlfas);

// Recebe probabilidades não negativas e normalizadas. Usa a semente do main.
// Devolve o índice sorteado, ou -1 se não houver probabilidade positiva.
int sortearIndice(const std::vector<double>& probabilidades);

}  // namespace probabilidadesReativo

#endif
