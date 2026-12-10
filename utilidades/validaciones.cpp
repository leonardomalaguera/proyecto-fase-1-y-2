#include "utilidades/validaciones.hpp"
#include <cstring>
#include <cctype>


bool Validaciones::vacio(const char* s) {
   if (!s) return true;
   for (; *s; ++s) {
    if(!std::isspace(static_cast<unsigned char>(*s)))  return false;
   }
   return true;
    }

    bool Validaciones::noVacio(const char* s) {
    return !vacio(s);
}

bool Validaciones::cabeEnBuffer(const char* s, std::size_t tamBuffer) {
    if (!s || tamBuffer == 0) return false;
    return std::strlen(s) < tamBuffer;
}

bool Validaciones::fechaValida(const char* f) {
    if (!f || std::strlen(f) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (f[i] != '-') return false;
        } else if (!std::isdigit(static_cast<unsigned char>(f[i]))) {
            return false;
        }
    }
    int a = (f[0] - '0') * 1000 + (f[1] - '0') * 100 + (f[2] - '0') * 10 + (f[3] - '0');
    int m = (f[5] - '0') * 10 + (f[6] - '0');
    int d = (f[8] - '0') * 10 + (f[9] - '0');
    if (a < 1900 || m < 1 || m > 12 || d < 1) return false;
    int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bisiesto = (a % 4 == 0 && a % 100 != 0) || (a % 400 == 0);
    int maxDia = dias[m - 1];
    if (m == 2 && bisiesto) maxDia = 29;
    return d <= maxDia;
}

bool Validaciones::cedulaValida(const char* c) {
    if (!c) return false;
    std::size_t n = std::strlen(c), i = 0;
    if (n >= 2 && c[1] == '-') {
        char p = static_cast<char>(std::toupper(static_cast<unsigned char>(c[0])));
        if (p == 'V' || p == 'E' || p == 'J') i = 2;
        else return false;
    }
    if (i >= n) return false;
    for (; i < n; i++) {
        if (!std::isdigit(static_cast<unsigned char>(c[i]))) return false;
    }
    return true;
}

bool Validaciones::placaValida(const char* p) {
    if (!p) return false;
    std::size_t n = std::strlen(p);
    if (n < 6 || n > 7) return false;
    for (std::size_t i = 0; i < n; i++) {
        if (!std::isalnum(static_cast<unsigned char>(p[i]))) return false;
    }
    return true;
}

bool Validaciones::especialidadValida(const char* e) {
    if (!e) return false;
    return std::strcmp(e, "MOTOR") == 0 ||
           std::strcmp(e, "FRENOS") == 0 ||
           std::strcmp(e, "ELECTRICIDAD") == 0 ||
           std::strcmp(e, "SUSPENSION") == 0 ||
           std::strcmp(e, "GENERAL") == 0;
}