#include "Busquedas.h"
#include <algorithm>
#include <queue>
#include <stack>

ResultadoBusqueda Busquedas::reconstruirCamino(const Grafo& grafo, int inicio, int meta, const vector<int>& predecesor) {
    ResultadoBusqueda resultado;
    resultado.encontrado = false;
    resultado.clics = 0;

    vector<string> caminoInvertido;
    int actual = meta;
    while (actual != -1) {
        caminoInvertido.push_back(grafo.obtenerArticulo(actual));
        if (actual == inicio) {
            break;
        }
        actual = predecesor[actual];
    }

    if (caminoInvertido.empty() || caminoInvertido.back() != grafo.obtenerArticulo(inicio)) {
        return resultado;
    }

    reverse(caminoInvertido.begin(), caminoInvertido.end());
    resultado.encontrado = true;
    resultado.camino = caminoInvertido;
    resultado.clics = static_cast<int>(resultado.camino.size()) - 1;
    return resultado;
}

ResultadoBusqueda Busquedas::bfs(const Grafo& grafo, const string& origen, const string& destino) {
    ResultadoBusqueda resultado;
    resultado.encontrado = false;
    resultado.clics = 0;

    int inicio = grafo.obtenerIndice(origen);
    int meta = grafo.obtenerIndice(destino);

    if (inicio == -1 || meta == -1) {
        return resultado;
    }

    if (inicio == meta) {
        resultado.encontrado = true;
        resultado.clics = 0;
        resultado.camino.push_back(grafo.obtenerArticulo(inicio));
        return resultado;
    }

    int n = grafo.cantidadVertices();
    vector<bool> visitado(n, false);
    vector<int> predecesor(n, -1);
    queue<int> cola;

    visitado[inicio] = true;
    cola.push(inicio);

    bool llegoAMeta = false;

    while (!cola.empty() && !llegoAMeta) {
        int actual = cola.front();
        cola.pop();

        vector<int> vecinos = grafo.obtenerVecinos(actual);
        for (int i = 0; i < static_cast<int>(vecinos.size()); i++) {
            int siguiente = vecinos[i];
            if (!visitado[siguiente]) {
                visitado[siguiente] = true;
                predecesor[siguiente] = actual;
                cola.push(siguiente);

                if (siguiente == meta) {
                    llegoAMeta = true;
                    break;
                }
            }
        }
    }

    if (!llegoAMeta) {
        return resultado;
    }

    return reconstruirCamino(grafo, inicio, meta, predecesor);
}

ResultadoBusqueda Busquedas::dfs(const Grafo& grafo, const string& origen, const string& destino) {
    ResultadoBusqueda resultado;
    resultado.encontrado = false;
    resultado.clics = 0;

    int inicio = grafo.obtenerIndice(origen);
    int meta = grafo.obtenerIndice(destino);

    if (inicio == -1 || meta == -1) {
        return resultado;
    }

    if (inicio == meta) {
        resultado.encontrado = true;
        resultado.clics = 0;
        resultado.camino.push_back(grafo.obtenerArticulo(inicio));
        return resultado;
    }

    int n = grafo.cantidadVertices();
    vector<bool> visitado(n, false);
    vector<int> predecesor(n, -1);
    stack<int> pila;

    visitado[inicio] = true;
    pila.push(inicio);

    bool llegoAMeta = false;

    while (!pila.empty() && !llegoAMeta) {
        int actual = pila.top();
        pila.pop();

        if (actual == meta) {
            llegoAMeta = true;
            break;
        }

        vector<int> vecinos = grafo.obtenerVecinos(actual);
        for (int i = static_cast<int>(vecinos.size()) - 1; i >= 0; i--) {
            int siguiente = vecinos[i];
            if (!visitado[siguiente]) {
                visitado[siguiente] = true;
                predecesor[siguiente] = actual;
                pila.push(siguiente);
            }
        }
    }

    if (!llegoAMeta) {
        return resultado;
    }

    return reconstruirCamino(grafo, inicio, meta, predecesor);
}