#include "Dinero.h"

Dinero::Dinero(long long c) : cent(c) {}

long long Dinero::getCentimos() const {
    return cent;
}

Dinero Dinero::desdeTexto(const std::string& s) {
    long long soles = 0;
    long long centimos = 0;
    bool enDecimales = false;
    int digitosDec = 0;

    for (size_t i = 0; i < s.length(); ++i) {
        char c = s[i];
        if (c == '.') {
            enDecimales = true;
        } else if (c >= '0' && c <= '9') {
            int digito = c - '0';
            if (!enDecimales) {
                soles = soles * 10 + digito;
            } else {
                if (digitosDec == 0) {
                    centimos += digito * 10;
                    digitosDec++;
                } else if (digitosDec == 1) {
                    centimos += digito;
                    digitosDec++;
                }
            }
        }
    }
    return Dinero(soles * 100 + centimos);
}

Dinero Dinero::operator+(const Dinero& otro) const {
    return Dinero(this->cent + otro.cent);
}

Dinero Dinero::operator*(int k) const {
    return Dinero(this->cent * k);
}

bool Dinero::operator==(const Dinero& otro) const {
    return this->cent == otro.cent;
}

bool Dinero::operator<(const Dinero& otro) const {
    return this->cent < otro.cent;
}

Dinero Dinero::porcentaje(int pct) const {
    return Dinero((this->cent * pct) / 100);
}

std::ostream& operator<<(std::ostream& os, const Dinero& d) {
    long long c = d.getCentimos();
    long long soles = c / 100;
    long long rem = c % 100;
    if (rem < 0) rem = -rem;

    os << "S/ " << soles << ".";
    if (rem < 10) {
        os << "0";
    }
    os << rem;
    return os;
}
