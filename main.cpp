#include <cstdlib>
#include <ctime>
#include "controlador/Controlador.h"

#ifndef COMPILACION_SEPARADA
#include "modelo/Modelo.cpp"
#include "vista/Vista.cpp"
#include "vista/Graficos.cpp"
#include "controlador/Controlador.cpp"
#endif

int main() {
    std::srand(static_cast<unsigned int>(std::time(0)));
    ejecutarSimulador();
    return 0;
}
