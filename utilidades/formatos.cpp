#include "utilidades/formatos.hpp"
#include <cstring>
#include <iomanip>
#include <ctime>

void copiar(char* dest, const char* src, int n) {
    strncpy(dest, src, n - 1);
    dest[n - 1] = '\0';
}

void aMayusculas(char* s) {
    for (; *s; ++s) *s = (char)toupper((unsigned char)*s);
}

void fechaActual(char* out) {
    time_t t = time(nullptr);
    struct tm* l = localtime(&t);
    strftime(out, 11, "%Y-%m-%d", l);
}
