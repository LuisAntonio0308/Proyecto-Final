#ifndef PRODUCTO_H
#define PRODUCTO_H

#include "item.h"

// Producto normal: precio fijo, stock y contador de vendidos.
class Producto : public Item {
protected:
    Dinero base;
    int stock;
    int vendidos;
    int indice; // posicion en productos.txt (y en el arreglo de demanda)

public:
    Producto(const string& codigo, const string& nombre, const Dinero& base, int stock);

    virtual Dinero precio();
    virtual int disponibles();
    virtual void agregarDemanda(int* demanda, int cant);

    virtual bool vencido(); // un producto normal nunca vence
    void vender(int k);     // baja stock y sube vendidos

    Dinero getPrecioBase() const;
    int getStock() const;
    int getVendidos() const;
    int getIndice() const;
    void setIndice(int i);
};

#endif
