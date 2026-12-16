#include "Vista.h"
#include "Graficos.h"
#include <iostream>
#include <limits>
#include <queue>
#include <string>

using namespace std;

void capturar(Simulador& simulador) {
    cout << "\n";
    establecerColorConsola(15);
    cout << "  SIMULADOR DE MEMORIA Y ROUND ROBIN\n";

    establecerColorConsola(8);
    cout << "  ";
    for (int i = 0; i < 76; i++) cout << "-";
    cout << "\n\n";
    establecerColorConsola(7);

    int opcionMemoria;
    do {
        cout << "  1. Seleccione tamano fijo de memoria (1 = 1MB, 4 = 4MB, 8 = 8MB): ";
        cin >> opcionMemoria;
    } while (opcionMemoria != 1 && opcionMemoria != 4 && opcionMemoria != 8);
    simulador.tamMemoria = opcionMemoria * 1024;

    do {
        cout << "  2. Seleccione Algoritmo (1 = Primer Ajuste, 2 = Mejor Ajuste): ";
        cin >> simulador.algoritmo;
    } while (simulador.algoritmo != 1 && simulador.algoritmo != 2);

    do {
        cout << "  3. Cuanto del sistema: ";
        cin >> simulador.cuantoSistema;
    } while (simulador.cuantoSistema <= 0);

    do {
        cout << "  4. Tamano maximo de memoria por proceso en KB (32 - " << simulador.tamMemoria << "): ";
        cin >> simulador.tamMaxProceso;
    } while (simulador.tamMaxProceso < simulador.particionMin || simulador.tamMaxProceso > simulador.tamMemoria);

    do {
        cout << "  5. Tamano maximo del cuanto por proceso: ";
        cin >> simulador.cuantoMaxProceso;
    } while (simulador.cuantoMaxProceso <= 0);

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpiar buffer
}

void renderizarVistaMinimalista(const Simulador& simulador, const ResumenCiclo& resumen) {
    iniciarFrameMinimalista();
    finLineaMinimalista();

    // Encabezado superior tipo pestana:   |   CICLO #36   |   Primer Ajuste   |
    establecerColorConsola(8);
    cout << "   |   ";
    establecerColorConsola(15);
    cout << "CICLO #" << simulador.totalCiclos;
    establecerColorConsola(8);
    cout << "   |   ";
    establecerColorConsola(7);
    cout << (simulador.algoritmo == 1 ? "Primer Ajuste" : "Mejor Ajuste");
    establecerColorConsola(8);
    cout << "   |";
    establecerColorConsola(7);
    finLineaMinimalista();

    // Borde superior de la caja
    lineaBordeCaja();
    lineaVaciaCaja();

    // Resumen de RAM, fragmentacion y quantum
    dibujarEstadisticasUso(simulador);

    // Barra de bloques etiquetados dentro de la caja
    dibujarMapaMemoria(simulador);

    // Linea 1: CPU Activa
    {
        int usados = 0;
        iniciarLineaCaja();
        imprimirEnCaja("-> ", 11, usados);
        imprimirEnCaja("CPU Activa : ", 7, usados);
        if (!resumen.huboAtendido) {
            imprimirEnCaja("Inactiva en este ciclo", 8, usados);
        } else if (!resumen.fueDescargado) {
            imprimirEnCaja("Proceso P" + to_string(resumen.procesoAtendido.id), 11, usados);
            imprimirEnCaja(" (" + to_string(resumen.procesoAtendido.tam) + " KB, Quantum restante: " + to_string(resumen.procesoAtendido.cuanto) + ")", 15, usados);
        } else {
            imprimirEnCaja("Proceso P" + to_string(resumen.procesoAtendido.id), 14, usados);
            imprimirEnCaja(" (" + to_string(resumen.procesoAtendido.tam) + " KB) finalizado y descargado", 15, usados);
        }
        cerrarLineaCaja(usados);
    }

    // Linea 2: Cola Round Robin
    dibujarColaRR(simulador);

    // Linea 3: Evento del ciclo y condensacion
    {
        int usados = 0;
        iniciarLineaCaja();
        imprimirEnCaja("-> ", 11, usados);
        imprimirEnCaja("Evento     : ", 7, usados);
        if (resumen.entroProceso) {
            imprimirEnCaja("Entro P" + to_string(resumen.procesoEntrante.id), 10, usados);
            imprimirEnCaja(" (" + to_string(resumen.procesoEntrante.tam) + " KB, Q:" + to_string(resumen.procesoEntrante.cuanto) + ")", 15, usados);
        } else {
            imprimirEnCaja("P" + to_string(resumen.procesoEspera.id) + " (" + to_string(resumen.procesoEspera.tam) + " KB) en espera de espacio", 14, usados);
        }

        imprimirEnCaja("  |  ", 8, usados);
        imprimirEnCaja("Condensacion: ", 7, usados);
        if (resumen.huboCondensacion) {
            imprimirEnCaja("Huecos libres unidos", 10, usados);
        } else {
            imprimirEnCaja("No requerida", 15, usados);
        }
        cerrarLineaCaja(usados);
    }

    // Espacio inferior, pie y borde de cierre de la caja
    lineaVaciaCaja();
    {
        int usados = 0;
        iniciarLineaCaja();
        imprimirEnCaja("[S] Salir", 8, usados);
        cerrarLineaCaja(usados);
    }
    lineaBordeCaja();

    finalizarFrameMinimalista();
}

void mostrarFinSimulador(int totalCiclos) {
    cout << "\n  Simulador detenido por el usuario. Total de ciclos: " << totalCiclos << "\n" << endl;
}

void imprimirLista(const Simulador& simulador) {
    if (simulador.cola_rr.empty()) {
        cout << "LISTA VACIA" << endl;
    } else {
        queue<int> temp = simulador.cola_rr;
        cout << "Lista RR: ";
        while (!temp.empty()) {
            int proc = temp.front();
            temp.pop();
            int indice = BuscarProc(simulador.memoria, proc);
            if (indice != -1) {
                const Bloque& proceso = simulador.memoria[indice];
                cout << "[" << proceso.id << "," << proceso.tam << "," << proceso.cuanto << "]";
            }
        }
        cout << endl;
    }
}

void imprimirMemoria(const vector<Bloque>& memoria) {
    for (const Bloque& b : memoria) {
        cout << "[" << b.id << "," << b.tam << "," << b.cuanto << "]";
    }
    cout << "\n";
}

void verificarHuecos(const Bloque& proceso, const Simulador& simulador) {
    int cont = 0;
    int correcto = 0;

    for (size_t i = 0; i < simulador.memoria.size(); ++i) {
        if (simulador.memoria[i].id == 0) {
            cont++;
            if (proceso.tam <= simulador.memoria[i].tam) {
                correcto++;
            }
        }
    }

    if (correcto >= 3) {
        cout << "Huecos libres: " << cont << endl;
    }
}
