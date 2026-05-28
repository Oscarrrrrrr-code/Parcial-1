#include <iostream>
#include "dataset.hpp"
#include "handson4.hpp"

using namespace std;

int main() {
    Dataset mi_dataset;
    mi_dataset.generarDatosAleatorios();
    
    TablaFrecuencias mi_tabla;
    mi_tabla.calcularFrecuencias(mi_dataset);
    mi_tabla.imprimirTabla();

    return 0;
}