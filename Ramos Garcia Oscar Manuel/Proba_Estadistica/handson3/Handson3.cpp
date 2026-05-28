#include "Handson3.hpp"
#include <iostream>
#include <iomanip> 

using namespace std;

TablaFrecuencias::TablaFrecuencias() {
    total_datos = 0;
    for (int i = 0; i < MAX_VALORES; ++i) {
        valores[i] = i + 1;
        frecuencia_absoluta[i] = 0;
        frecuencia_relativa[i] = 0.0f;
        porcentaje[i] = 0.0f;
    }
}

void TablaFrecuencias::calcularFrecuencias(const Dataset& dataset) {
    total_datos = dataset.getFilas() * dataset.getColumnas();
    for (int i = 0; i < dataset.getFilas(); ++i) {
        for (int j = 0; j < dataset.getColumnas(); ++j) {
            int valor_actual = dataset.getDato(i, j);
            if (valor_actual >= 1 && valor_actual <= 10) {
                frecuencia_absoluta[valor_actual - 1]++;
            }
        }
    }
    for (int i = 0; i < MAX_VALORES; ++i) {
        frecuencia_relativa[i] = (float)frecuencia_absoluta[i] / total_datos;
        porcentaje[i] = frecuencia_relativa[i] * 100.0f;
    }
}
void TablaFrecuencias::imprimirTabla() const {
    cout << "\n============================================================\n";
    cout << "                   TABLA DE FRECUENCIAS\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "Dato (X)" 
         << setw(20) << "Frec. Absoluta (f)" 
         << setw(20) << "Frec. Relativa (fr)" 
         << setw(10) << "Porcentaje (%)" << "\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < MAX_VALORES; ++i) {
        if (frecuencia_absoluta[i] > 0) {
            cout << left << setw(10) << valores[i]
                 << setw(20) << frecuencia_absoluta[i]
                 << setw(20) << fixed << setprecision(2) << frecuencia_relativa[i]
                 << setw(10) << porcentaje[i] << "%" << "\n";
        }
    }
    cout << "------------------------------------------------------------\n";
    cout << "Total de datos analizados: " << total_datos << "\n";
    cout << "============================================================\n";
}