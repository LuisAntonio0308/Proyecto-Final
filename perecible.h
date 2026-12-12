#ifndef PERECIBLE_H
#define PERECIBLE_H

#include "producto.h"

// Producto que se vence: su precio baja con los dias y no se puede
// vender si ya esta vencido (dias <= 0).
class Perecible : public Producto {
private:
    int dias;

public:
    Perecible(const string& codigo, const string& nombre, const Dinero& base, int stock, int dias);

    virtual Dinero precio();      // 6+ dias: completo; 3-5: 80%; <=2: 50%
    virtual bool vencido();       // dias <= 0
    virtual int disponibles();    // 0 si esta vencido, si no el stock

    int getDias() const;
};

#endif
