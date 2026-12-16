#ifndef VISTA_H
#define VISTA_H

#include <vector>
#include "../modelo/Modelo.h"

void capturar(Simulador& simulador);
void imprimirLista(const Simulador& simulador);
void imprimirMemoria(const std::vector<Bloque>& memoria);
void verificarHuecos(const Bloque& proceso, const Simulador& simulador);

void mostrarInicioCiclo(int totalCiclos);
void mostrarProcesoEntrante(const Bloque& entrante);
void mostrarProcesoEnEspera(int idProceso);
void mostrarProcesoAtendido(const Bloque& proceso);
void mostrarProcesoDescargado(const Bloque& proceso);
void mostrarCondensacion(const std::vector<Bloque>& memoria);
void mostrarFinSimulador(int totalCiclos);
void mostrarSaltoLinea();

#endif
