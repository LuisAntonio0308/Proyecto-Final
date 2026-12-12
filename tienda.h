#ifndef TIENDA_H
#define TIENDA_H

#include "item.h"
#include "producto.h"

const int MAX_ITEMS = 100;

class Tienda {
private:
    Item* items[MAX_ITEMS];
    // Solo punteros, NO es dueña de ellos (siempre apuntan a items[]).
    Producto* productos[MAX_ITEMS];
    int nItems;
    int nProductos;
    Dinero ingresos;

    // Busca por codigo en items[] (recorrido lineal).
    Item* buscar(const string& codigo) const;

    // true si el puntero esta en productos[] (no le pregunta el tipo al item).
    bool esProducto(Item* it) const;

public:
    Tienda();
    ~Tienda();

    bool cargar(const string& archivo);
    bool procesarPedidos(const string& archivoPedidos, ostream& salida);
    // Escribe las secciones finales: ingresos, mas vendidos, agotados y combos.
    void reporteFinal(ostream& salida);

    Dinero getIngresos() const;
    int getNItems() const;
    int getNProductos() const;
};

#endif
