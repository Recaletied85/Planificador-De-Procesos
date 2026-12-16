#ifndef GRAFICOS_H
#define GRAFICOS_H

#include <string>
#include "../modelo/Modelo.h"

const int ANCHO_CAJA = 80;

void inicializarConsola();
void prepararPantallaSimulacion();
void iniciarFrameMinimalista();
void finLineaMinimalista();
void finalizarFrameMinimalista();
void restaurarConsola();
void establecerColorConsola(int color);

void iniciarLineaCaja();
void imprimirEnCaja(const std::string& texto, int color, int& usados, int anchoMax = ANCHO_CAJA);
void cerrarLineaCaja(int usados, int anchoMax = ANCHO_CAJA);
void lineaVaciaCaja(int anchoMax = ANCHO_CAJA);
void lineaBordeCaja(int anchoMax = ANCHO_CAJA);

void dibujarMapaMemoria(const Simulador& sim);
void dibujarEstadisticasUso(const Simulador& sim);
void dibujarColaRR(const Simulador& sim);

#endif
