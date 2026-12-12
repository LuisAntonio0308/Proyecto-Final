#ifndef COMBO_H
#define COMBO_H

#include "item.h"

const int MAX_PARTES = 10;

// Combo: un item compuesto por otros items (productos o combos).
// NO es dueño de sus partes: no las libera en el destructor.
class Combo : public Item {
private:
    Item* partes[MAX_PARTES];
    int cantidades[MAX_PARTES];
    int n;

public:
    Combo(const string& codigo, const string& nombre);
    ~Combo();

    void agregar(Item* item, int cant);

    virtual Dinero precio();
    virtual int disponibles();
    virtual void agregarDemanda(int* demanda, int cant);

    int getCantidadPartes() const;
};

#endif
