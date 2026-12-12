#ifndef ITEM_H
#define ITEM_H

#include <string>
#include "Dinero.h"

class Item {
protected:
    std::string codigo;
    std::string nombre;

public:
    Item(const std::string& cod, const std::string& nom);
    virtual ~Item();

    std::string getCodigo() const;
    std::string getNombre() const;

    virtual Dinero precio() const = 0;
    virtual int disponibles() const = 0;
    virtual void agregarDemanda(int* demanda, int cant) const = 0;
    virtual bool esProducto() const = 0;
};

#endif
