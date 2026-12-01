/*
   Este archivo declara las funciones para cargar y guardar
   los apostadores en un archivo CSV.
   Durante la lectura se validan los datos y los IDs repetidos.
*/

#ifndef ARCHIVO_APOSTADORES_HPP
#define ARCHIVO_APOSTADORES_HPP

#include <string>
#include <vector>
#include "Apostador.hpp"

int cargarApostadores(std::string nombreArchivo, std::vector<Apostador>& datos);
bool guardarApostadores(std::string nombreArchivo, std::vector<Apostador>& datos);

#endif