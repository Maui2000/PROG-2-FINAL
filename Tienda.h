#ifndef TIENDA_H
#define TIENDA_H

#include <string>
#include <fstream>
#include "Item.h"
#include "Producto.h"
#include "Perecible.h"
#include "Combo.h"

const int MAX_ITEMS = 100;

struct LineaPedido {
    std::string codigo;
    int cantidad;
};

class Tienda {
private:
    Item* items[MAX_ITEMS];
    int nItems;

    // Arreglo paralelo no propietario solo para indexar productos rapido
    Producto* productos[MAX_ITEMS];
    int nProductos;

    Dinero ingresos;

    Item* buscarItem(const std::string& codigo) const;
    void ordenarMasVendidos(Producto** lista, int cant) const;
    void escribirYMostrar(std::ofstream& out, const std::string& texto) const;

public:
    Tienda();
    ~Tienda();

    bool cargar(const std::string& archivoProductos);
    bool procesarPedidos(const std::string& archivoPedidos, std::ofstream& out);
    void reporteFinal(std::ofstream& out) const;
};

#endif
