#ifndef ORDENES_OPERACIONESORDENES_HPP
#define ORDENES_OPERACIONESORDENES_HPP
#include "utilidades/resultado.hpp"

class OrdenServicio;

class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    // Conteos sobre ordenes.bin (-1 si el archivo no se pudo leer)
    static int contarPorVehiculo(int idVehiculo);              // ordenes en cualquier estado
    static int contarAbiertasDeMecanico(int idMecanico);
    // RES_OK si el vehiculo tiene una orden ABIERTA (su ID queda en *idOrden), RES_ORDEN_NO_EXISTE si no tiene.
    static Resultado buscarAbiertaDeVehiculo(int idVehiculo, int* idOrden);

    static Resultado obtenerPorID(int id, OrdenServicio& out, long long* pos = nullptr);

    // escribe: 1) ordenes.bin (registro nuevo)  2) vehiculos.bin (kilometraje)
    static Resultado abrir(int idVehiculo, int idMecanico, int kilometraje, const char* descripcionFalla, int* idNueva);
    // escribe: 1) repuestos.bin (stock)  2) ordenes.bin (linea)  -> una interrupcion deja el stock MENOR al real
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
    // escribe: 1) ordenes.bin (quita la linea)  2) repuestos.bin (devuelve el stock)
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);
    // escribe: solo ordenes.bin
    static Resultado cerrar(int idOrden, float manoObra);
    // escribe: 1) ordenes.bin (estado ANULADA)  2) repuestos.bin (una escritura por linea)
    static Resultado anular(int idOrden);

    static Resultado listar(OrdenServicio* res, int max, int* cantidad, bool* hayMas);
    static Resultado listarPorEstado(const char* estado, OrdenServicio* res, int max, int* cantidad, bool* hayMas);
    static Resultado listarPorVehiculo(int idVehiculo, OrdenServicio* res, int max, int* cantidad, bool* hayMas);
};

#endif
