#ifndef UTILIDADES_VALIDACIONES_HPP
#define UTILIDADES_VALIDACIONES_HPP
#include <cstddef>

class Validaciones {
public:
       Validaciones() = delete;

    static bool vacio(const char* s);
    static bool noVacio(const char* s);
    static bool cabeEnBuffer(const char* s, std::size_t tamBuffer);
    static bool fechaValida(const char* f);
    static bool cedulaValida(const char* c);
    static bool placaValida(const char* p);
    static bool especialidadValida(const char* e);

    template <typename T>
    static bool enRango(T valor, T minVal, T maxVal) {
        return valor >= minVal && valor <= maxVal;
    }

    template <typename T>
    static bool mayorQue(T valor, T limite) {
        return valor > limite;
    }

    template <typename T>
    static bool mayorOIgual(T valor, T limite) {
        return valor >= limite;
    }


};

#endif // UTILIDADES_VALIDACIONES_HPP