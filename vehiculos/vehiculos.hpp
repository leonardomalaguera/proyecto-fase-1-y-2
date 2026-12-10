#ifndef VEHICULOS_VEHICULOS_HPP
#define VEHICULOS_VEHICULOS_HPP
#include <cstddef>
#include <ctime>
#include <type_traits>

class Vehiculo {
public:
    static constexpr int ANIO_MIN = 1950;
    static constexpr int ANIO_MAX = 2027;

    Vehiculo();                                            // estado conocido: vacio, ceros, eliminado = false
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
             const char* nombrePropietario, const char* cedulaPropietario, const char* telefonoPropietario);

    // getters (no modifican el objeto)
    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    // setters con validacion: retornan false y conservan el valor anterior si el dato no es valido.
    // La placa, el ID y la fecha de creacion NO tienen setter publico.
    bool setMarca(const char* valor);
    bool setModelo(const char* valor);
    bool setAnio(int valor);                               // ANIO_MIN..ANIO_MAX
    bool setKilometraje(int valor);                        // >= 0
    bool setNombrePropietario(const char* valor);
    bool setCedulaPropietario(const char* valor);
    bool setTelefonoPropietario(const char* valor);

    bool estaCompleto() const;                             // todos los datos obligatorios presentes y validos
    static std::size_t tamanio();                          // tamano en bytes del registro en disco

private:
    friend class GestorArchivos;                           // unico autorizado a tocar identidad y estado
    void asignarIdentidad(int idNuevo, std::time_t ahora);
    void actualizarModificacion(std::time_t ahora);
    void marcarComoEliminado();
    bool fijarPlaca(const char* valor);

    // Atributos: mismo orden y tipos que la estructura del Proyecto 2 (formato binario identico).
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

// Compatibilidad binaria: si alguna falla, el programa NO compila.
static_assert(sizeof(Vehiculo) == 288, "Vehiculo debe medir lo mismo que la estructura del Proyecto 2 (288 bytes)");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Vehiculo debe poder escribirse byte a byte");

#endif // VEHICULOS_VEHICULOS_HPP