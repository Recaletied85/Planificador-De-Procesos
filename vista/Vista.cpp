#include "Vista.h"
#include <iostream>
#include <limits>
#include <queue>

using namespace std;

void capturar(Simulador& simulador) {
    int opcionMemoria;
    do {
        cout << "1. Seleccione tamano fijo de memoria (1 = 1MB, 4 = 4MB, 8 = 8MB): ";
        cin >> opcionMemoria;
    } while (opcionMemoria != 1 && opcionMemoria != 4 && opcionMemoria != 8);
    simulador.tamMemoria = opcionMemoria * 1024;

    do {
        cout << "2. Seleccione Algoritmo (1 = Primer Ajuste, 2 = Mejor Ajuste): ";
        cin >> simulador.algoritmo;
    } while (simulador.algoritmo != 1 && simulador.algoritmo != 2);

    do {
        cout << "3. Cuanto del sistema: ";
        cin >> simulador.cuantoSistema;
    } while (simulador.cuantoSistema <= 0);

    do {
        cout << "4. Tamano maximo de memoria por proceso en KB (32 - " << simulador.tamMemoria << "): ";
        cin >> simulador.tamMaxProceso;
    } while (simulador.tamMaxProceso < simulador.particionMin || simulador.tamMaxProceso > simulador.tamMemoria);

    do {
        cout << "5. Tamano maximo del cuanto por proceso: ";
        cin >> simulador.cuantoMaxProceso;
    } while (simulador.cuantoMaxProceso <= 0);

    cout << "Presiona |s| o |S| para salir del simulador" << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpiar buffer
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
        cout << "--------------------------------------------------------------------" << endl;
        cout << "Huecos libres: " << cont << endl;
        cout << "------------------------------------------------------------------------" << endl;
    }
}

void mostrarInicioCiclo(int totalCiclos) {
    cout << "CICLO " << totalCiclos << endl;
}

void mostrarProcesoEntrante(const Bloque& entrante) {
    cout << "Entrando: [" << entrante.id << "," << entrante.tam << "," << entrante.cuanto << "]" << endl;
}

void mostrarProcesoEnEspera(int idProceso) {
    cout << "proceso: " << idProceso << " en espera" << endl;
}

void mostrarProcesoAtendido(const Bloque& proceso) {
    cout << "Atendiendo: " << endl;
    cout << "[" << proceso.id << "," << proceso.tam << "," << proceso.cuanto << "]\n";
}

void mostrarProcesoDescargado(const Bloque& proceso) {
    cout << "Descargando: " << endl;
    cout << "[" << proceso.id << "," << proceso.tam << "," << proceso.cuanto << "]\n";
}

void mostrarCondensacion(const vector<Bloque>& memoria) {
    cout << "Condensando huecos: " << endl;
    imprimirMemoria(memoria);
}

void mostrarFinSimulador(int totalCiclos) {
    cout << "\nSimulador detenido por el usuario. Total de ciclos: " << totalCiclos << endl;
}

void mostrarSaltoLinea() {
    cout << endl;
}
