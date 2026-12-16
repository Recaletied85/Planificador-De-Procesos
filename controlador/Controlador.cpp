#include "Controlador.h"
#include "../vista/Vista.h"
#include "../vista/Graficos.h"
#include <conio.h>
#include <ctime>

void rounRobin(Simulador& simulador, int idEntrante, ResumenCiclo& resumen) {
    if (simulador.cola_rr.empty()) {
        if (idEntrante != -1) {
            simulador.cola_rr.push(idEntrante);
        }
        return;
    }

    int atenderproc = simulador.cola_rr.front();
    simulador.cola_rr.pop();
    int indice = BuscarProc(simulador.memoria, atenderproc);

    if (indice != -1) {
        Bloque& proceso = simulador.memoria[indice];
        resumen.huboAtendido = true;
        proceso.cuanto -= simulador.cuantoSistema;

        if (proceso.cuanto > 0) {
            resumen.procesoAtendido = proceso;
            resumen.fueDescargado = false;
            simulador.cola_rr.push(proceso.id);
            if (idEntrante != -1) {
                simulador.cola_rr.push(idEntrante);
            }
        } else {
            proceso.cuanto = 0;
            resumen.procesoAtendido = proceso;
            resumen.fueDescargado = true;
            if (idEntrante != -1) {
                simulador.cola_rr.push(idEntrante);
            }
            proceso.id = 0;
            resumen.huboCondensacion = condensarHueco(simulador.memoria);
        }
    }
}

bool detenerSimulador(const Simulador& simulador) {
    while (_kbhit()) {
        char tecla = static_cast<char>(_getch());
        if (tecla == 's' || tecla == 'S') {
            restaurarConsola();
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
    inicializarConsola();

    Simulador s;
    capturar(s);
    prepararPantallaSimulacion();

    s.memoria.push_back({0, s.tamMemoria, 0, 0});
    Bloque proceso = {0, 0, 0, 0};
    randomProceso(proceso, s);

    bool salir = false;
    while (!salir) {
        s.totalCiclos++;
        ResumenCiclo resumen;
        int idEntrante = -1;

        if (colocarProceso(s, proceso.id, proceso.tam, proceso.cuanto)) {
            resumen.entroProceso = true;
            resumen.procesoEntrante = proceso;
            idEntrante = proceso.id;
            randomProceso(proceso, s);
        } else {
            resumen.entroProceso = false;
            resumen.procesoEspera = proceso;
        }

        rounRobin(s, idEntrante, resumen);
        renderizarVistaMinimalista(s, resumen);
        retrasarElCiclo(2000);

        if (detenerSimulador(s)) {
            salir = true;
        }
    }
}
