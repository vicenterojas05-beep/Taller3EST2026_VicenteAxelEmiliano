#include "ListaAdyacencia.h"
#include <fstream>

int ListaAdyacencia::cantidadVertices() const {
    return static_cast<int>(articulos.size());
}

int ListaAdyacencia::obtenerIndice(const string& articulo) const {
    for (int i = 0; i < static_cast<int>(articulos.size()); i++) {
        if (articulos[i] == articulo) {
            return i;
        }
    }
    return -1;
}

string ListaAdyacencia::obtenerArticulo(int indice) const {
    if (indice < 0 || indice >= static_cast<int>(articulos.size())) {
        return "";
    }
    return articulos[indice];
}

vector<int> ListaAdyacencia::obtenerVecinos(int u) const {
    if (u < 0 || u >= static_cast<int>(listaAdy.size())) {
        return {};
    }
    return listaAdy[u];
}

bool ListaAdyacencia::cargarDesdeArchivos(const string& rutaArticulos, const string& rutaEnlaces) {
    articulos.clear();
    listaAdy.clear();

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
    listaAdy.assign(n, vector<int>());

    ifstream archivoEnlaces(rutaEnlaces);
    if (!archivoEnlaces.is_open()) {
        return false;
    }

    string origenStr, destinoStr;
    while (archivoEnlaces >> origenStr >> destinoStr) {
        int u = obtenerIndice(origenStr);
        int v = obtenerIndice(destinoStr);
        if (u != -1 && v != -1) {
            listaAdy[u].push_back(v);
        }
    }
    archivoEnlaces.close();

    return true;
}