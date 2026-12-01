/*
   Este archivo declara las funciones para cargar y guardar
   los apostadores en un archivo CSV.
   Durante la lectura se validan los datos y los IDs repetidos.
*/

#ifndef ARCHIVO_APOSTADORES_HPP
#define ARCHIVO_APOSTADORES_HPP

#include <string>
#include <vector>
#include "ListaApostadores.hpp"

// Regresa la cantidad de registros cargados.
// -1: no se pudo abrir el archivo.
// -2: archivo vacio o encabezado incorrecto.
// -3: error durante la lectura.

int cargarApostadores(string nombreArchivo, vector<Apostador>& datos);
bool guardarApostadores(string nombreArchivo, vector<Apostador>& datos);

#endif
