#ifndef HANDSON4_HPP
#define HANDSON4_HPP

#include "dataset.hpp"

using namespace std; 

class TablaFrecuencias {
private:
    static const int MAX_CLASES = 20; 
    
    float limite_inferior[MAX_CLASES];
    float limite_superior[MAX_CLASES];
    float marca_clase[MAX_CLASES];
    int frecuencia_absoluta[MAX_CLASES];
    int frecuencia_acumulada[MAX_CLASES];
    float frecuencia_relativa[MAX_CLASES];
    float frecuencia_relativa_acumulada[MAX_CLASES];
    float porcentaje[MAX_CLASES];
    
    int total_datos;
    int num_clases;

public:
    TablaFrecuencias();

    void calcularFrecuencias(const Dataset& dataset);
    void imprimirTabla() const;
};

#endif