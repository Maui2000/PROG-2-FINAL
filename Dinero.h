#ifndef DINERO_H
#define DINERO_H

#include <iostream>
#include <string>

class Dinero {
private:
    long long cent;

public:
    Dinero(long long c = 0);
    long long getCentimos() const;

    static Dinero desdeTexto(const std::string& s);

    Dinero operator+(const Dinero& otro) const;
    Dinero operator*(int k) const;
    bool operator==(const Dinero& otro) const;
    bool operator<(const Dinero& otro) const;

    // Metodo auxiliar para porcentajes enteros descartando fracciones
    Dinero porcentaje(int pct) const;
};

std::ostream& operator<<(std::ostream& os, const Dinero& d);

#endif
