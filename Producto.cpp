#include "Producto.h"

Producto::Producto(const std::string& cod, const std::string& nom, Dinero b, int st, int idxProd)
    : Item(cod, nom), base(b), stock(st), vendidos(0), indiceProducto(idxProd) {}

Producto::~Producto() {}

Dinero Producto::precio() const {
    return base;
}

int Producto::disponibles() const {
    return stock;
}

void Producto::agregarDemanda(int* demanda, int cant) const {
    demanda[indiceProducto] += cant;
}

bool Producto::esProducto() const {
    return true;
}

bool Producto::vencido() const {
    return false;
}

void Producto::vender(int k) {
    stock -= k;
    vendidos += k;
}

int Producto::getStock() const {
    return stock;
}

int Producto::getVendidos() const {
    return vendidos;
}
