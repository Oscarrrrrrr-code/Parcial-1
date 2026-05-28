#ifndef DATASETTT_HPP
#define DATASETTT_HPP

using namespace std;

class Datasettt {
private:
    static const int FILAS = 6;
    static const int COLUMNAS = 6;
    int matriz[FILAS][COLUMNAS];

public:
    Datasettt();
    void generarDatosAleatorios();
    int getDato(int fila, int columna) const;
    int getFilas() const;
    int getColumnas() const;
};

#endif