#include "datasettt.hpp"
#include <random>

using namespace std;

Datasettt::Datasettt() {
    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            matriz[i][j] = 0;
        }
    }
}

void Datasettt::generarDatosAleatorios() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(1, 10);

    for (int i = 0; i < FILAS; ++i) {
        for (int j = 0; j < COLUMNAS; ++j) {
            matriz[i][j] = distrib(gen);
        }
    }
}

int Datasettt::getDato(int fila, int columna) const {
    return matriz[fila][columna];
}

int Datasettt::getFilas() const {
    return FILAS;
}

int Datasettt::getColumnas() const {
    return COLUMNAS;
}