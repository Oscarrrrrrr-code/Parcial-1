#ifndef DATASETT_HPP
#define DATASETT_HPP

class ConjuntoDatos {
private:
    double matriz[2][2]; 

public:
    ConjuntoDatos();
    double obtenerValor(int fila, int columna) const;
};

#endif