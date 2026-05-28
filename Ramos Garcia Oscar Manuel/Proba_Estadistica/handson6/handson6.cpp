#include "handson6.hpp"
#include <iostream>
#include <iomanip>
using namespace std;

CalculadoraProbabilidades::CalculadoraProbabilidades(const ConjuntoDatos& conjuntoInyectado) 
    : datos(conjuntoInyectado) {}

double CalculadoraProbabilidades::calcularSumaTotal() const {
    double suma = 0;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            suma += datos.obtenerValor(i, j);
        }
    }
    return suma;
}

double CalculadoraProbabilidades::calcularSumaFila(int fila) const {
    double suma = 0;
    for (int j = 0; j < 2; ++j) {
        suma += datos.obtenerValor(fila, j);
    }
    return suma;
}

double CalculadoraProbabilidades::calcularSumaColumna(int columna) const {
    double suma = 0;
    for (int i = 0; i < 2; ++i) {
        suma += datos.obtenerValor(i, columna);
    }
    return suma;
}

void CalculadoraProbabilidades::calcularProbabilidadConjunta() const {
    cout << "=== PROBABILIDADES CONJUNTAS: P(X = x, Y = y) ===" << endl;
    double total = calcularSumaTotal();
    
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            double p = datos.obtenerValor(i, j) / total;
            cout << "P(X=" << i << ", Y=" << j << ") = " 
                 << datos.obtenerValor(i, j) << " / " << total << " = " 
                 << fixed << setprecision(4) << p << endl;
        }
    }
    cout << endl;
}

void CalculadoraProbabilidades::calcularProbabilidadMarginal() const {
    cout << "=== PROBABILIDADES MARGINALES ===" << endl;
    double total = calcularSumaTotal();
    
    cout << "Marginales de X (Filas):" << endl;
    for (int i = 0; i < 2; ++i) {
        double sumaFila = calcularSumaFila(i);
        double pX = sumaFila / total;
        cout << "  P(X=" << i << ") = " << sumaFila << " / " << total 
             << " = " << fixed << setprecision(4) << pX << endl;
    }
    
    cout << "Marginales de Y (Columnas):" << endl;
    for (int j = 0; j < 2; ++j) {
        double sumaCol = calcularSumaColumna(j);
        double pY = sumaCol / total;
        cout << "  P(Y=" << j << ") = " << sumaCol << " / " << total 
             << " = " << fixed << setprecision(4) << pY << endl;
    }
    cout << endl;
}

void CalculadoraProbabilidades::calcularProbabilidadCondicional() const {
    cout << "=== PROBABILIDADES CONDICIONALES ===" << endl;
    
    cout << "Dado X (Condicionado a las filas):" << endl;
    for (int i = 0; i < 2; ++i) {
        double sumaFila = calcularSumaFila(i);
        for (int j = 0; j < 2; ++j) {
            double p = datos.obtenerValor(i, j) / sumaFila;
            cout << "  P(Y=" << j << " | X=" << i << ") = " 
                 << datos.obtenerValor(i, j) << " / " << sumaFila << " = " 
                 << fixed << setprecision(4) << p << endl;
        }
    }
    
    cout << "\nDado Y (Condicionado a las columnas):" << endl;
    for (int j = 0; j < 2; ++j) {
        double sumaColumna = calcularSumaColumna(j);
        for (int i = 0; i < 2; ++i) {
            double p = datos.obtenerValor(i, j) / sumaColumna;
            cout << "  P(X=" << i << " | Y=" << j << ") = " 
                 << datos.obtenerValor(i, j) << " / " << sumaColumna << " = " 
                 << fixed << setprecision(4) << p << endl;
        }
    }
    cout << endl;
}

void CalculadoraProbabilidades::mostrarTodo() const {
    calcularProbabilidadConjunta();
    calcularProbabilidadMarginal();
    calcularProbabilidadCondicional();
}