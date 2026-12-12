#include "Tienda.h"
#include <iostream>
#include <sstream>

Tienda::Tienda() : nItems(0), nProductos(0), ingresos(0) {
    for (int i = 0; i < MAX_ITEMS; ++i) {
        items[i] = nullptr;
        productos[i] = nullptr;
    }
}

Tienda::~Tienda() {
    for (int i = 0; i < nItems; ++i) {
        delete items[i];
        items[i] = nullptr;
    }
}

Item* Tienda::buscarItem(const std::string& codigo) const {
    for (int i = 0; i < nItems; ++i) {
        if (items[i]->getCodigo() == codigo) {
            return items[i];
        }
    }
    return nullptr;
}

void Tienda::escribirYMostrar(std::ofstream& out, const std::string& texto) const {
    std::cout << texto << "\n";
    out << texto << "\n";
}

bool Tienda::cargar(const std::string& archivoProductos) {
    std::ifstream in(archivoProductos);
    if (!in.is_open()) {
        return false;
    }

    std::string tipo;
    while (in >> tipo) {
        if (nItems >= MAX_ITEMS) break;

        if (tipo == "PRODUCTO") {
            std::string cod, nom, precioStr;
            int stock;
            in >> cod >> nom >> precioStr >> stock;
            Dinero d = Dinero::desdeTexto(precioStr);
            Producto* p = new Producto(cod, nom, d, stock, nProductos);
            items[nItems++] = p;
            productos[nProductos++] = p;

        } else if (tipo == "PERECIBLE") {
            std::string cod, nom, precioStr;
            int stock, dias;
            in >> cod >> nom >> precioStr >> stock >> dias;
            Dinero d = Dinero::desdeTexto(precioStr);
            Perecible* per = new Perecible(cod, nom, d, stock, nProductos, dias);
            items[nItems++] = per;
            productos[nProductos++] = per;

        } else if (tipo == "COMBO") {
            std::string cod, nom;
            int k;
            in >> cod >> nom >> k;
            Combo* c = new Combo(cod, nom);
            for (int i = 0; i < k; ++i) {
                std::string codComp;
                int cantComp;
                in >> codComp >> cantComp;
                Item* comp = buscarItem(codComp);
                if (comp != nullptr) {
                    c->agregar(comp, cantComp);
                }
            }
            items[nItems++] = c;
        }
    }

    in.close();
    return true;
}

bool Tienda::procesarPedidos(const std::string& archivoPedidos, std::ofstream& out) {
    std::ifstream in(archivoPedidos);
    if (!in.is_open()) {
        return false;
    }

    std::string palabraPedido;
    int numPedido = 0;

    while (in >> palabraPedido) {
        if (palabraPedido != "PEDIDO") continue;
        numPedido++;

        std::string cliente;
        int k;
        in >> cliente >> k;

        // Arreglo dinamico para las lineas del pedido
        LineaPedido* lineas = new LineaPedido[k];
        for (int i = 0; i < k; ++i) {
            in >> lineas[i].codigo >> lineas[i].cantidad;
        }

        // 1. Verificar que todos los codigos existan (en orden del pedido)
        bool errorNoExiste = false;
        std::string codInexistente = "";
        for (int i = 0; i < k; ++i) {
            if (buscarItem(lineas[i].codigo) == nullptr) {
                errorNoExiste = true;
                codInexistente = lineas[i].codigo;
                break;
            }
        }

        if (errorNoExiste) {
            std::ostringstream oss;
            oss << "Pedido " << numPedido << " (" << cliente << "): RECHAZADO no existe " << codInexistente;
            escribirYMostrar(out, oss.str());
            delete[] lineas;
            continue;
        }

        // Arreglo dinamico del tamano del numero de productos para demanda acumulada
        int* demanda = new int[nProductos];
        for (int i = 0; i < nProductos; ++i) {
            demanda[i] = 0;
        }

        // Calcular demanda total desplegando combos recursivamente
        for (int i = 0; i < k; ++i) {
            Item* it = buscarItem(lineas[i].codigo);
            it->agregarDemanda(demanda, lineas[i].cantidad);
        }

        // 2. Verificar perecibles vencidos (en orden de productos.txt)
        bool errorVencido = false;
        std::string codVencido = "";
        for (int i = 0; i < nProductos; ++i) {
            if (demanda[i] > 0 && productos[i]->vencido()) {
                errorVencido = true;
                codVencido = productos[i]->getCodigo();
                break;
            }
        }

        if (errorVencido) {
            std::ostringstream oss;
            oss << "Pedido " << numPedido << " (" << cliente << "): RECHAZADO vencido " << codVencido;
            escribirYMostrar(out, oss.str());
            delete[] demanda;
            delete[] lineas;
            continue;
        }

        // 3. Verificar stock suficiente (en orden de productos.txt)
        bool errorStock = false;
        std::string codSinStock = "";
        for (int i = 0; i < nProductos; ++i) {
            if (demanda[i] > productos[i]->getStock()) {
                errorStock = true;
                codSinStock = productos[i]->getCodigo();
                break;
            }
        }

        if (errorStock) {
            std::ostringstream oss;
            oss << "Pedido " << numPedido << " (" << cliente << "): RECHAZADO sin stock " << codSinStock;
            escribirYMostrar(out, oss.str());
            delete[] demanda;
            delete[] lineas;
            continue;
        }

        // Pedido valido: descontar stock y calcular monto total
        for (int i = 0; i < nProductos; ++i) {
            if (demanda[i] > 0) {
                productos[i]->vender(demanda[i]);
            }
        }

        Dinero totalPedido(0);
        for (int i = 0; i < k; ++i) {
            Item* it = buscarItem(lineas[i].codigo);
            totalPedido = totalPedido + (it->precio() * lineas[i].cantidad);
        }

        ingresos = ingresos + totalPedido;

        std::ostringstream oss;
        oss << "Pedido " << numPedido << " (" << cliente << "): ATENDIDO " << totalPedido;
        escribirYMostrar(out, oss.str());

        delete[] demanda;
        delete[] lineas;
    }

    in.close();
    return true;
}

void Tienda::ordenarMasVendidos(Producto** lista, int cant) const {
    // Ordenamiento por seleccion propio: mayor vendidos primero; empate por codigo ascendente
    for (int i = 0; i < cant - 1; ++i) {
        int mejor = i;
        for (int j = i + 1; j < cant; ++j) {
            if (lista[j]->getVendidos() > lista[mejor]->getVendidos()) {
                mejor = j;
            } else if (lista[j]->getVendidos() == lista[mejor]->getVendidos()) {
                if (lista[j]->getCodigo() < lista[mejor]->getCodigo()) {
                    mejor = j;
                }
            }
        }
        if (mejor != i) {
            Producto* temp = lista[i];
            lista[i] = lista[mejor];
            lista[mejor] = temp;
        }
    }
}

void Tienda::reporteFinal(std::ofstream& out) const {
    // 1. Ingresos
    {
        std::ostringstream oss;
        oss << "Ingresos: " << ingresos;
        escribirYMostrar(out, oss.str());
    }

    // 2. Mas vendidos
    escribirYMostrar(out, "Mas vendidos");
    Producto** vendidosLista = new Producto*[nProductos];
    int cantVendidos = 0;
    for (int i = 0; i < nProductos; ++i) {
        if (productos[i]->getVendidos() > 0) {
            vendidosLista[cantVendidos++] = productos[i];
        }
    }

    if (cantVendidos == 0) {
        escribirYMostrar(out, "ninguno");
    } else {
        ordenarMasVendidos(vendidosLista, cantVendidos);
        for (int i = 0; i < cantVendidos; ++i) {
            std::ostringstream oss;
            oss << (i + 1) << ". " << vendidosLista[i]->getNombre() << " " << vendidosLista[i]->getVendidos();
            escribirYMostrar(out, oss.str());
        }
    }
    delete[] vendidosLista;

    // 3. Agotados
    escribirYMostrar(out, "Agotados");
    int cantAgotados = 0;
    for (int i = 0; i < nProductos; ++i) {
        if (productos[i]->getStock() == 0) {
            std::ostringstream oss;
            oss << productos[i]->getCodigo() << " " << productos[i]->getNombre();
            escribirYMostrar(out, oss.str());
            cantAgotados++;
        }
    }
    if (cantAgotados == 0) {
        escribirYMostrar(out, "ninguno");
    }

    // 4. Combos
    escribirYMostrar(out, "Combos");
    int cantCombos = 0;
    for (int i = 0; i < nItems; ++i) {
        if (!items[i]->esProducto()) {
            std::ostringstream oss;
            oss << items[i]->getCodigo() << " " << items[i]->getNombre()
                << " " << items[i]->precio()
                << " disponibles=" << items[i]->disponibles();
            escribirYMostrar(out, oss.str());
            cantCombos++;
        }
    }
    if (cantCombos == 0) {
        escribirYMostrar(out, "ninguno");
    }
}
