#ifndef MECANICOS_MECANICO_HPP
#define MECANICOS_MECANICO_HPP
#include <ctime>
#include <cstddef>
#include <type_traits>

class Mecanico {
public:
    Mecanico();
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);

    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool estaEliminado() const;                            // true = dado de baja
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    // La cedula, el ID y la fecha de creacion no tienen setter publico.
    bool setNombre(const char* valor);
    bool setEspecialidad(const char* valor);               // solo valores permitidos
    bool setFechaIngreso(const char* valor);               // YYYY-MM-DD valida

    bool estaCompleto() const;
    static std::size_t tamanio();

private:
    friend class GestorArchivos;
    void asignarIdentidad(int idNuevo, std::time_t ahora);
    void actualizarModificacion(std::time_t ahora);
    void marcarComoEliminado();
    bool fijarCedula(const char* valor);

    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

static_assert(sizeof(Mecanico) == 176, "Mecanico debe medir lo mismo que la estructura del Proyecto 2 (176 bytes)");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe poder escribirse byte a byte");

#endif