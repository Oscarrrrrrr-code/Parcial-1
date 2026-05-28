#ifndef DATASET1_HPP
#define DATASET1_HPP
using namespace std;
class Dataset {
private:
    static const int FILAS = 5;
    static const int COLUMNAS = 5;
    int matriz[FILAS][COLUMNAS];

public:
    Dataset();
    void generarDatosAleatorios();
    int getDato(int fila, int columna) const;
    int getFilas() const;
    int getColumnas() const;
};

#endif