#include "Construtivo.h"
#include "Randomizado.h"
#include "Reativo.h"
#include "Verificador.h"
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
using namespace std;

void imprimirUso() {
    cout << "Uso:\n"
         << "  ./mlst <arquivo_da_instancia> guloso [--semente <numero>] [--csv <arquivo>]\n"
         << "  ./mlst <arquivo_da_instancia> randomizado --alfa <0 a 1> "
         << "--iteracoes <numero> [--semente <numero>] [--csv <arquivo>]\n"
         << "  ./mlst <arquivo_da_instancia> reativo --alfas <a1,a2,...> "
         << "--iteracoes <numero> --bloco <numero> [--semente <numero>] [--csv <arquivo>]\n";
}

// Lê uma lista como "0.1,0.2,0.3" para o array alfas.
// Devolve false se algum valor for inválido, estiver fora de [0, 1]
// ou se houver mais de maxAlfas valores.
bool lerListaAlfas(string texto, double alfas[], int& numAlfas, int maxAlfas) {
    numAlfas = 0;
    stringstream leitor(texto);
    string pedaco;
    while (getline(leitor, pedaco, ',')) {
        if (numAlfas == maxAlfas) {
            return false;
        }

        double valor;
        size_t caracteresLidos = 0;
        try {
            valor = stod(pedaco, &caracteresLidos);
        } catch (...) {
            return false;
        }
        if (caracteresLidos != pedaco.size() || valor < 0 || valor > 1) {
            return false;
        }

        alfas[numAlfas] = valor;
        numAlfas++;
    }
    return numAlfas > 0;
}

string protegerCSV(const string& valor) {
    string protegido = "\"";
    for (char caractere : valor) {
        if (caractere == '\"') {
            protegido += "\"\"";
        } else {
            protegido += caractere;
        }
    }
    protegido += "\"";
    return protegido;
}

string dataHoraAtual() {
    time_t agora = time(nullptr);
    tm* horarioLocal = localtime(&agora);
    if (horarioLocal == nullptr) {
        return "";
    }

    char texto[20];
    strftime(texto, sizeof(texto), "%Y-%m-%d %H:%M:%S", horarioLocal);
    return texto;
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
    string caminhoCSV = "resultados.csv";
    bool alfaInformado = false;
    bool iteracoesInformadas = false;
    bool sementeInformada = false;

    const int MAX_ALFAS = 10;
    double alfas[MAX_ALFAS];        // lista de alfas do reativo
    int numAlfas = 0;
    string textoAlfas;              // a lista como foi digitada, para o CSV
    int bloco = 0;
    bool alfasInformados = false;
    bool blocoInformado = false;

    if (algoritmo != "guloso" && algoritmo != "randomizado" && algoritmo != "reativo") {
        cout << "Algoritmo invalido. Use guloso, randomizado ou reativo." << endl;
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
        } else if (opcao == "--csv") {
            if (i + 1 >= argc) {
                cout << "Falta o caminho depois de --csv." << endl;
                return 1;
            }

            caminhoCSV = argv[++i];
            if (caminhoCSV.empty()) {
                cout << "O caminho depois de --csv nao pode estar vazio." << endl;
                return 1;
            }
        } else if (opcao == "--alfas") {
            if (i + 1 >= argc) {
                cout << "Falta o valor depois de --alfas." << endl;
                return 1;
            }
            textoAlfas = argv[++i];
            if (lerListaAlfas(textoAlfas, alfas, numAlfas, MAX_ALFAS) == false) {
                cout << "Valor invalido para --alfas. Exemplo: --alfas 0.1,0.2,0.3" << endl;
                return 1;
            }
            alfasInformados = true;
        } else if (opcao == "--bloco") {
            if (i + 1 >= argc) {
                cout << "Falta o valor depois de --bloco." << endl;
                return 1;
            }
            string valor = argv[++i];
            try {
                size_t caracteresLidos = 0;
                bloco = stoi(valor, &caracteresLidos);
                if (caracteresLidos != valor.size()) {
                    cout << "Valor invalido para --bloco." << endl;
                    return 1;
                }
            } catch (...) {
                cout << "Valor invalido para --bloco." << endl;
                return 1;
            }
            if (bloco <= 0) {
                cout << "O tamanho do bloco deve ser positivo." << endl;
                return 1;
            }
            blocoInformado = true;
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

    if (algoritmo == "reativo" && (!alfasInformados || !iteracoesInformadas || !blocoInformado)) {
        cout << "O algoritmo reativo requer --alfas, --iteracoes e --bloco." << endl;
        imprimirUso();
        return 1;
    }

    if (algoritmo != "reativo" && (alfasInformados || blocoInformado)) {
        cout << "As opcoes --alfas e --bloco so valem para o reativo." << endl;
        imprimirUso();
        return 1;
    }

    if (algoritmo == "reativo" && alfaInformado) {
        cout << "O reativo usa --alfas (lista), nao --alfa." << endl;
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
    } else if (algoritmo == "randomizado") {
        resultado = randomizado(g, alfa, iteracoes);
    } else {
        resultado = reativo(g, alfas, numAlfas, iteracoes, bloco);
    }
    auto fim = chrono::steady_clock::now();
    double tempoSegundos = chrono::duration<double>(fim - inicio).count();

    // Toda solução passa pelo verificador antes de ir para o CSV.
    // Assim, tudo o que está no CSV foi aprovado por ele.
    string motivo;
    if (verificar(g, resultado.melhor, motivo) == false) {
        cout << "Solucao REPROVADA pelo verificador: " << motivo << endl;
        cout << "Nada foi gravado no CSV." << endl;
        return 1;
    }

    ifstream arquivoExistente(caminhoCSV);
    bool escreverCabecalho = !arquivoExistente.good() ||
        arquivoExistente.peek() == ifstream::traits_type::eof();
    arquivoExistente.close();

    ofstream arquivoCSV(caminhoCSV, ios::app);
    if (!arquivoCSV.is_open()) {
        cerr << "Nao consegui gravar o arquivo " << caminhoCSV << endl;
        return 1;
    }

    if (escreverCabecalho) {
        arquivoCSV << "data_hora,instancia,algoritmo,alfa,iteracoes,bloco,"
                   << "semente,tempo_segundos,melhor_valor,alfa_vencedor,"
                   << "media_folhas\n";
    }

    arquivoCSV << protegerCSV(dataHoraAtual()) << ","
               << protegerCSV(caminhoInstancia) << ","
               << algoritmo << ",";
    if (alfaInformado) {
        arquivoCSV << setprecision(10) << alfa;
    } else if (alfasInformados) {
        arquivoCSV << protegerCSV(textoAlfas);   // ex.: "0.1,0.2,0.3"
    }
    arquivoCSV << ",";
    if (iteracoesInformadas) {
        arquivoCSV << iteracoes;
    }
    arquivoCSV << ",";
    if (blocoInformado) {
        arquivoCSV << bloco;
    }
    arquivoCSV << "," << semente << ","
               << fixed << setprecision(6) << tempoSegundos << ","
               << resultado.melhor.folhas << ",";
    if (resultado.melhorAlfa >= 0) {
        arquivoCSV << setprecision(10) << resultado.melhorAlfa;
    }
    arquivoCSV << "," << setprecision(6) << resultado.mediaFolhas << "\n";

    if (!arquivoCSV) {
        cerr << "Erro ao gravar os resultados no CSV." << endl;
        return 1;
    }

    cout << "Vertices: " << g.numVertices() << endl;
    cout << "Arestas: " << g.numArestas() << endl;
    cout << "Algoritmo: " << algoritmo << endl;
    cout << "Semente: " << semente << endl;
    if (algoritmo == "randomizado") {
        cout << "Alfa: " << alfa << endl;
        cout << "Iteracoes: " << iteracoes << endl;
    }
    if (algoritmo == "reativo") {
        cout << "Alfas: " << textoAlfas << endl;
        cout << "Iteracoes: " << iteracoes << endl;
        cout << "Bloco: " << bloco << endl;
        cout << "Alfa da melhor solucao: " << resultado.melhorAlfa << endl;
    }
    cout << "Verificador: solucao aprovada" << endl;
    cout << "Melhor numero de folhas: " << resultado.melhor.folhas << endl;
    cout << "Media de folhas: " << resultado.mediaFolhas << endl;
    cout << "Tempo de execucao (s): " << tempoSegundos << endl;
    cout << "Resultados registrados em " << caminhoCSV << endl;
    cout << "Arestas da solucao (formato CS Academy, base 1):" << endl;
    for (int i = 0; i < resultado.melhor.numArestas; i++) {
        cout << resultado.melhor.origem[i] + 1 << " "
             << resultado.melhor.destino[i] + 1 << endl;
    }

    return 0;
}
