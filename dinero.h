#ifndef DINERO_H
#define DINERO_H

#include <string>
#include <iostream>

using namespace std;

// Dinero guardado como entero de centimos: 3.5 soles es 350.
class Dinero {
private:
    long long cent;

public:
    // Constructor por defecto: 0.
    Dinero();

    // Constructor a partir de centimos.
    Dinero(long long cent);

    // Convierte "12", "3.5" o "0.05" a centimos, leyendo caracter por caracter.
    static Dinero desdeTexto(const string& s);

    // Devuelve el p% del monto con division entera (descarta centimos).
    Dinero porcentaje(int p) const;

    // Acceso a los centimos.
    long long getCent() const;

    // Operadores.
    Dinero operator+(const Dinero& otro) const;
    Dinero operator*(int k) const;
    bool operator==(const Dinero& otro) const;
    bool operator<(const Dinero& otro) const;
};

// Escribe "S/ " y el monto siempre con dos decimales.
ostream& operator<<(ostream& out, const Dinero& d);

#endif
