#include <iostream>
#ifndef HANDSON2_HPP
#define HANDSON2_HPP
#define SIZE 5 

using namespace std;

class dataset{
    double x[SIZE]{1, 2, 3, 4, 5}; 
    double y[SIZE]{2, 4, 6, 8, 10}; 
    
public:
    double promediox = 0;
    double promedioy = 0;
    double resultado[SIZE][2];

    dataset();
    void mat();
    void promedio();
    void operaciones();
    void m(); 
};
#endif