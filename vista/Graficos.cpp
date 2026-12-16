#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#include <iostream>
#include <queue>
#include <string>
#include "Graficos.h"

namespace {
    bool g_vtActivo = false;

    void limpiarVentanaWin32() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;

        SHORT ancho = csbi.dwSize.X;
        SHORT altoVentana = static_cast<SHORT>(csbi.srWindow.Bottom - csbi.srWindow.Top + 1);
        if (ancho <= 0 || altoVentana <= 0) return;

        DWORD celdas = static_cast<DWORD>(ancho) * static_cast<DWORD>(altoVentana);
        COORD origen = {0, 0};
        DWORD escritos = 0;
        FillConsoleOutputCharacterA(hOut, ' ', celdas, origen, &escritos);
        FillConsoleOutputAttribute(hOut, 7, celdas, origen, &escritos);
        SetConsoleCursorPosition(hOut, origen);
    }
}

void inicializarConsola() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (GetConsoleMode(hOut, &modo)) {
        if (SetConsoleMode(hOut, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            g_vtActivo = true;
        }
    }
}

void establecerColorConsola(int color) {
    std::cout << std::flush;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hOut, static_cast<WORD>(color));
}

void prepararPantallaSimulacion() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    if (GetConsoleCursorInfo(hOut, &cci)) {
        cci.bVisible = FALSE;
        SetConsoleCursorInfo(hOut, &cci);
    }

    if (g_vtActivo) {
        std::cout << "\x1b[2J\x1b[H\x1b[?25l" << std::flush;
    } else {
        limpiarVentanaWin32();
    }
}

void iniciarFrameMinimalista() {
    if (g_vtActivo) {
        std::cout << "\x1b[H";
    } else {
        limpiarVentanaWin32();
    }
}

void finLineaMinimalista() {
    if (g_vtActivo) {
        std::cout << "\x1b[K";
    }
    std::cout << "\n";
}

void finalizarFrameMinimalista() {
    if (g_vtActivo) {
        std::cout << "\x1b[J";
    }
    std::cout << std::flush;
}

void restaurarConsola() {
    establecerColorConsola(7);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    if (GetConsoleCursorInfo(hOut, &cci)) {
        cci.bVisible = TRUE;
        SetConsoleCursorInfo(hOut, &cci);
    }
    if (g_vtActivo) {
        std::cout << "\x1b[?25h" << std::flush;
    }
}

void iniciarLineaCaja() {
    establecerColorConsola(8);
    std::cout << " | ";
    establecerColorConsola(7);
}

void imprimirEnCaja(const std::string& texto, int color, int& usados, int anchoMax) {
    int disponible = anchoMax - usados;
    if (disponible <= 0 || texto.empty()) return;

    establecerColorConsola(color);
    if (static_cast<int>(texto.size()) <= disponible) {
        std::cout << texto;
        usados += static_cast<int>(texto.size());
    } else {
        std::cout << texto.substr(0, static_cast<size_t>(disponible));
        usados = anchoMax;
    }
}

void cerrarLineaCaja(int usados, int anchoMax) {
    establecerColorConsola(7);
    for (int i = usados; i < anchoMax; i++) {
        std::cout << " ";
    }
    establecerColorConsola(8);
    std::cout << " |";
    establecerColorConsola(7);
    finLineaMinimalista();
}

void lineaVaciaCaja(int anchoMax) {
    iniciarLineaCaja();
    cerrarLineaCaja(0, anchoMax);
}

void lineaBordeCaja(int anchoMax) {
    establecerColorConsola(8);
    std::cout << " | ";
    for (int i = 0; i < anchoMax; i++) {
        std::cout << "-";
    }
    std::cout << " |";
    establecerColorConsola(7);
    finLineaMinimalista();
}

void dibujarEstadisticasUso(const Simulador& sim) {
    int memoriaUsada = 0;
    int cantidadHuecos = 0;

    for (const auto& b : sim.memoria) {
        if (b.id != 0) {
            memoriaUsada += b.tam;
        } else if (b.tam > 0) {
            cantidadHuecos++;
        }
    }

    int porcentajeUso = (sim.tamMemoria > 0) ? (memoriaUsada * 100) / sim.tamMemoria : 0;

    int usados = 0;
    iniciarLineaCaja();
    imprimirEnCaja("RAM: ", 7, usados);
    imprimirEnCaja(std::to_string(memoriaUsada) + " / " + std::to_string(sim.tamMemoria) + " KB (" + std::to_string(porcentajeUso) + "%)", 11, usados);
    imprimirEnCaja("  |  ", 8, usados);
    imprimirEnCaja("Fragmentacion: ", 7, usados);
    imprimirEnCaja(std::to_string(cantidadHuecos) + (cantidadHuecos == 1 ? " hueco libre" : " huecos libres"), 11, usados);
    imprimirEnCaja("  |  ", 8, usados);
    imprimirEnCaja("Quantum: ", 7, usados);
    imprimirEnCaja(std::to_string(sim.cuantoSistema), 11, usados);
    cerrarLineaCaja(usados);
}

void dibujarMapaMemoria(const Simulador& sim) {
    const int paleta[] = {9, 10, 13, 11, 14, 12}; // Azul, Verde, Magenta, Cian, Amarillo, Rojo

    lineaVaciaCaja();
    iniciarLineaCaja();
    int usados = 0;

    for (const auto& b : sim.memoria) {
        if (b.tam <= 0) continue;

        int porcentajeBloque = (sim.tamMemoria > 0) ? (b.tam * 100) / sim.tamMemoria : 0;
        int relleno = 3;
        if (porcentajeBloque >= 60) relleno = 5;
        else if (porcentajeBloque >= 25) relleno = 4;

        std::string puntos(static_cast<size_t>(relleno), ':');
        std::string etiqueta;
        if (b.id == 0) {
            etiqueta = "[" + puntos + " Libre (" + std::to_string(b.tam) + "K) " + puntos + "]";
        } else {
            etiqueta = "[" + puntos + " P" + std::to_string(b.id) + " (" + std::to_string(b.tam) + "K) " + puntos + "]";
        }

        int anchoBloque = static_cast<int>(etiqueta.size());
        int sep = (usados > 0) ? 2 : 0;

        if (usados > 0 && (usados + sep + anchoBloque) > ANCHO_CAJA) {
            cerrarLineaCaja(usados);
            iniciarLineaCaja();
            usados = 0;
            sep = 0;
        }

        if (sep > 0) {
            imprimirEnCaja("  ", 7, usados);
        }

        int colorBloque = (b.id == 0) ? 8 : paleta[(b.id - 1) % 6];
        imprimirEnCaja(etiqueta, colorBloque, usados);
    }

    cerrarLineaCaja(usados);
    lineaVaciaCaja();
}

void dibujarColaRR(const Simulador& sim) {
    int usados = 0;
    iniciarLineaCaja();
    imprimirEnCaja("-> ", 11, usados);
    imprimirEnCaja("Cola RR    : ", 7, usados);

    if (sim.cola_rr.empty()) {
        imprimirEnCaja("(Cola vacia)", 8, usados);
    } else {
        std::queue<int> copia = sim.cola_rr;
        int mostrados = 0;
        const int MAX_MOSTRAR = 9;

        while (!copia.empty() && mostrados < MAX_MOSTRAR) {
            imprimirEnCaja("P" + std::to_string(copia.front()), 15, usados);
            copia.pop();
            mostrados++;
            if (!copia.empty() && mostrados < MAX_MOSTRAR) {
                imprimirEnCaja(" -> ", 8, usados);
            }
        }
        if (!copia.empty()) {
            imprimirEnCaja(" -> ... (+" + std::to_string(copia.size()) + ")", 8, usados);
        }
    }

    cerrarLineaCaja(usados);
}
