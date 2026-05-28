#include "Handson2.hpp"
#include <iostream>

using namespace std;

int main(){
    dataset a;
    
    cout << "x    y" << endl;
    a.mat();
    
    a.promedio();
    
    cout << "\nx^   y^" << endl;
    a.operaciones();
    a.m(); 
    
    return 0;
}