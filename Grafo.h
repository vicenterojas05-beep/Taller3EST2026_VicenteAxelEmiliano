#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <vector>

using namespace std;

class Grafo {
public:
    virtual ~Grafo() {};

    //traduccion entre nombre de artículo e índice (0 .. N-1)
    virtual int obtenerIndice(const string& articulo) const = 0;  //ese =0 en una funcion virtual obliga a la clase hija a tener la funcion
    virtual string obtenerArticulo(int indice) const = 0;

    //total de vértices en el grafo
    virtual int cantidadVertices() const = 0;

    //indices de los artículos alcanzables directamente desde el vértice 'u'
    virtual vector<int> obtenerVecinos(int u) const = 0;
};

#endif
