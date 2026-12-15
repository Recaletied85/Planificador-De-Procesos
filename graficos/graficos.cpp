#include <windows.h>

void dibujarMapaMemoria(const Simulador& sim) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    const int ANCHO_BARRA = 64; 

    cout << "\nMAPA DE MEMORIA (" << sim.tamMemoria << " KB):\n+";
    for (int i = 0; i < ANCHO_BARRA; i++) cout << "-";
    cout << "+\n|";

    for (const auto& b : sim.memoria) {
        int celdas = (b.tam * ANCHO_BARRA) / sim.tamMemoria;
        if (celdas == 0 && b.tam > 0) celdas = 1; 

        if (b.id == 0) {
            SetConsoleTextAttribute(hConsole, 8); // Gris oscuro (Hueco)
            for (int i = 0; i < celdas; i++) cout << (char)176; 
        } else {
            SetConsoleTextAttribute(hConsole, 9 + (b.id % 6)); // Colores variados por ID
            for (int i = 0; i < celdas; i++) cout << (char)219; 
        }
    }

    SetConsoleTextAttribute(hConsole, 7); // Restaurar blanco
    cout << "|\n+";
    for (int i = 0; i < ANCHO_BARRA; i++) cout << "-";
    cout << "+\n";
    cout << "Leyenda: " << (char)219 << " Proceso activo   " << (char)176 << " Espacio libre\n";
}









void dibujarEstadisticasUso(const Simulador& sim) {
    int memoriaUsada = 0;
    int cantidadHuecos = 0;

    for (const auto& b : sim.memoria) {
        if (b.id != 0) memoriaUsada += b.tam;
        else cantidadHuecos++;
    }

    int porcentajeUso = (memoriaUsada * 100) / sim.tamMemoria;
    int bloquesLlenos = porcentajeUso / 2; // Escala de 50 caracteres

    cout << "\nESTADO DE RAM: [";
    for (int i = 0; i < 50; i++) {
        if (i < bloquesLlenos) cout << "#";
        else cout << ".";
    }
    cout << "] " << porcentajeUso << "% (" << memoriaUsada << "/" << sim.tamMemoria << " KB)\n";
    cout << "FRAGMENTACION: " << cantidadHuecos << " hueco(s) libre(s)\n";
}








void dibujarColaRR(Simulador& sim) {
    cout << "\nFLUJO ROUND ROBIN:\n";
    if (sim.cola_rr.empty()) {
        cout << "  [ CPU: INACTIVA ] <--- (Cola vacia)\n";
        return;
    }

    queue<int> copia = sim.cola_rr;
    int frente = copia.front();
    copia.pop();

    cout << "  [ SIGUIENTE EN CPU: P" << frente << " ] <--- ";
    while (!copia.empty()) {
        cout << "[P" << copia.front() << "]";
        copia.pop();
        if (!copia.empty()) cout << " <- ";
    }
    cout << "\n";
}
