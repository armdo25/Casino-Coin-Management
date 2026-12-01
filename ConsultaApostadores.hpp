/*
    Permite buscar a un apostador por su ID dentro del vector.
    Devuelve su posición si lo encuentra o -1 si el ID no existe.
*/

#ifndef CONSULTA_APOSTADORES_HPP
#define CONSULTA_APOSTADORES_HPP

#include <vector>
#include "Apostador.hpp"

int buscarPorId(vector<Apostador>& datos, int id);

#endif