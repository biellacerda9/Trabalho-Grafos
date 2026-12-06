#include "Construtivo.h"
#include "Randomizado.h"
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
using namespace std;

void imprimirUso() {
    cout << "Uso:\n"
         << "  ./mlst <arquivo_da_instancia> guloso\n"
         << "  ./mlst <arquivo_da_instancia> randomizado --alfa <0 a 1> "
         << "--iteracoes <numero> [--semente <numero>]\n"
         << "  --semente e opcional para os dois algoritmos.\n";
}

int main(int argc, char* argv[]) {
    if (argc == 2 && string(argv[1]) == "--help") {
        imprimirUso();
        return 0;
    }

    if (argc < 3) {
        imprimirUso();
        return 1;
    }

    string caminhoInstancia = argv[1];
    string algoritmo = argv[2];
    double alfa = 0;
    int iteracoes = 0;
    unsigned int semente = 0;
    bool alfaInformado = false;
    bool iteracoesInformadas = false;
    bool sementeInformada = false;

    if (algoritmo != "guloso" && algoritmo != "randomizado") {
        cout << "Algoritmo invalido. Use guloso ou randomizado." << endl;
        imprimirUso();
        return 1;
    }

    for (int i = 3; i < argc; i++) {
        string opcao = argv[i];

        if (opcao == "--alfa") {
            if (i + 1 >= argc) {
                cout << "Falta o valor depois de --alfa." << endl;
                return 1;
            }

            string valor = argv[++i];
            try {
                size_t caracteresLidos = 0;
                alfa = stod(valor, &caracteresLidos);
                if (caracteresLidos != valor.size() || !isfinite(alfa)) {
                    cout << "Valor invalido para --alfa." << endl;
                    return 1;
                }
            } catch (...) {
                cout << "Valor invalido para --alfa." << endl;
                return 1;
            }

            if (alfa < 0 || alfa > 1) {
                cout << "O valor de --alfa deve estar entre 0 e 1." << endl;
                return 1;
            }
            alfaInformado = true;
        } else if (opcao == "--iteracoes") {
            if (i + 1 >= argc) {
                cout << "Falta o valor depois de --iteracoes." << endl;
                return 1;
            }

            string valor = argv[++i];
            try {
                size_t caracteresLidos = 0;
                iteracoes = stoi(valor, &caracteresLidos);
                if (caracteresLidos != valor.size()) {
                    cout << "Valor invalido para --iteracoes." << endl;
                    return 1;
                }
            } catch (...) {
                cout << "Valor invalido para --iteracoes." << endl;
                return 1;
            }

            if (iteracoes <= 0) {
                cout << "O numero de iteracoes deve ser positivo." << endl;
                return 1;
            }
            iteracoesInformadas = true;
        } else if (opcao == "--semente") {
            if (i + 1 >= argc) {
                cout << "Falta o valor depois de --semente." << endl;
                return 1;
            }

            string valor = argv[++i];
            try {
                size_t caracteresLidos = 0;
                unsigned long valorLido = stoul(valor, &caracteresLidos);
                if (caracteresLidos != valor.size() ||
                    valorLido > numeric_limits<unsigned int>::max()) {
                    cout << "Valor invalido para --semente." << endl;
                    return 1;
                }
                semente = static_cast<unsigned int>(valorLido);
            } catch (...) {
                cout << "Valor invalido para --semente." << endl;
                return 1;
            }
            sementeInformada = true;
        } else {
            cout << "Opcao desconhecida: " << opcao << endl;
            imprimirUso();
            return 1;
        }
    }

    if (algoritmo == "randomizado" && (!alfaInformado || !iteracoesInformadas)) {
        cout << "O algoritmo randomizado requer --alfa e --iteracoes." << endl;
        imprimirUso();
        return 1;
    }

    if (algoritmo == "guloso" && (alfaInformado || iteracoesInformadas)) {
        cout << "O algoritmo guloso nao usa --alfa nem --iteracoes." << endl;
        imprimirUso();
        return 1;
    }

    Grafo g;
    if (g.lerArquivo(caminhoInstancia) == false) {
        cout << "Nao consegui ler o arquivo " << caminhoInstancia << endl;
        return 1;
    }

    if (!sementeInformada) {
        semente = static_cast<unsigned int>(time(nullptr));
    }
    srand(semente);

    auto inicio = chrono::steady_clock::now();
    Resultado resultado;
    if (algoritmo == "guloso") {
        resultado = guloso(g);
    } else {
        resultado = randomizado(g, alfa, iteracoes);
    }
    auto fim = chrono::steady_clock::now();
    double tempoSegundos = chrono::duration<double>(fim - inicio).count();

    cout << "Vertices: " << g.numVertices() << endl;
    cout << "Arestas: " << g.numArestas() << endl;
    cout << "Algoritmo: " << algoritmo << endl;
    cout << "Semente: " << semente << endl;
    if (algoritmo == "randomizado") {
        cout << "Alfa: " << alfa << endl;
        cout << "Iteracoes: " << iteracoes << endl;
    }
    cout << "Melhor numero de folhas: " << resultado.melhor.folhas << endl;
    cout << "Media de folhas: " << resultado.mediaFolhas << endl;
    cout << "Tempo de execucao (s): " << tempoSegundos << endl;

    return 0;
}
