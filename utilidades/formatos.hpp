#ifndef UTILIDADES_FORMATOS_HPP
#define UTILIDADES_FORMATOS_HPP

#include <cstddef>
#include <ctime>
#include <string>

class Formatos {
public:
    Formatos() = delete;

    // fechas
    static std::string fechaHora(std::time_t t);        // "AAAA-MM-DD HH:MM" ("-" si no se puede convertir)
    static void fechaActual(char* out11);               // escribe "AAAA-MM-DD" (11 bytes con el '\0')
    // numeros
    static std::string moneda(float valor);             // dos decimales
    // texto
    static int largoUtf8(const char* s);                // cuenta caracteres, no bytes
    static std::string pad(const char* s, int ancho, bool derecha);
    static std::string celda(const char* s, int ancho, bool derecha = false);
    static std::string lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n);
    static std::string repetir(const char* s, int n);
    // comparaciones y copias
    static bool igualIgnorandoCase(const std::string& a, const char* b);
    static bool contieneIgnorandoCase(const char* texto, const char* sub);
    static void aMayusculas(char* s);
    static void aMayusculas(std::string& s);
    static void copiar(char* dest, const char* src, int n);   // copia truncando y garantizando el '\0'
};

#endif

