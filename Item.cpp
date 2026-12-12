#include "Item.h"

Item::Item(const std::string& cod, const std::string& nom)
    : codigo(cod), nombre(nom) {}

Item::~Item() {}

std::string Item::getCodigo() const {
    return codigo;
}

std::string Item::getNombre() const {
    return nombre;
}
