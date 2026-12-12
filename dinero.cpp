#include "dinero.h"

Dinero::Dinero() {
    cent = 0;
}

Dinero::Dinero(long long cent) {
    this->cent = cent;
}

Dinero Dinero::desdeTexto(const string& s) {
    long long entero = 0;   // parte entera leida
    long long decimales = 0; // decimos (0, 1 o 2 digitos)
    int cantDec = 0;        // cuantos digitos despues del punto
    bool despuesDelPunto = false;

    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (c == '.') {
            despuesDelPunto = true;
        } else if (despuesDelPunto) {
            // Maximo 2 decimales; el resto se ignora.
            if (cantDec < 2) {
                decimales = decimales * 10 + (c - '0');
                cantDec++;
            }
        } else {
            entero = entero * 10 + (c - '0');
        }
    }

    // 3.5 -> 350, 0.05 -> 5, 12 -> 1200.
    if (cantDec == 1) decimales = decimales * 10;
    return Dinero(entero * 100 + decimales);
}

Dinero Dinero::porcentaje(int p) const {
    return Dinero(cent * p / 100);
}

long long Dinero::getCent() const {
    return cent;
}

Dinero Dinero::operator+(const Dinero& otro) const {
    return Dinero(cent + otro.cent);
}

Dinero Dinero::operator*(int k) const {
    return Dinero(cent * k);
}

bool Dinero::operator==(const Dinero& otro) const {
    return cent == otro.cent;
}

bool Dinero::operator<(const Dinero& otro) const {
    return cent < otro.cent;
}

ostream& operator<<(ostream& out, const Dinero& d) {
    long long c = d.getCent();
    long long signo = 1;
    if (c < 0) {
        signo = -1;
        c = -c;
    }
    out << "S/ " << signo * (c / 100) << '.';
    long long dec = c % 100;
    if (dec < 10) out << '0';
    out << dec;
    return out;
}
