#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <iostream>
#include <queue>
#include "Graficos.h"

using namespace std;

void dibujarMapaMemoria(const Simulador& sim) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    const int ANCHO_BARRA = 64;

    cout << "\nMAPA DE MEMORIA (" << sim.tamMemoria << " KB):\n+";
    for (int i = 0; i < ANCHO_BARRA; i++) cout << "-";
    cout << "+\n|";

    int celdasImpresas = 0;
    char ultimoChar = (char)176;
    WORD ultimoColor = 8;

    for (const auto& b : sim.memoria) {
        if (b.tam <= 0 || celdasImpresas >= ANCHO_BARRA) continue;

        int celdas = (b.tam * ANCHO_BARRA) / sim.tamMemoria;
        if (celdas == 0) celdas = 1;

        if (celdasImpresas + celdas > ANCHO_BARRA) {
            celdas = ANCHO_BARRA - celdasImpresas;
        }

        if (b.id == 0) {
            ultimoColor = 8; // Gris oscuro (Hueco)
            ultimoChar = (char)176;
        } else {
            ultimoColor = 9 + (b.id % 6); // Colores variados por ID
            ultimoChar = (char)219;
        }

        SetConsoleTextAttribute(hConsole, ultimoColor);
        for (int i = 0; i < celdas; i++) cout << ultimoChar;
        celdasImpresas += celdas;
    }

    // Relleno si el redondeo entero dejo menos de 64 celdas
    if (celdasImpresas < ANCHO_BARRA) {
        SetConsoleTextAttribute(hConsole, ultimoColor);
        for (int i = celdasImpresas; i < ANCHO_BARRA; i++) cout << ultimoChar;
    }

    SetConsoleTextAttribute(hConsole, 7); // Restaurar blanco
    cout << "|\n+";
    for (int i = 0; i < ANCHO_BARRA; i++) cout << "-";
    cout << "+\n";
    cout << "Leyenda: " << (char)219 << " Proceso activo   " << (char)176 << " Espacio libre\n";
}

void dibujarEstadisticasUso(const Simulador& sim) {
    int memoriaUsada = 0;
    int cantidadHuecos = 0;

    for (const auto& b : sim.memoria) {
        if (b.id != 0) memoriaUsada += b.tam;
        else if (b.tam > 0) cantidadHuecos++;
    }

    int porcentajeUso = (memoriaUsada * 100) / sim.tamMemoria;
    int bloquesLlenos = porcentajeUso / 2; // Escala de 50 caracteres

    cout << "\nESTADO DE RAM: [";
    for (int i = 0; i < 50; i++) {
        if (i < bloquesLlenos) cout << "#";
        else cout << ".";
    }
    cout << "] " << porcentajeUso << "% (" << memoriaUsada << "/" << sim.tamMemoria << " KB)\n";
    cout << "FRAGMENTACION: " << cantidadHuecos << " hueco(s) libre(s)\n";
}

void dibujarColaRR(const Simulador& sim) {
    cout << "\nFLUJO ROUND ROBIN:\n";
    if (sim.cola_rr.empty()) {
        cout << "  [ CPU: INACTIVA ] <--- (Cola vacia)\n";
        return;
    }

    queue<int> copia = sim.cola_rr;
    int frente = copia.front();
    copia.pop();

    cout << "  [ SIGUIENTE EN CPU: P" << frente << " ] <--- ";
    while (!copia.empty()) {
        cout << "[P" << copia.front() << "]";
        copia.pop();
        if (!copia.empty()) cout << " <- ";
    }
    cout << "\n";
}
