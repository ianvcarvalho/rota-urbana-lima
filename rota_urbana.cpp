#include "rota_urbana.h"

#include <algorithm>
#include <fstream>
#include <iostream>

using namespace std;

Grafo::Grafo(int n) : n(n), matriz(n, vector<int>(n, INF)) {}

bool Grafo::lerArquivo(const string &nome) {
    ifstream arq(nome.c_str());
    if (!arq.is_open()) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(arq >> matriz[i][j])) {
                return false;
            }
        }
    }
    return true;
}

//  dijkstra
void Grafo::dijkstra(int origem, vector<int> &dist, vector<int> &pai) const {
    vector<bool> visitado(n, false);

    dist.assign(n, INF);
    pai.assign(n, -1);
    dist[origem] = 0;

    for (int k = 0; k < n; k++) {
        // escolhe o não visitado com menor distância
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1 || dist[u] >= INF)
            break; 

        visitado[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visitado[v] && u != v && matriz[u][v] < INF) {
                if (dist[u] + matriz[u][v] < dist[v]) {
                    dist[v] = dist[u] + matriz[u][v];
                    pai[v] = u;
                }
            }
        }
    }
}

vector<int> Grafo::caminho(const vector<int> &pai, int destino) const {
    vector<int> rota;
    for (int v = destino; v != -1; v = pai[v])
        rota.push_back(v);
    reverse(rota.begin(), rota.end());
    return rota;
}
