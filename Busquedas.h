#ifndef BUSQUEDAS_H
#define BUSQUEDAS_H

#include "Grafo.h"
#include <string>
#include <vector>

using namespace std;

struct ResultadoBusqueda {
    bool encontrado;
    int clics;
    vector<string> camino;
};

class Busquedas {
public:
    static ResultadoBusqueda bfs(const Grafo& grafo, const string& origen, const string& destino);
};

#endif