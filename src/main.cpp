#include "Grafo.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Uso: ./mlst <arquivo_da_instancia>" << endl;
        return 1;
    }

    Grafo g;
    if (g.lerArquivo(argv[1]) == false) {
        cout << "Nao consegui ler o arquivo " << argv[1] << endl;
        return 1;
    }

    cout << "Vertices: " << g.numVertices() << endl;
    cout << "Arestas: " << g.numArestas() << endl;
    return 0;
}
