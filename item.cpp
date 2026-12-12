#include "item.h"

Item::Item(const string& codigo, const string& nombre) {
    this->codigo = codigo;
    this->nombre = nombre;
}

Item::~Item() {
}

string Item::getCodigo() const {
    return codigo;
}

string Item::getNombre() const {
    return nombre;
}
