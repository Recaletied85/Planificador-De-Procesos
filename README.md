# Planificador de Procesos con Round Robin y Algoritmos de Colocación de Memoria en C++

Simulador interactivo en consola para **Windows** desarrollado en **C++** bajo la arquitectura **MVC (Modelo-Vista-Controlador)**. Permite visualizar ciclo a ciclo cómo un sistema operativo administra particiones dinámicas de memoria RAM (**Primer Ajuste** y **Mejor Ajuste**), condensa huecos libres contiguos y planifica el uso del CPU mediante el algoritmo **Round Robin**.

---

## Datos Académicos e Integrantes

- **Universidad:** Universidad Autónoma de Aguascalientes (UAA) — Ingeniería en Sistemas Computacionales
- **Materia:** Sistemas Operativos (`3° C`)
- **Docente:** Javier Santiago Cortés López
- **Equipo:**
  - Emilio Méndez Rodríguez (`al356584@edu.uaa.mx`)
  - Jorge Emilio Mora Gonzales (`al572660@edu.uaa.mx`)
  - Alexander De La Cruz Solis (`al355227@edu.uaa.mx`)
  - Gael Emanuel Diaz Garcia (`al576479@edu.uaa.mx`)

---

## Características Principales

- **Configuración inicial personalizable:**
  1. Tamaño fijo de memoria RAM: `1 MB` (1024 KB), `4 MB` (4096 KB) u `8 MB` (8192 KB).
  2. Algoritmo de colocación en memoria: **Primer Ajuste (*First Fit*)** o **Mejor Ajuste (*Best Fit*)**.
  3. Tamaño del *cuanto* (*quantum*) del sistema por ciclo.
  4. Tamaño máximo de memoria por proceso (desde una partición mínima de `32 KB` hasta el total de la RAM).
  5. Tamaño máximo de *cuanto* por proceso generado aleatoriamente.
- **Gestión dinámica de memoria:** División automática de bloques cuando sobra espacio y **condensación de huecos libres contiguos** al finalizar procesos.
- **Planificación Round Robin:** Cola circular FIFO (`std::queue<int>`) con descuento de *quantum* por turno, reencolado automático y liberación al completar ejecución.
- **Interfaz visual minimalista en tiempo real (`V2graficos`):** Panel fijo en forma de caja que se actualiza en cada ciclo sin parpadeo ni *scroll* infinito, mostrando bloques etiquetados por proceso/tamaño a color, métricas de uso/fragmentación y estado del CPU y la cola.

### Vista previa en terminal

```text
   |   CICLO #36   |   Primer Ajuste   |
 | -------------------------------------------------------------------------------- |
 |                                                                                  |
 | RAM: 2540 / 4096 KB (62%)  |  Fragmentacion: 2 huecos libres  |  Quantum: 2      |
 |                                                                                  |
 | [::: P2 (512K) :::]  [::: Libre (256K) :::]  [:::: P3 (1024K) ::::]              |
 | [::: P5 (748K) :::]  [:::: Libre (1556K) ::::]                                   |
 |                                                                                  |
 | -> CPU Activa : Proceso P2 (512 KB, Quantum restante: 3)                         |
 | -> Cola RR    : P3 -> P4 -> P5 -> P2                                             |
 | -> Evento     : Entro P5 (748 KB, Q:4)  |  Condensacion: No requerida            |
 |                                                                                  |
 | [S] Salir                                                                        |
 | -------------------------------------------------------------------------------- |
```

---

## Estructura del Proyecto (Arquitectura MVC)

```text
Planificador-De-Procesos/
├── main.cpp                      # Punto de entrada del simulador
├── modelo/
│   ├── Modelo.h                  # Estructuras Bloque y Simulador
│   └── Modelo.cpp                # Primer/Mejor Ajuste, colocación, condensación y procesos aleatorios
├── vista/
│   ├── Vista.h                   # Estructura ResumenCiclo e interfaz de vista
│   ├── Vista.cpp                 # Captura de parámetros y renderizado del panel por ciclo
│   ├── Graficos.h                # Utilidades de consola, bordes de caja y gráficos
│   └── Graficos.cpp              # Bloques etiquetados a color, métricas de RAM y cola RR
└── controlador/
    ├── Controlador.h             # Declaración del flujo de simulación y Round Robin
    └── Controlador.cpp           # Bucle principal, planificación Round Robin, temporizador y salida [S]
```

---

## Requisitos y Compilación

El proyecto utiliza las librerías nativas `<windows.h>` y `<conio.h>`, por lo que requiere compilarse en **Windows 10 / 11** con `g++` (**MSYS2 MinGW-w64 UCRT64**).

### Opción 1: Compilación directa desde `main.cpp`
```powershell
C:\msys64\ucrt64\bin\g++.exe -g main.cpp -o main.exe
.\main.exe
```

### Opción 2: Compilación separada por módulos MVC
```powershell
C:\msys64\ucrt64\bin\g++.exe -g -DCOMPILACION_SEPARADA main.cpp modelo\Modelo.cpp vista\Vista.cpp vista\Graficos.cpp controlador\Controlador.cpp -o proyecto.exe
.\proyecto.exe
```

### Opción 3: Desde Visual Studio Code
Abrir la carpeta `Planificador-De-Procesos`, abrir `main.cpp` y seleccionar **Run C/C++ File** en el menú desplegable del botón **▶** (o presionar `Ctrl + Shift + B`).

---

## Controles Durante la Ejecución

- Presionar **`s`** o **`S`** en cualquier momento para detener la simulación de forma limpia y mostrar el total de ciclos ejecutados.

---

---
## Descargar Maquina Virtual
https://drive.google.com/drive/folders/1Fvf1Jz1PjhhzUpENNsw3cPlKyjHhizCv?usp=sharing
Aqui el link de drive para descargar la maquina virtual
## Ramas del Repositorio
---

| Rama | Descripción |
| :--- | :--- |
| `procesos` | Generación aleatoria de procesos y estructuras base. |
| `algoritmos-colocacion` | Algoritmos de Primer Ajuste, Mejor Ajuste, partición de bloques, condensación e integración MVC. |
| `funcionesImprimir` | Captura de parámetros iniciales e impresión de estado en consola. |
| `Graficos` | Primera versión del mapa visual de memoria a color en terminal. |
| `Proyecto-con-modelo-MVC` | Se cambio la estructura del proyecto a la arquitectura de software MVC |
| `V2graficos` | Seguda versión del mapa visual de memoria a color en terminal |
