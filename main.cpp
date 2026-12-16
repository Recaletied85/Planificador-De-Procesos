#include <cstdlib>
#include <ctime>
#include "controlador/Controlador.h"

int main() {
    std::srand(static_cast<unsigned int>(std::time(0)));
    ejecutarSimulador();
    return 0;
}
