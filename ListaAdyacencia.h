#ifndef LISTA_ADYACENCIA_H
#define LISTA_ADYACENCIA_H

#include "Grafo.h"
#include <string>
#include <vector>

using namespace std;

class ListaAdyacencia : public Grafo {
private:
    vector<string> articulos;
    vector<vector<int>> listaAdy;

public:
    ListaAdyacencia() = default;

    //carga articuloss  y enlaces dirigidos
    bool cargarDesdeArchivos(const string& rutaArticulos, const string& rutaEnlaces);

    //metodos heredados de Grafo
    int obtenerIndice(const string& articulo) const override;
    string obtenerArticulo(int indice) const override;
    int cantidadVertices() const override;
    vector<int> obtenerVecinos(int u) const override;
};

#endif