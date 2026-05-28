#include "datasett.hpp"
#include "handson6.hpp"
#include <iostream>

using namespace std;

int main() {
    cout << "=========================================================" << endl;
    cout << "                CALCULADORA ESTADISTICA          " << endl;
    cout << "=========================================================\n" << endl;

    ConjuntoDatos misDatos;
    CalculadoraProbabilidades calculadora(misDatos);
    calculadora.mostrarTodo();

    return 0;
}