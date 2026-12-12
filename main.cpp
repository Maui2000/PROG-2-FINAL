#include <iostream>
#include <fstream>
#include "Tienda.h"

int main() {
    Tienda tienda;

    if (!tienda.cargar("productos.txt")) {
        std::cerr << "Error: no se pudo abrir productos.txt\n";
        return 1;
    }

    std::ofstream reporte("reporte.txt");
    if (!reporte.is_open()) {
        std::cerr << "Error: no se pudo crear reporte.txt\n";
        return 1;
    }

    if (!tienda.procesarPedidos("pedidos.txt", reporte)) {
        std::cerr << "Error: no se pudo abrir pedidos.txt\n";
        reporte.close();
        return 1;
    }

    tienda.reporteFinal(reporte);
    reporte.close();

    return 0;
}
