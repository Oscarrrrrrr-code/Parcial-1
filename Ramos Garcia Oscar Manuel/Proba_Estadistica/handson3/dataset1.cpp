#include "dataset1.hpp"
#include <random>
using namespace std;
Dataset::Dataset() {
    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            matriz[i][j] = 0;
        }
    }
}

void Dataset::generarDatosAleatorios() {
   random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(1, 10);
    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            matriz[i][j] = distrib(gen);
        }
    }
}

int Dataset::getDato(int fila, int columna) const {
    return matriz[fila][columna];
}

int Dataset::getFilas() const {
    return FILAS;
}

int Dataset::getColumnas() const {
    return COLUMNAS;
}