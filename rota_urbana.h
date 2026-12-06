#ifndef ROTA_URBANA_H
#define ROTA_URBANA_H

#include <string>
#include <vector>

// sem caminho direto
const int INF = 99999;

class Grafo {
private:
    int n;                                  // vértices
    std::vector<std::vector<int> > matriz;  // matriz de adjacência (tempo em minutos)

public:
    // grafo com n vértices, sem nenhuma via.
    Grafo(int n);

    // le a matriz
    bool lerArquivo(const std::string &nome);

    // dijkstra a partir de origem
    void dijkstra(int origem, std::vector<int> &dist, std::vector<int> &pai) const;

    // monta o caminho
    std::vector<int> caminho(const std::vector<int> &pai, int destino) const;
};

#endif
