#include "ordenes/operacionesordenes.hpp"
#include <cstring>
#include "persistencia/persistenciaentidades.hpp"
#include "ordenes/ordenservicio.hpp"
#include "utilidades/validaciones.hpp"
#include "vehiculos/operacionesvehiculos.hpp"
#include "utilidades/formatos.hpp"
#include "utilidades/constantes.hpp"
#include "repuestos/operacionesrepuestos.hpp"
#include "mecanicos/operacionesmecanicos.hpp"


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

Resultado obtenerOrdenPorID(int id, OrdenServicio& out, long long* pos) {
    return mapear(leerOrdenPorID(id, out, pos), RES_ORDEN_NO_EXISTE);
}

static int indiceDetalle(const OrdenServicio& o, int idRepuesto) {
    for (int i = 0; i < o.numDetalles; i++)
        if (o.detalles[i].idRepuesto == idRepuesto) return i;
    return -1;
}

float calcularSubtotalRepuestos(const OrdenServicio* o) {
    float t = 0;
    for (int i = 0; i < o->numDetalles; i++)
        t += o->detalles[i].cantidad * o->detalles[i].precioUnitario;
    return t;
}

float calcularTotalOrden(const OrdenServicio* o) {
    return o->manoObra + calcularSubtotalRepuestos(o);
}

// Orden de escritura: 1) ordenes.bin (registro nuevo)  2) vehiculos.bin (kilometraje)
Resultado abrirOrden(int idVehiculo, int idMecanico, int kilometraje, const char* descripcionFalla, int* idNueva) {
    Vehiculo v;
    Resultado r = obtenerVehiculoPorID(idVehiculo, v);
    if (r != RES_OK) return r;                         // no existe, eliminado o error de archivo
    Mecanico m;
    r = obtenerMecanicoPorID(idMecanico, m);
    if (r != RES_OK) return r;                         // no existe, dado de baja o error de archivo
    if (kilometraje < 0 || vacio(descripcionFalla) || strlen(descripcionFalla) >= sizeof(((OrdenServicio*)0)->descripcionFalla))
        return RES_DATO_INVALIDO;
    int idAbierta;
    r = buscarOrdenAbiertaDeVehiculo(idVehiculo, &idAbierta);
    if (r == RES_OK) return RES_VEHICULO_CON_ORDEN_ABIERTA;
    if (r != RES_ORDEN_NO_EXISTE) return r;
    int abiertas = contarOrdenesAbiertasMecanico(idMecanico);
    if (abiertas < 0) return RES_ERROR_ARCHIVO;
    if (abiertas >= MAX_ORDENES_ABIERTAS_MECANICO) return RES_MECANICO_SATURADO;
    if (kilometraje < v.kilometraje) return RES_KM_MENOR;

    OrdenServicio nueva;
    memset(&nueva, 0, sizeof nueva);
    nueva.idVehiculo = idVehiculo;
    nueva.idMecanico = idMecanico;
    fechaActual(nueva.fechaApertura);
    nueva.fechaCierre[0] = '\0';
    copiar(nueva.estado, "ABIERTA", sizeof nueva.estado);
    copiar(nueva.descripcionFalla, descripcionFalla, sizeof nueva.descripcionFalla);
    nueva.kilometrajeIngreso = kilometraje;
    nueva.manoObra = 0;
    nueva.numDetalles = 0;
    if (guardarOrden(nueva) != ARCH_OK) return RES_ERROR_ARCHIVO;
    v.kilometraje = kilometraje;
    if (sobrescribirVehiculo(v) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNueva) *idNueva = nueva.id;
    return RES_OK;
}

// Agregar repuesto. Orden de escritura: 1) repuestos.bin (stock)  2) ordenes.bin (linea de detalle)
Resultado agregarRepuestoAOrden(int idOrden, int idRepuesto, int cantidad) {
    OrdenServicio o;
    Resultado r = obtenerOrdenPorID(idOrden, o);  
    if (r != RES_OK) return r;
    if (!esEstado(&o, "ABIERTA")) return RES_ESTADO_INVALIDO;
    Repuesto rep;
    r = obtenerRepuestoPorID(idRepuesto, rep);
    if (r != RES_OK) return r;                         // no existe, eliminado o error de archivo
    if (cantidad <= 0) return RES_DATO_INVALIDO;
    if (rep.stock < cantidad) return RES_STOCK_INSUFICIENTE;

    int idx = indiceDetalle(o, idRepuesto);
    if (idx >= 0) {
        o.detalles[idx].cantidad += cantidad;          // acumula en la linea existente
    } else {
        if (o.numDetalles >= MAX_DETALLES) return RES_LIMITE_DETALLES;
        o.detalles[o.numDetalles].idRepuesto = idRepuesto;
        o.detalles[o.numDetalles].cantidad = cantidad;
        o.detalles[o.numDetalles].precioUnitario = rep.precio;   // precio historico congelado
        o.numDetalles++;
    }
    rep.stock -= cantidad;
    if (sobrescribirRepuesto(rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (sobrescribirOrden(o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

// Quitar repuesto. Orden de escritura: 1) ordenes.bin (se quita la linea)  2) repuestos.bin (stock vuelve)
Resultado quitarRepuestoDeOrden(int idOrden, int idRepuesto) {
    OrdenServicio o;
    Resultado r = obtenerOrdenPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!esEstado(&o, "ABIERTA")) return RES_ESTADO_INVALIDO;
    int idx = indiceDetalle(o, idRepuesto);
    if (idx < 0) return RES_REPUESTO_NO_EN_ORDEN;
    Repuesto rep;
    r = obtenerRepuestoPorID(idRepuesto, rep);
    if (r == RES_REPUESTO_NO_EXISTE || r == RES_ERROR_ARCHIVO) return r;
    int devueltas = o.detalles[idx].cantidad;
    for (int i = idx; i < o.numDetalles - 1; i++) o.detalles[i] = o.detalles[i + 1];   
    o.numDetalles--;
    memset(&o.detalles[o.numDetalles], 0, sizeof(DetalleOrden));                      // limpia la ranura libre
    if (sobrescribirOrden(o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    rep.stock += devueltas;
    if (sobrescribirRepuesto(rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado cerrarOrden(int idOrden, float manoObra) {
    OrdenServicio o;
    Resultado r = obtenerOrdenPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!esEstado(&o, "ABIERTA")) return RES_ESTADO_INVALIDO;
    if (manoObra < 0) return RES_DATO_INVALIDO;
    if (o.numDetalles == 0 && manoObra <= 0) return RES_ORDEN_VACIA;
    o.manoObra = manoObra;
    copiar(o.estado, "CERRADA", sizeof o.estado);
    fechaActual(o.fechaCierre);
    if (sobrescribirOrden(o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

// Anular. Orden de escritura: 1) ordenes.bin (estado ANULADA)  2) repuestos.bin (una escritura por linea)
Resultado anularOrden(int idOrden) {
    OrdenServicio o;
    Resultado r = obtenerOrdenPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!esEstado(&o, "ABIERTA") && !esEstado(&o, "CERRADA")) return RES_ESTADO_INVALIDO;
    for (int i = 0; i < o.numDetalles; i++) {          // validar que todos los repuestos existan
        Repuesto rep;
        r = obtenerRepuestoPorID(o.detalles[i].idRepuesto, rep);
        if (r == RES_REPUESTO_NO_EXISTE || r == RES_ERROR_ARCHIVO) return r;
    }
    copiar(o.estado, "ANULADA", sizeof o.estado);
    if (sobrescribirOrden(o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    for (int i = 0; i < o.numDetalles; i++) {
        Repuesto rep;
        if (leerRepuestoPorID(o.detalles[i].idRepuesto, rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
        rep.stock += o.detalles[i].cantidad;
        if (sobrescribirRepuesto(rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
    }
    return RES_OK;
}

static Resultado listarOrdenesFiltrado(int modo, const char* estado, int idVehiculo,
                                       OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int total = registrosFisicosOrdenes();
    if (total < 0) return RES_ERROR_ARCHIVO;
    OrdenServicio o;
    for (int i = 1; i <= total; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (modo == 1 && !esEstado(&o, estado)) continue;
        if (modo == 2 && o.idVehiculo != idVehiculo) continue;
        if (*cantidad >= max) { *hayMas = true; break; }
        res[(*cantidad)++] = o;
    }
    return RES_OK;
}

Resultado listarOrdenes(OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    return listarOrdenesFiltrado(0, nullptr, 0, res, max, cantidad, hayMas);
}
Resultado listarOrdenesPorEstado(const char* estado, OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    return listarOrdenesFiltrado(1, estado, 0, res, max, cantidad, hayMas);
}
Resultado listarOrdenesPorVehiculo(int idVehiculo, OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    return listarOrdenesFiltrado(2, nullptr, idVehiculo, res, max, cantidad, hayMas);
}