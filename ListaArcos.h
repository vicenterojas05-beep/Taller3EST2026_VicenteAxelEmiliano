#ifndef LISTA_ARCOS_H
#define LISTA_ARCOS_H

#include "Grafo.h"
#include <string>
#include <vector>

using namespace std;

struct Arco {
    int origen;
    int destino;
};

class ListaArcos : public Grafo {
private:
    vector<string> articulos;
    vector<Arco> arcos;

public:
    ListaArcos() = default;

    bool cargarDesdeArchivos(const string& rutaArticulos, const string& rutaEnlaces);

    int obtenerIndice(const string& articulo) const override;
    string obtenerArticulo(int indice) const override;
    int cantidadVertices() const override;
    vector<int> obtenerVecinos(int u) const override;
};

#endif