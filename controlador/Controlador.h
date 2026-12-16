#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include "../modelo/Modelo.h"

void rounRobin(Simulador& simulador, int idEntrante = -1);
bool detenerSimulador(const Simulador& simulador);
void retrasarElCiclo(int milisegundos);
void ejecutarSimulador();

#endif
