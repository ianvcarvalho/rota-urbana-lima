#include <iostream>
#include <string>
#include <vector>

#include "rota_urbana.h"

using namespace std;

int main(int argc, char *argv[]) {
    const int N = 20;
    string arquivo = (argc > 1) ? argv[1] : "Rota_Urbana_20.txt";

    Grafo g(N);
    if (!g.lerArquivo(arquivo))
        return 1;

    cout << "=== Algorítmo de Rota Urbana - menor tempo a partir do Deposito (N01) ===\n";
    cout << "Digite o numero do hub de destino (1 a " << N << "): ";

    int destino;
    if (!(cin >> destino) || destino < 1 || destino > N) {
        cout << "Destino invalido.\n";
        return 1;
    }
    destino--; // índice no vetor

    vector<int> dist, pai;
    g.dijkstra(0, dist, pai);

    if (dist[destino] >= INF) {
        cout << "Nao existe rota de N01 ate N" << destino + 1 << ".\n";
        return 0;
    }

    cout << "\nTempo minimo: " << dist[destino] << " minutos\n";
    cout << "Rota: ";
    vector<int> rota = g.caminho(pai, destino);
    for (size_t i = 0; i < rota.size(); i++) {
        if (i > 0)
            cout << " -> ";
        cout << "N" << (rota[i] + 1 < 10 ? "0" : "") << rota[i] + 1;
    }
    cout << "\n";

    return 0;
}
