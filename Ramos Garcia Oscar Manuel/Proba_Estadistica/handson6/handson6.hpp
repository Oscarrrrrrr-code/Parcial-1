#ifndef HANDSON6_HPP
#define HANDSON6_HPP

#include "datasett.hpp"

class CalculadoraProbabilidades {
private:
    const ConjuntoDatos& datos; 
    double calcularSumaTotal() const;
    double calcularSumaFila(int fila) const;
    double calcularSumaColumna(int columna) const;

public:
    CalculadoraProbabilidades(const ConjuntoDatos& conjuntoInyectado);
    
    void calcularProbabilidadConjunta() const;
    void calcularProbabilidadMarginal() const;
    void calcularProbabilidadCondicional() const;
    void mostrarTodo() const;
};

#endif