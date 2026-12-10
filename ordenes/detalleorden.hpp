#ifndef ORDENES_DETALLEORDEN_HPP
#define ORDENES_DETALLEORDEN_HPP
#include <cstddef>
#include <type_traits>

// Una linea del detalle de una orden. Vive DENTRO del registro de su orden (arreglo fijo).
class DetalleOrden {
public:
    DetalleOrden();
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);

    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;                       // precio historico: el vigente al agregar la linea
    float subtotal() const;                                // cantidad * precioUnitario

    bool setCantidad(int valor);                           // > 0
    bool sumarCantidad(int adicional);                     // adicional > 0 (acumular unidades)

    bool estaCompleto() const;
    static std::size_t tamanio();

private:
    int idRepuesto;
    int cantidad;
    float precioUnitario;
};

static_assert(sizeof(DetalleOrden) == 12, "DetalleOrden debe medir lo mismo que la estructura del Proyecto 2 (12 bytes)");
static_assert(std::is_trivially_copyable<DetalleOrden>::value, "DetalleOrden debe poder escribirse byte a byte");

#endif