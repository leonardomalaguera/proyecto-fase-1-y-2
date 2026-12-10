#include "utilidades/formatos.hpp"
#include <cstring>
#include <cctype>
#include <cstdio>

void Formatos::copiar(char* dest, const char* src, int n) {
  if(!dest || n <= 0) return;
  if(!src) {
    dest[0] = '\0';
    return;
  }

void Formatos::aMayusculas(char* s) {
    if (!s) return;
    for (; *s; ++s) {
        *s = static_cast<char>(std::toupper(static_cast<unsigned char>(*s)));
    }
}

void Formatos::fechaActual(char* out) {
    if (!out) return;
    std::time_t t = std::time(nullptr);
    std::tm* l = std::localtime(&t);
    if (l && std::strftime(out, 11, "%Y-%m-%d", l) > 0) {}
    else out[0] = '\0';
}

bool Formatos::contieneIgnorandoCase(const char* t, const char* sub) {
    if (!t || !sub) return false;
    std::size_t n = std::strlen(t), m = std::strlen(sub);
    if (m == 0) return true;
    if (m > n) return false;
    for (std::size_t i = 0; i + m <= n; i++) {
        std::size_t j = 0;
        while (j < m && std::tolower(static_cast<unsigned char>(t[i + j])) ==
                          std::tolower(static_cast<unsigned char>(sub[j]))) {
            j++;
        }
        if (j == m) return true;
    }
    return false;
}

bool Formatos::igualIgnorandoCase(const std::string& a, const char* b) {
    if (!b) return false;
    if (a.size() != std::strlen(b)) return false;
    for (std::size_t i = 0; i < a.size(); i++) {
        if (std::toupper(static_cast<unsigned char>(a[i])) !=
            std::toupper(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

int Formatos::largoUtf8(const char* s) {
    if (!s) return 0;
    int n = 0;
    for (; *s; ++s) {
        if ((static_cast<unsigned char>(*s) & 0xC0) != 0x80) n++;
    }
    return n;
}

std::string Formatos::repetir(const char* s, int n) {
    std::string out;
    if (!s || n <= 0) return out;
    out.reserve(std::strlen(s) * static_cast<std::size_t>(n));
    for (int i = 0; i < n; i++) out += s;
    return out;
}

std::string Formatos::pad(const char* s, int ancho, bool derecha) {
    std::string r;
    if (!s || ancho <= 0) return derecha ? std::string(ancho > 0 ? ancho : 0, ' ') : std::string();
    int n = 0;
    const char* p = s;
    while (*p && n < ancho) {
        unsigned char c = static_cast<unsigned char>(*p);
        std::size_t len = 1;
        if (c >= 0xF0) len = 4;
        else if (c >= 0xE0) len = 3;
        else if (c >= 0xC0) len = 2;
        std::size_t resto = std::strlen(p);
        if (len > resto) len = resto;
        r.append(p, len);
        p += len;
        n++;
    }
    int relleno = ancho - n;
    if (relleno < 0) relleno = 0;
    if (derecha) return std::string(static_cast<std::size_t>(relleno), ' ') + r;
    return r + std::string(static_cast<std::size_t>(relleno), ' ');
}

std::string Formatos::celda(const char* s, int ancho, bool derecha) {
    int interior = ancho - 2;
    if (interior < 0) interior = 0;
    return " " + pad(s, interior, derecha) + " ";
}

std::string Formatos::lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n) {
    std::string out = izq ? izq : "";
    for (int i = 0; i < n; i++) {
        int colW = (w && w[i] > 0) ? w[i] : 0;
        out += repetir("-", colW);
        if (i < n - 1 && med) out += med;
    }
    if (der) out += der;
    return out;
}

std::string Formatos::moneda(float v) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.2f", v);
    return std::string(buf);
}

std::string Formatos::fechaHora(std::time_t t) {
    char buf[24];
    std::tm* l = std::localtime(&t);
    if (l && std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", l) > 0) {
        return std::string(buf);
    }
    return "-";
}
}