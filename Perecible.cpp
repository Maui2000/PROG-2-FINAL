#include "Perecible.h"

Perecible::Perecible(const std::string& cod, const std::string& nom, Dinero b, int st, int idxProd, int d)
    : Producto(cod, nom, b, st, idxProd), dias(d) {}

Perecible::~Perecible() {}

bool Perecible::vencido() const {
    return dias <= 0;
}

Dinero Perecible::precio() const {
    if (dias >= 1 && dias <= 2) {
        return base.porcentaje(50);
    } else if (dias >= 3 && dias <= 5) {
        return base.porcentaje(80);
    }
    return base;
}

int Perecible::disponibles() const {
    if (vencido()) {
        return 0;
    }
    return stock;
}
