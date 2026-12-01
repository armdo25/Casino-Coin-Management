/*
    La clase Ordenamiento contiene el algoritmo MergeSort y permite
    ordenar el vector de apostadores de mayor a menor por rendimiento.
*/

#ifndef ORDENAMIENTO_HPP
#define ORDENAMIENTO_HPP

#include <vector>
#include "Apostador.hpp"

using namespace std;

class Ordenamiento {
private:
    void merge(vector<Apostador>&, int, int, int);
    void mergeSort(vector<Apostador>&, int, int);

public:
    void ordenar(vector<Apostador>&);
};

#endif
