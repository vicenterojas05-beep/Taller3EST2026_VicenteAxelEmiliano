#include "ListaArcos.h"
#include <fstream>

int ListaArcos::cantidadVertices() const {
    return static_cast<int>(articulos.size());
}

int ListaArcos::obtenerIndice(const string& articulo) const {
    for (int i = 0; i < static_cast<int>(articulos.size()); i++) {
        if (articulos[i] == articulo) {
            return i;
        }
    }
    return -1;
}

string ListaArcos::obtenerArticulo(int indice) const {
    if (indice < 0 || indice >= static_cast<int>(articulos.size())) {
        return "";
    }
    return articulos[indice];
}

vector<int> ListaArcos::obtenerVecinos(int u) const {
    vector<int> vecinos;
    if (u < 0 || u >= static_cast<int>(articulos.size())) {
        return vecinos;
    }

    for (int i = 0; i < static_cast<int>(arcos.size()); i++) {
        if (arcos[i].origen == u) {
            vecinos.push_back(arcos[i].destino);
        }
    }
    return vecinos;
}

bool ListaArcos::cargarDesdeArchivos(const string& rutaArticulos, const string& rutaEnlaces) {
    articulos.clear();
    arcos.clear();

    ifstream archivoArticulos(rutaArticulos);
    if (!archivoArticulos.is_open()) {
        return false;
    }

    string linea;
    while (getline(archivoArticulos, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (!linea.empty()) {
            articulos.push_back(linea);
        }
    }
    archivoArticulos.close();

    ifstream archivoEnlaces(rutaEnlaces);
    if (!archivoEnlaces.is_open()) {
        return false;
    }

    string origenStr, destinoStr;
    while (archivoEnlaces >> origenStr >> destinoStr) {
        int u = obtenerIndice(origenStr);
        int v = obtenerIndice(destinoStr);
        if (u != -1 && v != -1) {
            Arco nuevoArco;
            nuevoArco.origen = u;
            nuevoArco.destino = v;
            arcos.push_back(nuevoArco);
        }
    }
    archivoEnlaces.close();

    return true;
}