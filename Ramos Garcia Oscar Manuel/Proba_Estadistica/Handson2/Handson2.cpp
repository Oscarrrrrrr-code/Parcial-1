#include "Handson2.hpp"
#include <iostream>

using namespace std;

dataset::dataset(){
    for(int i=0; i<SIZE; i++){
        resultado[i][0] = x[i];
    }
    for(int i=0; i<SIZE; i++){
        resultado[i][1] = y[i];
    }
}

void dataset::mat(){
    for(int i=0; i<SIZE; i++){
        cout << endl;
        for(int j=0; j<2; j++){
            cout << resultado[i][j] << "    ";
        }
    }
    cout << endl;
}

void dataset::promedio(){
    for(int i=0; i<SIZE; i++){
        promediox += resultado[i][0]; 
    }
    promediox = promediox / SIZE; 
    for(int i=0; i<SIZE; i++){
        promedioy += resultado[i][1];
    }
    promedioy = promedioy / SIZE;
}
void dataset::operaciones(){
    for(int i=0; i<SIZE; i++){
        resultado[i][0] = resultado[i][0] - promediox; 
        resultado[i][1] = resultado[i][1] - promedioy; 
    }
    for(int i=0; i<SIZE; i++){
        cout << endl;
        for(int j=0; j<2; j++){
            cout << resultado[i][j] << "   "; 
        }
    }
    cout << endl;
}
void dataset::m(){
    double numerador = 0;
    double denominador = 0;
    for(int i=0; i<SIZE; i++){
        numerador += (resultado[i][0] * resultado[i][1]); 
        denominador += (resultado[i][0] * resultado[i][0]); 
    }
    double B_1 = numerador / denominador;
    //Beta 1 pendiente m
    //Beta 0 interseccion y-b1*x
    double B_0 = promedioy - (B_1 * promediox);
    cout << "Ecuasion de regresion" << endl;
    cout << "y^ = " << B_0 << " + " << B_1 << "x_1" << endl;
    cout << "Predicciones de ventas" << endl;
    double advertising_desconocidos[5] = {12.5, 25.0, 40.5, 60.0, 100.0}; 
    
    for(int i=0; i<5; i++){
        double x_nuevo = advertising_desconocidos[i];
        double prediccion_sales = B_0 + (B_1 * x_nuevo);
        
        cout << "Si publicidad (x) = " << x_nuevo 
             << " -> Prediccion de ventas (y) = " << prediccion_sales << endl;
    }
}