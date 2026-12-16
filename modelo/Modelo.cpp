#include "Modelo.h"
#include <cstdlib>

using namespace std;

int BuscarProc(const vector<Bloque>& memoria, int indice) {
    for (int i = 0; i < static_cast<int>(memoria.size()); i++) {
        if (memoria[i].id == indice) {
            return i;
        }
    }
    return -1;
}

int primerAjuste(const vector<Bloque>& memoria, int tamRequerido) {
    for (int i = 0; i < static_cast<int>(memoria.size()); i++) {
        if (memoria[i].id == 0 && memoria[i].tam >= tamRequerido) {
            return i;
        }
    }
    return -1;
}

int mejorAjuste(const vector<Bloque>& memoria, int tamRequerido) {
    int mejorIndice = -1;

    for (int i = 0; i < static_cast<int>(memoria.size()); i++) {
        if (memoria[i].id == 0 && memoria[i].tam >= tamRequerido) {
            if (mejorIndice == -1 || memoria[i].tam < memoria[mejorIndice].tam) {
                mejorIndice = i;
            }
        }
    }
    return mejorIndice;
}

bool colocarProceso(Simulador& simulador, int id, int tam, int cuanto) {
    int indice = (simulador.algoritmo == 1) ? primerAjuste(simulador.memoria, tam) : mejorAjuste(simulador.memoria, tam);

    if (indice == -1) {
        return false; // No hay espacio disponible
    }

    int sobrante = simulador.memoria[indice].tam - tam;
    simulador.memoria[indice].id = id;
    simulador.memoria[indice].tam = tam;
    simulador.memoria[indice].cuanto = cuanto;
    simulador.memoria[indice].cicloActual = simulador.totalCiclos;

    if (sobrante > 0) {
        Bloque nuevo_hueco = {0, sobrante, 0, 0};
        simulador.memoria.insert(simulador.memoria.begin() + indice + 1, nuevo_hueco);
    }

    return true;
}

bool condensarHueco(vector<Bloque>& memoria) {
    bool condensacion = false;
    int i = 0;

    while (i + 1 < static_cast<int>(memoria.size())) {
        if (memoria[i].id == 0 && memoria[i + 1].id == 0) {
            memoria[i].tam += memoria[i + 1].tam;
            memoria.erase(memoria.begin() + i + 1);
            condensacion = true;
        } else {
            i++;
        }
    }
    return condensacion;
}

void randomProceso(Bloque& procesoBase, const Simulador& simulador) {
    procesoBase.id++;
    procesoBase.tam = simulador.particionMin + (rand() % (simulador.tamMaxProceso - simulador.particionMin + 1));
    procesoBase.cuanto = 1 + (rand() % simulador.cuantoMaxProceso);
    procesoBase.cicloActual = 0;
}
