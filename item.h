#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>
#include "dinero.h"

using namespace std;

// Clase abstracta: no se puede instanciar directamente.
class Item {
protected:
    string codigo;
    string nombre;

public:
    Item(const string& codigo, const string& nombre);
    virtual ~Item();

    virtual Dinero precio() = 0;
    virtual int disponibles() = 0;
    // Suma cant a la demanda del producto correspondiente.
    virtual void agregarDemanda(int* demanda, int cant) = 0;

    string getCodigo() const;
    string getNombre() const;
};

#endif
