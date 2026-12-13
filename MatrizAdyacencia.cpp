#include "MatrizAdyacencia.h"
#include <fstream>

int MatrizAdyacencia::cantidadVertices() const {
    return static_cast<int>(articulos.size());
}

int MatrizAdyacencia::obtenerIndice(const string& articulo) const {
    for (int i = 0; i < static_cast<int>(articulos.size()); i++) {
        if (articulos[i] == articulo) {
            return i;
        }
    }
    return -1;
}

string MatrizAdyacencia::obtenerArticulo(int indice) const {
    if (indice < 0 || indice >= static_cast<int>(articulos.size())) {
        return "";
    }
    return articulos[indice];
}

vector<int> MatrizAdyacencia::obtenerVecinos(int u) const {
    vector<int> vecinos;
    if (u < 0 || u >= static_cast<int>(articulos.size())) {
        return vecinos;
    }

    for (int v = 0; v < static_cast<int>(articulos.size()); v++) {
        if (matriz[u][v] != 0) {
            vecinos.push_back(v);
        }
    }
    return vecinos;
}

bool MatrizAdyacencia::cargarDesdeArchivos(const string& rutaArticulos, const string& rutaEnlaces) {
    articulos.clear();
    matriz.clear();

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

    int n = static_cast<int>(articulos.size());
    matriz.assign(n, vector<int>(n, 0));

    ifstream archivoEnlaces(rutaEnlaces);
    if (!archivoEnlaces.is_open()) {
        return false;
    }

    string origenStr, destinoStr;
    while (archivoEnlaces >> origenStr >> destinoStr) {
        int u = obtenerIndice(origenStr);
        int v = obtenerIndice(destinoStr);
        if (u != -1 && v != -1) {
            matriz[u][v] = 1;
        }
    }
    archivoEnlaces.close();

    return true;
}