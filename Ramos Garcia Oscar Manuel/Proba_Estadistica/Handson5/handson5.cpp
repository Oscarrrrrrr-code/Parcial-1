#include "handson5.hpp"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

HandsOn5::HandsOn5() {
    total_datos = 0;
    num_clases = 0;
    amplitud = 0.0f;
    media_aritmetica = 0.0f;
    mediana = 0.0f;
    moda = 0.0f;
    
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

void HandsOn5::calcularTodo(const Datasettt& dataset) {
    total_datos = dataset.getFilas() * dataset.getColumnas();

   
    float min_val = dataset.getDato(0, 0);
    float max_val = dataset.getDato(0, 0);

    for (int i = 0; i < dataset.getFilas(); ++i) {
        for (int j = 0; j < dataset.getColumnas(); ++j) {
            float val = dataset.getDato(i, j);
            if (val < min_val) min_val = val;
            if (val > max_val) max_val = val;
        }
    }


    num_clases = round(1.0 + 3.322 * log10(total_datos));
    if (num_clases > MAX_CLASES) num_clases = MAX_CLASES;

   
    float rango = max_val - min_val;
    if (rango == 0) rango = 1.0f; 
    amplitud = rango / num_clases;

   
    float actual_inf = min_val;
    for (int i = 0; i < num_clases; ++i) {
        limite_inferior[i] = actual_inf;
        limite_superior[i] = actual_inf + amplitud;
        marca_clase[i] = (limite_inferior[i] + limite_superior[i]) / 2.0f;
        actual_inf = limite_superior[i];
    }

   
    for (int i = 0; i < dataset.getFilas(); ++i) {
        for (int j = 0; j < dataset.getColumnas(); ++j) {
            float val = dataset.getDato(i, j);
            for (int c = 0; c < num_clases; ++c) {
                if (c == num_clases - 1) {
                    if (val >= limite_inferior[c] && val <= limite_superior[c]) {
                        frecuencia_absoluta[c]++;
                        break;
                    }
                } else {
                    if (val >= limite_inferior[c] && val < limite_superior[c]) {
                        frecuencia_absoluta[c]++;
                        break;
                    }
                }
            }
        }
    }

    
    int f_acum = 0;
    float fr_acum = 0.0f;
    float suma_f_xi = 0.0f;

    for (int i = 0; i < num_clases; ++i) {
        f_acum += frecuencia_absoluta[i];
        frecuencia_acumulada[i] = f_acum;

        frecuencia_relativa[i] = (float)frecuencia_absoluta[i] / total_datos;
        fr_acum += frecuencia_relativa[i];
        frecuencia_relativa_acumulada[i] = fr_acum;

        porcentaje[i] = frecuencia_relativa[i] * 100.0f;

       
        suma_f_xi += (frecuencia_absoluta[i] * marca_clase[i]);
    }

    media_aritmetica = suma_f_xi / total_datos;

    float mitad = total_datos / 2.0f;
    int clase_mediana = 0;
    for (int i = 0; i < num_clases; ++i) {
        if (frecuencia_acumulada[i] >= mitad) {
            clase_mediana = i;
            break;
        }
    }

    int F_anterior = (clase_mediana == 0) ? 0 : frecuencia_acumulada[clase_mediana - 1];
    int f_mediana = frecuencia_absoluta[clase_mediana];
    
    if (f_mediana != 0) {
        mediana = limite_inferior[clase_mediana] + ((mitad - F_anterior) / f_mediana) * amplitud;
    } else {
        mediana = marca_clase[clase_mediana];
    }

   
    int clase_moda = 0;
    int max_frecuencia = frecuencia_absoluta[0];
    for (int i = 1; i < num_clases; ++i) {
        if (frecuencia_absoluta[i] > max_frecuencia) {
            max_frecuencia = frecuencia_absoluta[i];
            clase_moda = i;
        }
    }

    int f_actual = frecuencia_absoluta[clase_moda];
    int f_anterior_moda = (clase_moda == 0) ? 0 : frecuencia_absoluta[clase_moda - 1];
    int f_siguiente = (clase_moda == num_clases - 1) ? 0 : frecuencia_absoluta[clase_moda + 1];

    float d1 = f_actual - f_anterior_moda;
    float d2 = f_actual - f_siguiente;

    if ((d1 + d2) != 0) {
        moda = limite_inferior[clase_moda] + (d1 / (d1 + d2)) * amplitud;
    } else {
        moda = marca_clase[clase_moda];
    }
}

void HandsOn5::imprimirResultados() const {
    cout << "\n====================================================================================================\n";
    cout << "                               TABLA DE FRECUENCIAS Y CALCULOS CENTRALES                             \n";
    cout << "====================================================================================================\n";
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

        cout << left << setw(15) << marca_clase[i]
             << setw(10) << frecuencia_absoluta[i]
             << setw(10) << frecuencia_acumulada[i]
             << setw(15) << frecuencia_relativa[i]
             << setw(15) << frecuencia_relativa_acumulada[i]
             << setw(10) << porcentaje[i] << "\n";
    }
    
    cout << "----------------------------------------------------------------------------------------------------\n";
    cout << "Total de datos (N): " << total_datos << "   |   Clases calculadas (Sturges): " << num_clases << "\n";
    cout << "====================================================================================================\n";
    cout << "                             MEDIDAS DE TENDENCIA CENTRAL (DATOS AGRUPADOS)                          \n";
    cout << "====================================================================================================\n";
    cout << " -> Media Aritmetica (Promedio): " << fixed << setprecision(4) << media_aritmetica << "\n";
    cout << " -> Mediana Agrupada:            " << fixed << setprecision(4) << mediana << "\n";
    cout << " -> Moda Agrupada:               " << fixed << setprecision(4) << moda << "\n";
    cout << "====================================================================================================\n\n";
}