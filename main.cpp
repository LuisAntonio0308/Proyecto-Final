#include "tienda.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

// Escribe el reporte completo en "salida": primero las lineas de los pedidos
// (ya procesados una sola vez) y despues las secciones de reporteFinal.
// Como recibe un ostream, sirve tanto para el archivo como para la pantalla.
void escribirReporte(const string& lineasPedidos, Tienda& tienda, ostream& salida) {
    salida << lineasPedidos;
    tienda.reporteFinal(salida);
}

int main() {
    Tienda tienda;
    if (!tienda.cargar("productos.txt")) {
        return 1; // cargar ya escribio el motivo en cerr
    }

    // Los pedidos se procesan UNA sola vez (venden stock y suman ingresos).
    ostringstream pedidos;
    if (!tienda.procesarPedidos("pedidos.txt", pedidos)) {
        return 1; // procesarPedidos ya escribio el motivo en cerr
    }

    ofstream out("reporte.txt");
    if (!out) {
        cerr << "No se pudo crear reporte.txt" << endl;
        return 1;
    }

    escribirReporte(pedidos.str(), tienda, out);   // al archivo
    escribirReporte(pedidos.str(), tienda, cout);  // a la pantalla

    out.close();
    return 0;
}
