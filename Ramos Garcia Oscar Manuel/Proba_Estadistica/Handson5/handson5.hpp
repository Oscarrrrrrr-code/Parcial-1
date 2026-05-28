#ifndef HANDSON5_HPP
#define HANDSON5_HPP

#include "datasettt.hpp"

using namespace std;

class HandsOn5 {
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
    float amplitud;

  
    float media_aritmetica;
    float mediana;
    float moda;

public:
    HandsOn5();
    void calcularTodo(const Datasettt& dataset);
    void imprimirResultados() const;
};

#endif