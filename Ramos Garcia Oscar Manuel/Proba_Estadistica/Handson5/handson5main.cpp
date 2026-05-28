#include <iostream>
#include "datasettt.hpp"
#include "handson5.hpp"

using namespace std;

int main() {
   
    Datasettt mi_dataset;
    mi_dataset.generarDatosAleatorios();
    
    
    cout << "========================================" << endl;
    cout << "       MATRIZ DE DATOS GENERADOS        " << endl;
    cout << "========================================" << endl;
    for (int i = 0; i < mi_dataset.getFilas(); ++i) {
        for (int j = 0; j < mi_dataset.getColumnas(); ++j) {
            cout << mi_dataset.getDato(i, j) << "\t";
        }
        cout << endl;
    }
    cout << "========================================" << endl;

  
    HandsOn5 ejecutor;
    
    ejecutor.calcularTodo(mi_dataset);
    
    ejecutor.imprimirResultados();

    return 0;
}