#include "combo.h"

Combo::Combo(const string& codigo, const string& nombre)
    : Item(codigo, nombre) {
    n = 0;
}

// No libera las partes: no somos dueños de ellas.
Combo::~Combo() {
}

void Combo::agregar(Item* item, int cant) {
    if (n < MAX_PARTES) {
        partes[n] = item;
        cantidades[n] = cant;
        n++;
    }
}

// 90% de la suma de (precio de cada parte x su cantidad).
// Las partes pueden ser otros combos, por eso es recursivo.
Dinero Combo::precio() {
    Dinero suma(0);
    for (int i = 0; i < n; i++) {
        suma = suma + partes[i]->precio() * cantidades[i];
    }
    return suma.porcentaje(90);
}

// El combo no tiene stock propio: por cada parte se divide lo disponible
// entre lo que lleva el combo, y se toma el menor.
int Combo::disponibles() {
    if (n == 0) return 0;
    int minimo = partes[0]->disponibles() / cantidades[0];
    for (int i = 1; i < n; i++) {
        int disp = partes[i]->disponibles() / cantidades[i];
        if (disp < minimo) minimo = disp;
    }
    return minimo;
}

// Reparte la demanda del combo entre sus partes (recursivo).
void Combo::agregarDemanda(int* demanda, int cant) {
    for (int i = 0; i < n; i++) {
        partes[i]->agregarDemanda(demanda, cant * cantidades[i]);
    }
}

int Combo::getCantidadPartes() const {
    return n;
}
