#ifndef HANDSON3_HPP
#define HANDSON3_HPP
#include "dataset1.hpp"

using namespace std; 

class TablaFrecuencias {
private:
    static const int MAX_VALORES = 10;
    int valores[MAX_VALORES];
    int frecuencia_absoluta[MAX_VALORES];
    float frecuencia_relativa[MAX_VALORES];
    float porcentaje[MAX_VALORES];
    
    int total_datos;

public:
    TablaFrecuencias();
    void calcularFrecuencias(const Dataset& dataset);
    void imprimirTabla() const;
};


#endif