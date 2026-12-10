#ifndef UTILIDADES_FORMATOS_HPP
#define UTILIDADES_FORMATOS_HPP

#include <cstddef>
#include <ctime>
#include <string>

class Formatos {
public:
    Formatos() = delete;

    static void copiar(char* dest, const char* src, int n);
    static void aMayusculas(char* s);
    static void fechaActual(char* out);
    static bool contieneIgnorandoCase(const char* t, const char* sub);
    static bool igualIgnorandoCase(const std::string& a, const char* b);
    static int largoUtf8(const char* s);
    static std::string repetir(const char* s, int n);
    static std::string pad(const char* s, int ancho, bool derecha = false);
    static std::string celda(const char* s, int ancho, bool derecha = false);
    static std::string lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n);
    static std::string moneda(float v);
    static std::string fechaHora(std::time_t t);
};

#endif // UTILIDADES_FORMATOS_HPP
