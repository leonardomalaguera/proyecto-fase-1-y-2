#ifndef TALLER_TALLER_HPP
#define TALLER_TALLER_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

// Datos del taller (un unico registro en taller.bin, sin header).
class Taller {
public:
    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);

    bool estaCompleto() const;
    static std::size_t tamanio();

private:
    friend class GestorArchivos;
    void inicializarFechas(std::time_t ahora);

    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

static_assert(sizeof(Taller) == 360, "Taller debe medir lo mismo que la estructura del Proyecto 2 (360 bytes)");
static_assert(std::is_trivially_copyable<Taller>::value, "Taller debe poder escribirse byte a byte");

#endif
