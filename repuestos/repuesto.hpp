#ifndef REPUESTOS_REPUESTO_HPP
#define REPUESTOS_REPUESTO_HPP
#include <cstddef>
#include <type_traits>
#include <ctime>

class Repuesto {
public:
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca, float precio, int stock, int stockMinimo);

    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    // El codigo, el ID y la fecha de creacion no tienen setter publico.
    bool setNombre(const char* valor);
    bool setMarca(const char* valor);
    bool setPrecio(float valor);                           // > 0
    bool setStock(int valor);                              // >= 0
    bool setStockMinimo(int valor);                        // >= 0

    bool agregarStock(int cantidad);                       // cantidad > 0
    bool descontarStock(int cantidad);                     // cantidad > 0 y no mayor al stock disponible
    bool estaBajoStock() const;                            // stock <= stockMinimo

    bool estaCompleto() const;
    static std::size_t tamanio();

private:
    friend class GestorArchivos;
    void asignarIdentidad(int idNuevo, std::time_t ahora);
    void actualizarModificacion(std::time_t ahora);
    void marcarComoEliminado();
    bool fijarCodigo(const char* valor);

    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

static_assert(sizeof(Repuesto) == 208, "Repuesto debe medir lo mismo que la estructura del Proyecto 2 (208 bytes)");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Repuesto debe poder escribirse byte a byte");

#endif
