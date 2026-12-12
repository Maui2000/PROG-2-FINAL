#ifndef PERECIBLE_H
#define PERECIBLE_H

#include "Producto.h"

class Perecible : public Producto {
private:
    int dias;

public:
    Perecible(const std::string& cod, const std::string& nom, Dinero b, int st, int idxProd, int d);
    virtual ~Perecible();

    virtual Dinero precio() const override;
    virtual int disponibles() const override;
    virtual bool vencido() const override;
};

#endif
