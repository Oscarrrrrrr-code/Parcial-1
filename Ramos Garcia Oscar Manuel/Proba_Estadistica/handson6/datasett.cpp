#include "datasett.hpp"

ConjuntoDatos::ConjuntoDatos() {
    matriz[0][0] = 7.0;
    matriz[0][1] = 3.0;
    matriz[1][0] = 2.0;
    matriz[1][1] = 6.0;
}

double ConjuntoDatos::obtenerValor(int fila, int columna) const {
    return matriz[fila][columna];
}