#include "producto.h"

Producto::Producto(const string& codigo, const string& nombre, const Dinero& base, int stock)
    : Item(codigo, nombre) {
    this->base = base;
    this->stock = stock;
    this->vendidos = 0;
    this->indice = 0;
}

Dinero Producto::precio() {
    return base;
}

int Producto::disponibles() {
    return stock;
}

void Producto::agregarDemanda(int* demanda, int cant) {
    demanda[indice] += cant;
}

bool Producto::vencido() {
    return false;
}

void Producto::vender(int k) {
    stock -= k;
    vendidos += k;
}

Dinero Producto::getPrecioBase() const {
    return base;
}

int Producto::getStock() const {
    return stock;
}

int Producto::getVendidos() const {
    return vendidos;
}

int Producto::getIndice() const {
    return indice;
}

void Producto::setIndice(int i) {
    indice = i;
}
