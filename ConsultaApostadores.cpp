#include "ConsultaApostadores.hpp"

int buscarPorId(vector<Apostador>& datos, int id) {
    for (int i = 0; i < (int) datos.size(); i++) {
        if (datos[i].getId() == id) {
            return i;
        }
    }
    return -1;
}
