#include "handson4.hpp"
#include <iostream>
#include <iomanip>
#include <cmath> 

using namespace std;

TablaFrecuencias::TablaFrecuencias() {
    total_datos = 0;
    num_clases = 0;
    
    for (int i = 0; i < MAX_CLASES; ++i) {
        limite_inferior[i] = 0.0f;
        limite_superior[i] = 0.0f;
        marca_clase[i] = 0.0f;
        frecuencia_absoluta[i] = 0;
        frecuencia_acumulada[i] = 0;
        frecuencia_relativa[i] = 0.0f;
        frecuencia_relativa_acumulada[i] = 0.0f;
        porcentaje[i] = 0.0f;
    }
}

void TablaFrecuencias::calcularFrecuencias(const Dataset& dataset) {
    total_datos = dataset.getFilas() * dataset.getColumnas();

    // Getters para obtener los datos
    float min_val = dataset.getDato(0, 0);
    float max_val = dataset.getDato(0, 0);

    for (int i = 0; i < dataset.getFilas(); ++i) {
        for (int j = 0; j < dataset.getColumnas(); ++j) {
            float val = dataset.getDato(i, j);
            if (val < min_val) min_val = val;
            if (val > max_val) max_val = val;
        }
    }

    //  Calcular número de clases (Regla de Sturges: K = 1 + 3.322 * log10(N))
    num_clases = round(1.0 + 3.322 * log10(total_datos));
    if (num_clases > MAX_CLASES) num_clases = MAX_CLASES;

    //  Calcular la amplitud del intervalo (Rango / K)
    float rango = max_val - min_val;
    float amplitud = rango / num_clases;

    //  Crear los límites y marcas de clase
    float actual_inf = min_val;
    for (int i = 0; i < num_clases; ++i) {
        limite_inferior[i] = actual_inf;
        limite_superior[i] = actual_inf + amplitud;
        marca_clase[i] = (limite_inferior[i] + limite_superior[i]) / 2.0f;
        actual_inf = limite_superior[i]; // El superior pasa a ser el inferior del siguiente
    }

    //  Contar Frecuencia Absoluta buscando en qué clase cae cada número de la matriz
    for (int i = 0; i < dataset.getFilas(); ++i) {
        for (int j = 0; j < dataset.getColumnas(); ++j) {
            float val = dataset.getDato(i, j);
            
            for (int c = 0; c < num_clases; ++c) {
                // Si es la última clase, cerramos el intervalo [Li, Ls]
                if (c == num_clases - 1) {
                    if (val >= limite_inferior[c] && val <= limite_superior[c]) {
                        frecuencia_absoluta[c]++;
                        break;
                    }
                } 
                // En los demás, el intervalo es semiabierto [Li, Ls)
                else {
                    if (val >= limite_inferior[c] && val < limite_superior[c]) {
                        frecuencia_absoluta[c]++;
                        break;
                    }
                }
            }
        }
    }

    //  Calcular acumuladas, relativas y porcentajes
    int f_acum = 0;
    float fr_acum = 0.0f;

    for (int i = 0; i < num_clases; ++i) {
        // Absoluta Acumulada
        f_acum += frecuencia_absoluta[i];
        frecuencia_acumulada[i] = f_acum;

        // Relativa
        frecuencia_relativa[i] = (float)frecuencia_absoluta[i] / total_datos;

        // Relativa Acumulada
        fr_acum += frecuencia_relativa[i];
        frecuencia_relativa_acumulada[i] = fr_acum;

        // Porcentaje
        porcentaje[i] = frecuencia_relativa[i] * 100.0f;
    }
}

void TablaFrecuencias::imprimirTabla() const {
    cout << "\n====================================================================================================\n";
    cout << "                               TABLA DE FRECUENCIAS (DATOS AGRUPADOS)                               \n";
    cout << "====================================================================================================\n";
    
    // Imprimir las columnas
    cout << left << setw(18) << "Clases [Li - Ls)" 
         << setw(15) << "Marca (xi)" 
         << setw(10) << "f" 
         << setw(10) << "F" 
         << setw(15) << "fr" 
         << setw(15) << "Fr" 
         << setw(10) << "%" << "\n";
    cout << "----------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < num_clases; ++i) {
        cout << "[" << fixed << setprecision(2) << limite_inferior[i] << " - ";
        if (i == num_clases - 1) cout << limite_superior[i] << "]   "; 
        else cout << limite_superior[i] << ")   ";

        // Imprimir el resto de los datos en la misma fila
        cout << left << setw(15) << marca_clase[i]
             << setw(10) << frecuencia_absoluta[i]
             << setw(10) << frecuencia_acumulada[i]
             << setw(15) << frecuencia_relativa[i]
             << setw(15) << frecuencia_relativa_acumulada[i]
             << setw(10) << porcentaje[i] << "\n";
    }
    
    cout << "----------------------------------------------------------------------------------------------------\n";
    cout << "Total de datos (N): " << total_datos << "\n";
    cout << "Numero de clases calculadas (Regla de Sturges): " << num_clases << "\n";
    cout << "====================================================================================================\n";
}