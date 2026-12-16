#ifndef MODELO_H
#define MODELO_H

#include <vector>
#include <queue>

struct Bloque {
    int id;
    int tam;
    int cuanto;
    int cicloActual;
};

struct Simulador {
    const int particionMin = 32;
    std::vector<Bloque> memoria;
    std::queue<int> cola_rr;

    int tamMemoria = 4096;
    int cuantoSistema = 2;
    int tamMaxProceso = 512;
    int cuantoMaxProceso = 10;
    int algoritmo = 1; // 1=primer ajuste, 2=mejor ajuste
    int totalCiclos = 0;
};

int BuscarProc(const std::vector<Bloque>& memoria, int indice);
int primerAjuste(const std::vector<Bloque>& memoria, int tamRequerido);
int mejorAjuste(const std::vector<Bloque>& memoria, int tamRequerido);
bool colocarProceso(Simulador& simulador, int id, int tam, int cuanto);
bool condensarHueco(std::vector<Bloque>& memoria);
void randomProceso(Bloque& procesoBase, const Simulador& simulador);

#endif
