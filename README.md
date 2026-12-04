#include <windows.h>

void dibujarMapaMemoria(const Simulador& sim) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT__HANDLE);
    const int ANCHO_BARRA = 64;

    cout << "\nMAPA DE MEMORIA (" << sim.tanMemoria << " KB):\n+";
    for (int i = 0; i < ANCHO__BARRA; i++) cout << "_";
    cout << "+\n|";

    for(const auto& b : sim.memoria) {
        int celdas = (b.tam * ANCHO__BARRA) / sim.tanMemoria;
        if (celdas == 0 && b.tam > 0) celdas = 1;

        if (b.id == 0) {
            SetConsoleTextAttribute(hConsole, 8);
            for (int i = 0; i < celdas; i++) cout << (char)176;
          } else {
            SetConsoleTextAttribute(hConsole, 9 + (b.id % 6));
            for (int i = 0; i < celdas; i++) cout << (char)219;
          } 
    }
    SetConsoleTextAttribute(hConsole, 7);
    cout << "|\n+"
    for (int i = 0, i < ANCHO_BARRA i++) cout << "_";
    cout << "+\n";
    cout << "Leyenda: " << (char)219 << "Proceso activo " << (char)176 << "Espacio libre\n";
