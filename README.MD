# Wikiracing — Búsqueda de Caminos en Grafos (Taller 3)

Implementación en C++11 de un motor de búsqueda de caminos entre artículos de Wikipedia (*Wikiracing*) utilizando distintos algoritmos de recorrido y representaciones de grafos bajo principios de Programación Orientada a Objetos (POO).

## Autores
* Vicente Rojas Lillo
* Emiliano Toro

## Resumen del Trabajo
El proyecto modela un grafo dirigido de **4.604 artículos** y **119.882 enlaces** a partir de `articulos.txt` y `enlaces.txt`. Mediante herencia y polimorfismo sobre la clase base abstracta `Grafo`, se implementan tres representaciones en memoria—`ListaAdyacencia`, `ListaArcos` y `MatrizAdyacencia`—y se evalúan los algoritmos **BFS** (camino mínimo en número de clics) y **DFS** (recorrido en profundidad), midiendo tiempos de carga y búsqueda en milisegundos junto con el consumo de memoria RAM.

---

## Estructura del Repositorio

```text
├── Grafo.h                 # Clase base abstracta (interfaz común del grafo)
├── ListaAdyacencia.h/.cpp  # Representación mediante listas de adyacencia
├── ListaArcos.h/.cpp       # Representación mediante lista de aristas
├── MatrizAdyacencia.h/.cpp # Representación mediante matriz V x V
├── Busquedas.h/.cpp        # Algoritmos BFS, DFS y estructura ResultadoBusqueda
├── main.cpp                # Interfaz experimental, medición de tiempos y flujo principal
├── articulos.txt           # Listado de artículos (nodos)
└── enlaces.txt             # Listado de enlaces dirigidos (aristas)
---
## Compilación y ejecucion
g++ -std=c++11 -O2 -Wall -Wextra main.cpp Busquedas.cpp ListaAdyacencia.cpp ListaArcos.cpp MatrizAdyacencia.cpp -o wikiracing

./wikiracing
