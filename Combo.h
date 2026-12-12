#ifndef COMBO_H
#define COMBO_H

#include "Item.h"

const int MAX_PARTES = 10;

class Combo : public Item {
private:
    Item* partes[MAX_PARTES];
    int cantidades[MAX_PARTES];
    int n;

public:
    Combo(const std::string& cod, const std::string& nom);
    virtual ~Combo();

    bool agregar(Item* item, int cant);

    virtual Dinero precio() const override;
    virtual int disponibles() const override;
    virtual void agregarDemanda(int* demanda, int cant) const override;
    virtual bool esProducto() const override;
};

#endif
