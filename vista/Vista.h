#ifndef VISTA_H
#define VISTA_H

#include <vector>
#include "../modelo/Modelo.h"

struct ResumenCiclo {
    bool entroProceso = false;
    Bloque procesoEntrante = {0, 0, 0, 0};
    Bloque procesoEspera = {0, 0, 0, 0};

    bool huboAtendido = false;
    Bloque procesoAtendido = {0, 0, 0, 0};
    bool fueDescargado = false;
    bool huboCondensacion = false;
};

void capturar(Simulador& simulador);
void renderizarVistaMinimalista(const Simulador& simulador, const ResumenCiclo& resumen);
void mostrarFinSimulador(int totalCiclos);

void imprimirLista(const Simulador& simulador);
void imprimirMemoria(const std::vector<Bloque>& memoria);
void verificarHuecos(const Bloque& proceso, const Simulador& simulador);

#endif
