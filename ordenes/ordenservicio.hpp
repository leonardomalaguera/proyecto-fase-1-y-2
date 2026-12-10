#ifndef ORDENES_ORDENSERVICIO_HPP
#define ORDENES_ORDENSERVICIO_HPP
#include "detalleorden.hpp"

#include <cstddef>
#include <ctime>
#include <type_traits>


// Resultado de las operaciones de la orden que pueden fallar por mas de una causa.
enum class ResultadoOrden {
    OK,
    ESTADO_INVALIDO,     // la orden no esta en un estado que permita la operacion
    DATO_INVALIDO,
    LIMITE_LINEAS,       // ya tiene MAX_DETALLES lineas
    LINEA_NO_EXISTE,     // el repuesto no esta en la orden
    ORDEN_VACIA          // cerrar sin lineas y sin mano de obra
};

// Una orden de servicio con su detalle. Como las lineas forman parte del registro, TODAS las reglas
// de las lineas (acumular, quitar, limite, total con precios historicos) viven en esta clase.
class OrdenServicio {
public:
    static constexpr int MAX_DETALLES = 20;                // lineas por orden

    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                  const char* descripcionFalla, const char* fechaApertura);   // nace ABIERTA

    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int getKilometrajeIngreso() const;
    float getManoObra() const;
    int getNumDetalles() const;
    DetalleOrden getDetalle(int indice) const;             // copia de la linea (vacia si el indice no es valido)
    bool estaEliminado() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;

    // ---- reglas de las lineas ----
    int buscarLinea(int idRepuesto) const;                 // indice de la linea o -1
    ResultadoOrden agregarLinea(int idRepuesto, int cantidad, float precioVigente);   // acumula si ya existe
    ResultadoOrden quitarLinea(int idRepuesto, int& cantidadDevuelta);                // quita la linea completa
    float calcularSubtotalRepuestos() const;               // suma de cantidad * precio historico
    float calcularTotal() const;                           // mano de obra + subtotal de repuestos

    // ---- transiciones de estado ----
    ResultadoOrden cerrar(float manoObra, const char* fechaCierre);   // solo ABIERTA
    ResultadoOrden anular();                                          // solo ABIERTA o CERRADA

    bool estaCompleto() const;
    static std::size_t tamanio();

private:
    friend class GestorArchivos;
    void asignarIdentidad(int idNuevo, std::time_t ahora);
    void actualizarModificacion(std::time_t ahora);
    void marcarComoEliminado();

    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];                                       // "ABIERTA", "CERRADA" o "ANULADA"
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden detalles[MAX_DETALLES];                   // arreglo FIJO: el registro siempre mide lo mismo
    int numDetalles;
    bool eliminado;                                        // las ordenes no se eliminan: siempre false
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

static_assert(sizeof(OrdenServicio) == 520, "OrdenServicio debe medir lo mismo que la estructura del Proyecto 2 (520 bytes)");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe poder escribirse byte a byte");

#endif
