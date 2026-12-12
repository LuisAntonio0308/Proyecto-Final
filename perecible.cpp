#include "perecible.h"

Perecible::Perecible(const string& codigo, const string& nombre, const Dinero& base, int stock, int dias)
    : Producto(codigo, nombre, base, stock) {
    this->dias = dias;
}

Dinero Perecible::precio() {
    if (dias >= 6) return base;
    if (dias >= 3) return base.porcentaje(80);
    return base.porcentaje(50); // 0, 1 o 2 dias (incluye el vencido)
}

bool Perecible::vencido() {
    return dias <= 0;
}

int Perecible::disponibles() {
    if (vencido()) return 0;
    return stock;
}

int Perecible::getDias() const {
    return dias;
}
