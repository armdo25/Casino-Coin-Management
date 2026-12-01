/*
    Proyecto final TC1031 - Casino Coin Management.
    Carga los apostadores desde un CSV y los almacena en un vector.
    El menu permite registrar jugadores y apuestas, consultar los datos,
    ordenar por rendimiento y guardar los cambios.
*/

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Apostador.hpp"
#include "ArchivoApostadores.hpp"
#include "ConsultaApostadores.hpp"
#include "Ordenamiento.hpp"

using namespace std;

// lee un entero y revisa que no sobre algun caracter
bool leerEntero(int& numero) {
    string linea;
    if (!getline(cin, linea)) {
        return false;
    }

    stringstream entrada(linea);
    char extra;

    if (!(entrada >> numero) || (entrada >> extra)) {
        return false;
    }

    return true;
}

// lee un monto o resultado que puede tener decimales
bool leerDecimal(double& numero) {
    string linea;
    if (!getline(cin, linea)) {
        return false;
    }

    stringstream entrada(linea);
    char extra;

    if (!(entrada >> numero) || (entrada >> extra)) {
        return false;
    }

    return true;
}

// pide un ID positivo y regresa -1 si es invalido
int pedirId() {
    int id;
    cout << "ID del apostador: ";

    if (!leerEntero(id) || id <= 0) {
        cout << "Ingresa un ID entero positivo.\n";
        return -1;
    }

    return id;
}

void registrarJugador(vector<Apostador>& datos) {
    int id = pedirId();
    if (id == -1) {
        return;
    }

    if (buscarPorId(datos, id) != -1) {
        cout << "Ese ID ya esta registrado.\n";
        return;
    }

    string nombre;
    cout << "Nombre: ";
    if (!getline(cin, nombre)) {
        return;
    }

    if (nombre.find_first_not_of(" \t\r") == string::npos ||
        nombre.find(',') != string::npos) {
        cout << "Ingresa un nombre que no este en blanco ni contenga comas.\n";
        return;
    }

    datos.push_back(Apostador(id, nombre, 0, 0, 0));
    cout << "Apostador registrado. Usa la opcion 6 para guardar.\n";
}

void registrarApuesta(vector<Apostador>& datos) {
    int id = pedirId();
    if (id == -1) {
        return;
    }

    int posicion = buscarPorId(datos, id);
    if (posicion == -1) {
        cout << "No se encontro ese apostador.\n";
        return;
    }

    double monto;
    cout << "Monto apostado: ";
    if (!leerDecimal(monto) || monto <= 0) {
        cout << "Ingresa un monto mayor que cero.\n";
        return;
    }

    double resultado;
    cout << "Resultado neto (ejemplo: -20 si perdio 20): ";
    if (!leerDecimal(resultado)) {
        cout << "Ingresa un resultado numerico.\n";
        return;
    }

    if (!datos[posicion].registrarApuesta(monto, resultado)) {
        cout << "La perdida no puede superar el monto apostado.\n";
        return;
    }

    datos[posicion].mostrar();
    cout << "Apuesta registrada. Usa la opcion 6 para guardar.\n";
}

void buscarNombre(vector<Apostador>& datos) {
    string nombre;
    cout << "Nombre completo, tal como se registro: ";
    if (!getline(cin, nombre)) {
        return;
    }

    bool encontrado = false;
    for (Apostador& jugador : datos) {
        if (jugador.getNombre() == nombre) {
            jugador.mostrar();
            cout << '\n';
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "No se encontro ese nombre.\n";
    }
}

// muestra todos los jugadores o solo los de la categoria indicada
void mostrarJugadores(vector<Apostador>& datos, string categoria) {
    bool encontrado = false;

    for (Apostador& jugador : datos) {
        if (categoria.empty() || jugador.obtenerCategoria() == categoria) {
            jugador.mostrar();
            cout << '\n';
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "No hay apostadores para mostrar.\n";
    }
}

int main() {
    vector<Apostador> datos;
    int cargados = cargarApostadores("apostadores.csv", datos);

    if (cargados < 0) {
        if (cargados == -1) {
            cout << "No se pudo abrir apostadores.csv\n";
        } else if (cargados == -2) {
            cout << "El archivo esta vacio o el encabezado es incorrecto.\n";
        } else {
            cout << "Ocurrio un error durante la lectura del archivo.\n";
        }
        return 1;
    }

    cout << "Apostadores cargados: " << cargados << '\n';
    Ordenamiento ordenamiento;

    while (cin) {
        cout << "\n===== CASINO COIN =====\n";
        cout << "1. Mostrar apostadores\n";
        cout << "2. Ordenar por rendimiento\n";
        cout << "3. Mostrar apostadores comunes\n";
        cout << "4. Mostrar apostadores profesionales\n";
        cout << "5. Buscar apostador por ID\n";
        cout << "6. Guardar datos en apostadores.csv\n";
        cout << "7. Salir\n";
        cout << "8. Registrar apostador\n";
        cout << "9. Registrar apuesta\n";
        cout << "10. Buscar apostador por nombre\n";
        cout << "Opcion: ";

        int opcion;
        if (!leerEntero(opcion)) {
            if (cin) {
                cout << "Ingresa una opcion entera del 1 al 10.\n";
            }
            continue;
        }

        switch (opcion) {
            case 1:
                mostrarJugadores(datos, "");
                break;

            case 2:
                ordenamiento.ordenar(datos);
                cout << "Apostadores ordenados por rendimiento:\n";
                mostrarJugadores(datos, "");
                break;

            case 3:
                mostrarJugadores(datos, "Común");
                break;

            case 4:
                mostrarJugadores(datos, "Profesional");
                break;

            case 5: {
                int id = pedirId();
                if (id == -1) {
                    break;
                }

                int posicion = buscarPorId(datos, id);
                if (posicion == -1) {
                    cout << "No se encontró ese apostador.\n";
                } else {
                    datos[posicion].mostrar();
                }
                break;
            }

            case 6:
                if (guardarApostadores("apostadores.csv", datos)) {
                    cout << "Datos guardados en apostadores.csv\n";
                } else {
                    cout << "No se pudieron guardar los datos.\n";
                }
                break;

            case 7:
                cout << "Saliendo del programa...\n";
                return 0;

            case 8:
                registrarJugador(datos);
                break;

            case 9:
                registrarApuesta(datos);
                break;

            case 10:
                buscarNombre(datos);
                break;

            default:
                cout << "Opción no valida. Elige del 1 al 10.\n";
        }
    }

    return 0;
}