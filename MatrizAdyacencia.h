#ifndef MATRIZ_ADYACENCIA_H
#define MATRIZ_ADYACENCIA_H

#include "Grafo.h"
#include <string>
#include <vector>

using namespace std;

class MatrizAdyacencia : public Grafo {
private:
    vector<string> articulos;
    vector<vector<int>> matriz;

public:
    MatrizAdyacencia() = default;

    bool cargarDesdeArchivos(const string& rutaArticulos, const string& rutaEnlaces);

    int obtenerIndice(const string& articulo) const override;
    string obtenerArticulo(int indice) const override;
    int cantidadVertices() const override;
    vector<int> obtenerVecinos(int u) const override;
};

#endif