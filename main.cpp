#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "Busquedas.h"
#include "ListaAdyacencia.h"
#include "ListaArcos.h"
#include "MatrizAdyacencia.h"

using namespace std;

void imprimirCamino(const string& etiqueta, const ResultadoBusqueda& res) {
    if (!res.encontrado) {
        cout << etiqueta << ": No existe camino.\n";
        return;
    }

    cout << etiqueta << " (" << res.clics << " clics): ";
    for (int i = 0; i < static_cast<int>(res.camino.size()); i++) {
        cout << res.camino[i];
        if (i + 1 < static_cast<int>(res.camino.size())) {
            cout << " -> ";
        }
    }
    cout << "\n";
}

void ejecutarConsulta(const Grafo& grafo, const string& origen, const string& destino) {
    cout << "Origen: " << origen << "\n";
    cout << "Destino: " << destino << "\n";

    if (grafo.obtenerIndice(origen) == -1 || grafo.obtenerIndice(destino) == -1) {
        cout << "No existe camino (uno o ambos articulos no existen en el grafo).\n\n";
        return;
    }

    ResultadoBusqueda resBfs = Busquedas::bfs(grafo, origen, destino);
    ResultadoBusqueda resDfs = Busquedas::dfs(grafo, origen, destino);

    imprimirCamino("BFS", resBfs);
    imprimirCamino("DFS", resDfs);
    cout << "\n";
}

int main() {
    int opcion = -1;
    cout << "=== Wikiracing - Modo Experimental ===\n";
    cout << "0. Ningun grafo (medicion base en RAM)\n";
    cout << "1. Lista de Adyacencia\n";
    cout << "2. Lista de Arcos\n";
    cout << "3. Matriz de Adyacencia\n";
    cout << "Seleccione modo: ";
    if (!(cin >> opcion)) {
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (opcion == 0) {
        cout << "Modo sin grafo activo. Proceso en espera para medir RAM...\n";
        cout << "Presione Enter para salir...";
        string espera;
        getline(cin, espera);
        return 0;
    }

    ListaAdyacencia listaAdy;
    ListaArcos listaArcos;
    MatrizAdyacencia matrizAdy;
    const Grafo* grafoPtr = nullptr;

    if (opcion == 1) {
        if (!listaAdy.cargarDesdeArchivos("articulos.txt", "enlaces.txt")) {
            cout << "Error al cargar archivos en Lista de Adyacencia.\n";
            return 1;
        }
        grafoPtr = &listaAdy;
    } else if (opcion == 2) {
        if (!listaArcos.cargarDesdeArchivos("articulos.txt", "enlaces.txt")) {
            cout << "Error al cargar archivos en Lista de Arcos.\n";
            return 1;
        }
        grafoPtr = &listaArcos;
    } else if (opcion == 3) {
        if (!matrizAdy.cargarDesdeArchivos("articulos.txt", "enlaces.txt")) {
            cout << "Error al cargar archivos en Matriz de Adyacencia.\n";
            return 1;
        }
        grafoPtr = &matrizAdy;
    } else {
        cout << "Opcion invalida.\n";
        return 1;
    }

    cout << "Representacion cargada. Programa en espera antes de consultar...\n";

    string origen, destino;
    while (true) {
        cout << "Ingrese articulo origen (o 'salir' para terminar): ";
        if (!getline(cin, origen) || origen == "salir") {
            break;
        }
        cout << "Ingrese articulo destino: ";
        if (!getline(cin, destino)) {
            break;
        }
        cout << "\n";
        ejecutarConsulta(*grafoPtr, origen, destino);
    }

    return 0;
}