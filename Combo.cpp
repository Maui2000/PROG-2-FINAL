#include "Combo.h"

Combo::Combo(const std::string& cod, const std::string& nom)
    : Item(cod, nom), n(0) {
    for (int i = 0; i < MAX_PARTES; ++i) {
        partes[i] = nullptr;
        cantidades[i] = 0;
    }
}

Combo::~Combo() {
    // No libera partes[i]: relacion de agregacion (la Tienda es duena)
}

bool Combo::agregar(Item* item, int cant) {
    if (n >= MAX_PARTES || item == nullptr) {
        return false;
    }
    partes[n] = item;
    cantidades[n] = cant;
    n++;
    return true;
}

Dinero Combo::precio() const {
    Dinero suma(0);
    for (int i = 0; i < n; ++i) {
        suma = suma + (partes[i]->precio() * cantidades[i]);
    }
    return suma.porcentaje(90);
}

int Combo::disponibles() const {
    if (n == 0) return 0;
    int minCombos = -1;
    for (int i = 0; i < n; ++i) {
        int dispParte = partes[i]->disponibles();
        int posibles = dispParte / cantidades[i];
        if (minCombos == -1 || posibles < minCombos) {
            minCombos = posibles;
        }
    }
    return (minCombos < 0) ? 0 : minCombos;
}

void Combo::agregarDemanda(int* demanda, int cant) const {
    for (int i = 0; i < n; ++i) {
        partes[i]->agregarDemanda(demanda, cant * cantidades[i]);
    }
}

bool Combo::esProducto() const {
    return false;
}
