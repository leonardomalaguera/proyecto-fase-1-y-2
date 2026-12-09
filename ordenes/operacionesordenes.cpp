#include "ordenes/operacionesordenes.hpp"
#include <cstring>
#include "persistencia/persistenciaentidades.hpp"
#include "ordenes/ordenservicio.hpp"


int contarOrdenesVehiculo(int idVehiculo) {
    int total = registrosFisicosOrdenes();
    if (total < 0) return -1;
    int n = 0;
    OrdenServicio o;
    for (int i = 1; i <= total; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) return -1;
        if (o.idVehiculo == idVehiculo) n++;
    }
    return n;
}

int contarOrdenesAbiertasMecanico(int idMecanico) {
    int total = registrosFisicosOrdenes();
    if (total < 0) return -1;
    int n = 0;
    OrdenServicio o;
    for (int i = 1; i <= total; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) return -1;
        if (o.idMecanico == idMecanico && esEstado(&o, "ABIERTA")) n++;
    }
    return n;
}

// RES_OK si el vehiculo tiene una orden ABIERTA
// RES_ORDEN_NO_EXISTE si no tiene ninguna, RES_ERROR_ARCHIVO si falla la lectura.
Resultado buscarOrdenAbiertaDeVehiculo(int idVehiculo, int* idOrden) {
    int total = registrosFisicosOrdenes();
    if (total < 0) return RES_ERROR_ARCHIVO;
    OrdenServicio o;
    for (int i = 1; i <= total; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (o.idVehiculo == idVehiculo && esEstado(&o, "ABIERTA")) {
            if (idOrden) *idOrden = o.id;
            return RES_OK;
        }
    }
    return RES_ORDEN_NO_EXISTE;
}