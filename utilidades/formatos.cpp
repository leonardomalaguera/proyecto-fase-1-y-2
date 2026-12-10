#include "utilidades/formatos.hpp"
#include <cstring>
#include <cctype>
#include <cstdio>

std::string Formatos::fechaHora(std::time_t t) {
    struct tm* l = std::localtime(&t);
    if (!l) return "-";
    char buf[24];
    std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", l);
    return buf;
}

void Formatos::fechaActual(char* out) {
    std::time_t t = std::time(nullptr);
    struct tm* l = std::localtime(&t);
    std::strftime(out, 11, "%Y-%m-%d", l);
}

std::string Formatos::moneda(float v) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.2f", v);
    return buf;
}

int Formatos::largoUtf8(const char* s) {
    int n = 0;
    for (; *s; ++s) if ((static_cast<unsigned char>(*s) & 0xC0) != 0x80) n++;
    return n;
}

// Devuelve s ocupando exactamente 'ancho' caracteres (cuenta caracteres UTF-8, no bytes)
std::string Formatos::pad(const char* s, int ancho, bool derecha) {
    std::string r;
    int n = 0;
    const char* p = s;
    while (*p && n < ancho) {
        unsigned char c = static_cast<unsigned char>(*p);
        std::size_t len = 1;
        if (c >= 0xF0) len = 4; else if (c >= 0xE0) len = 3; else if (c >= 0xC0) len = 2;
        std::size_t resto = std::strlen(p);
        if (len > resto) len = resto;
        r.append(p, len);
        p += len;
        n++;
    }
    int relleno = ancho - n;
    if (relleno < 0) relleno = 0;
    if (derecha) return std::string(relleno, ' ') + r;
    return r + std::string(relleno, ' ');
}

std::string Formatos::celda(const char* s, int ancho, bool derecha) {
    return " " + pad(s, ancho - 2, derecha) + " ";
}

std::string Formatos::repetir(const char* s, int n) {
    std::string r;
    for (int i = 0; i < n; i++) r += s;
    return r;
}

std::string Formatos::lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n) {
    std::string r = izq;
    for (int i = 0; i < n; i++) {
        r += repetir("-", w[i]);
        if (i < n - 1) r += med;
    }
    return r + der + "\n";
}

bool Formatos::igualIgnorandoCase(const std::string& a, const char* b) {
    if (a.size() != std::strlen(b)) return false;
    for (std::size_t i = 0; i < a.size(); i++)
        if (std::toupper(static_cast<unsigned char>(a[i])) != std::toupper(static_cast<unsigned char>(b[i]))) return false;
    return true;
}

bool Formatos::contieneIgnorandoCase(const char* t, const char* sub) {
    std::size_t n = std::strlen(t), m = std::strlen(sub);
    if (m == 0) return true;
    if (m > n) return false;
    for (std::size_t i = 0; i + m <= n; i++) {
        std::size_t j = 0;
        while (j < m && std::tolower(static_cast<unsigned char>(t[i + j])) == std::tolower(static_cast<unsigned char>(sub[j]))) j++;
        if (j == m) return true;
    }
    return false;
}

void Formatos::aMayusculas(char* s) {
    for (; *s; ++s) *s = static_cast<char>(std::toupper(static_cast<unsigned char>(*s)));
}

void Formatos::aMayusculas(std::string& s) {
    for (std::size_t i = 0; i < s.size(); i++) s[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[i])));
}

void Formatos::copiar(char* dest, const char* src, int n) {
    std::strncpy(dest, src, n - 1);
    dest[n - 1] = '\0';
}
