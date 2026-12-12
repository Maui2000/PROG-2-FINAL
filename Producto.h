#ifndef PRODUCTO_H
#define PRODUCTO_H

#include "Item.h"

class Producto : public Item {
protected:
    Dinero base;
    int stock;
    int vendidos;
    int indiceProducto;

public:
    Producto(const std::string& cod, const std::string& nom, Dinero b, int st, int idxProd);
    virtual ~Producto();

    virtual Dinero precio() const override;
    virtual int disponibles() const override;
    virtual void agregarDemanda(int* demanda, int cant) const override;
    virtual bool esProducto() const override;

    virtual bool vencido() const;
    void vender(int k);
    int getStock() const;
    int getVendidos() const;
};

#endif
