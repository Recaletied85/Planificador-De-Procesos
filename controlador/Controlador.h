#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../modelo/Modelo.h"
#include "../vista/Vista.h"

void rounRobin(Simulador& simulador, int idEntrante, ResumenCiclo& resumen);
bool detenerSimulador(const Simulador& simulador);
void retrasarElCiclo(int milisegundos);
void ejecutarSimulador();

#endif
