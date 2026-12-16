#include "Controlador.h"
#include "../vista/Vista.h"
#include "../vista/Graficos.h"
#include <conio.h>
#include <ctime>

void rounRobin(Simulador& simulador, int idEntrante) {
    if (simulador.cola_rr.empty()) {
        if (idEntrante != -1) {
            simulador.cola_rr.push(idEntrante);
            imprimirLista(simulador);
        }
        return;
    }

    int atenderproc = simulador.cola_rr.front();
    simulador.cola_rr.pop();
    int indice = BuscarProc(simulador.memoria, atenderproc);

    if (indice != -1) {
        Bloque& proceso = simulador.memoria[indice];
        mostrarProcesoAtendido(proceso);
        proceso.cuanto -= simulador.cuantoSistema;
        if (proceso.cuanto > 0) {
            simulador.cola_rr.push(proceso.id);
            if (idEntrante != -1) {
                simulador.cola_rr.push(idEntrante);
            }
            imprimirLista(simulador);
            imprimirMemoria(simulador.memoria);
        } else {
            proceso.cuanto = 0;
            if (idEntrante != -1) {
                simulador.cola_rr.push(idEntrante);
            }
            imprimirLista(simulador);
            mostrarProcesoDescargado(proceso);
            proceso.id = 0;
            imprimirMemoria(simulador.memoria);
            if (condensarHueco(simulador.memoria)) {
                mostrarCondensacion(simulador.memoria);
            }
        }
    }
}

bool detenerSimulador(const Simulador& simulador) {
    while (_kbhit()) {
        char tecla = static_cast<char>(_getch());
        if (tecla == 's' || tecla == 'S') {
            mostrarFinSimulador(simulador.totalCiclos);
            return true;
        }
    }
    return false;
}

void retrasarElCiclo(int milisegundos) {
    clock_t start_time = clock();
    while (clock() < start_time + milisegundos * CLOCKS_PER_SEC / 3000);
}

void ejecutarSimulador() {
    Simulador s;
    capturar(s);

    s.memoria.push_back({0, s.tamMemoria, 0, 0});
    Bloque proceso = {0, 0, 0, 0};
    randomProceso(proceso, s);

    bool salir = false;
    while (!salir) {
        s.totalCiclos++;
        mostrarInicioCiclo(s.totalCiclos);

        int idEntrante = -1;

        if (colocarProceso(s, proceso.id, proceso.tam, proceso.cuanto)) {
            Bloque entrante = proceso;
            idEntrante = entrante.id;
            mostrarProcesoEntrante(entrante);
            randomProceso(proceso, s);
            imprimirMemoria(s.memoria);
            verificarHuecos(entrante, s);
        } else {
            mostrarProcesoEnEspera(proceso.id);
        }

        rounRobin(s, idEntrante);
        dibujarMapaMemoria(s);
        retrasarElCiclo(2000);

        if (detenerSimulador(s)) {
            salir = true;
        }
        mostrarSaltoLinea();
    }
}
