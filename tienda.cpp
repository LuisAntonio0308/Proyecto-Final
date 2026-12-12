#include "tienda.h"
#include "perecible.h"
#include "combo.h"
#include <fstream>

Tienda::Tienda() {
    nItems = 0;
    nProductos = 0;
    ingresos = Dinero();
}

// Libera todos los items creados con new.
Tienda::~Tienda() {
    for (int i = 0; i < nItems; i++) {
        delete items[i];
    }
}

Item* Tienda::buscar(const string& codigo) const {
    for (int i = 0; i < nItems; i++) {
        if (items[i]->getCodigo() == codigo) return items[i];
    }
    return 0;
}

// Los productos estan en productos[]; los que no estan ahi son combos.
// Asi no hay que preguntarle a cada item de que tipo es.
bool Tienda::esProducto(Item* it) const {
    for (int i = 0; i < nProductos; i++) {
        if (productos[i] == it) return true;
    }
    return false;
}

bool Tienda::cargar(const string& archivo) {
    ifstream in(archivo.c_str());
    if (!in) {
        cerr << "No se pudo abrir " << archivo << endl;
        return false;
    }

    string tipo;
    while (in >> tipo) {
        if (nItems >= MAX_ITEMS) break;

        string codigo, nombre;
        in >> codigo >> nombre;

        if (tipo == "PRODUCTO") {
            string precioTxt;
            int stock;
            in >> precioTxt >> stock;
            Producto* p = new Producto(codigo, nombre, Dinero::desdeTexto(precioTxt), stock);
            p->setIndice(nProductos);
            productos[nProductos] = p;
            nProductos++;
            items[nItems] = p;
            nItems++;
        } else if (tipo == "PERECIBLE") {
            string precioTxt;
            int stock, dias;
            in >> precioTxt >> stock >> dias;
            Perecible* p = new Perecible(codigo, nombre, Dinero::desdeTexto(precioTxt), stock, dias);
            p->setIndice(nProductos);
            productos[nProductos] = p;
            nProductos++;
            items[nItems] = p;
            nItems++;
        } else if (tipo == "COMBO") {
            int k;
            in >> k;
            Combo* c = new Combo(codigo, nombre);
            for (int i = 0; i < k; i++) {
                string parte;
                int cant;
                in >> parte >> cant;
                Item* it = buscar(parte); // siempre aparece antes en el archivo
                if (it != 0) c->agregar(it, cant);
            }
            items[nItems] = c;
            nItems++;
        }
    }
    return true;
}

bool Tienda::procesarPedidos(const string& archivoPedidos, ostream& salida) {
    ifstream in(archivoPedidos.c_str());
    if (!in) {
        cerr << "No se pudo abrir " << archivoPedidos << endl;
        return false;
    }

    string etiqueta;
    int nPedido = 0;
    while (in >> etiqueta) {
        string cliente;
        int k;
        in >> cliente >> k;
        nPedido++;

        // 1) Las k lineas del pedido en arreglos con new.
        string* codigos = new string[k];
        int* cantidades = new int[k];
        for (int i = 0; i < k; i++) {
            in >> codigos[i] >> cantidades[i];
        }

        string motivo = "";

        // 2a) El primer codigo que no existe, en el orden del pedido.
        for (int i = 0; i < k && motivo == ""; i++) {
            if (buscar(codigos[i]) == 0) motivo = "no existe " + codigos[i];
        }

        int* demanda = 0;
        if (motivo == "") {
            // Demanda total de cada producto en un solo arreglo.
            demanda = new int[nProductos];
            for (int i = 0; i < nProductos; i++) demanda[i] = 0;
            for (int i = 0; i < k; i++) {
                Item* it = buscar(codigos[i]);
                it->agregarDemanda(demanda, cantidades[i]);
            }

            // 2b) El primero vencido con demanda > 0, en orden de productos.txt.
            for (int i = 0; i < nProductos && motivo == ""; i++) {
                if (demanda[i] > 0 && productos[i]->vencido()) {
                    motivo = "vencido " + productos[i]->getCodigo();
                }
            }

            // 2c) El primero que pide mas de su stock, en orden de productos.txt.
            for (int i = 0; i < nProductos && motivo == ""; i++) {
                if (demanda[i] > productos[i]->getStock()) {
                    motivo = "sin stock " + productos[i]->getCodigo();
                }
            }
        }

        if (motivo == "") {
            // 3) Atendido: total = suma de (precio del item x cantidad) por linea.
            Dinero total(0);
            for (int i = 0; i < k; i++) {
                Item* it = buscar(codigos[i]);
                total = total + it->precio() * cantidades[i];
            }
            for (int i = 0; i < nProductos; i++) {
                if (demanda[i] > 0) productos[i]->vender(demanda[i]);
            }
            ingresos = ingresos + total;
            salida << "Pedido " << nPedido << " (" << cliente << "): ATENDIDO " << total << endl;
        } else {
            salida << "Pedido " << nPedido << " (" << cliente << "): RECHAZADO " << motivo << endl;
        }

        delete[] codigos;
        delete[] cantidades;
        if (demanda != 0) delete[] demanda;
    }
    return true;
}

void Tienda::reporteFinal(ostream& salida) {
    salida << "Ingresos: " << ingresos << endl;

    // --- Mas vendidos ---
    salida << "--- Mas vendidos ---" << endl;
    // Copia de los productos con al menos una venta, en un arreglo con new.
    int nVendidos = 0;
    Producto** vendidos = new Producto*[nProductos];
    for (int i = 0; i < nProductos; i++) {
        if (productos[i]->getVendidos() >= 1) {
            vendidos[nVendidos] = productos[i];
            nVendidos++;
        }
    }
    // Ordenamiento propio (burbuja): mas unidades primero y, si empatan,
    // por codigo alfabetico.
    for (int i = 0; i < nVendidos - 1; i++) {
        for (int j = 0; j < nVendidos - 1 - i; j++) {
            bool cambia = false;
            if (vendidos[j + 1]->getVendidos() > vendidos[j]->getVendidos()) {
                cambia = true;
            } else if (vendidos[j + 1]->getVendidos() == vendidos[j]->getVendidos()
                       && vendidos[j + 1]->getCodigo() < vendidos[j]->getCodigo()) {
                cambia = true;
            }
            if (cambia) {
                Producto* aux = vendidos[j];
                vendidos[j] = vendidos[j + 1];
                vendidos[j + 1] = aux;
            }
        }
    }
    if (nVendidos == 0) {
        salida << "ninguno" << endl;
    } else {
        for (int i = 0; i < nVendidos; i++) {
            salida << (i + 1) << ". " << vendidos[i]->getNombre() << " "
                   << vendidos[i]->getVendidos() << endl;
        }
    }
    delete[] vendidos;

    // --- Agotados ---
    salida << "--- Agotados ---" << endl;
    bool hayAlguno = false;
    for (int i = 0; i < nProductos; i++) {
        if (productos[i]->getStock() == 0) {
            salida << productos[i]->getCodigo() << " " << productos[i]->getNombre() << endl;
            hayAlguno = true;
        }
    }
    if (!hayAlguno) salida << "ninguno" << endl;

    // --- Combos ---
    // Se recorre items[] (orden de productos.txt) y se descartan los que
    // estan en productos[]; lo que queda son los combos. precio() y
    // disponibles() son virtuales, no hay que preguntar el tipo.
    salida << "--- Combos ---" << endl;
    hayAlguno = false;
    for (int i = 0; i < nItems; i++) {
        if (esProducto(items[i])) continue;
        salida << items[i]->getCodigo() << " " << items[i]->getNombre() << " "
               << items[i]->precio() << " disponibles=" << items[i]->disponibles() << endl;
        hayAlguno = true;
    }
    if (!hayAlguno) salida << "ninguno" << endl;
}

Dinero Tienda::getIngresos() const {
    return ingresos;
}

int Tienda::getNItems() const {
    return nItems;
}

int Tienda::getNProductos() const {
    return nProductos;
}
