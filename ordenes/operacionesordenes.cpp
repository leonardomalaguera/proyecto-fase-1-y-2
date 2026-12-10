#include "ordenes/OperacionesOrdenes.hpp"

#include <cstring>

#include "mecanicos/Mecanico.hpp"
#include "mecanicos/OperacionesMecanicos.hpp"
#include "ordenes/OrdenServicio.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "repuestos/Repuesto.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"
#include "vehiculos/Vehiculos.hpp"

namespace {
// Traduce el resultado de la clase OrdenServicio al codigo de negocio
Resultado aResultado(ResultadoOrden r) {
    switch (r) {
        case ResultadoOrden::OK: return RES_OK;
        case ResultadoOrden::ESTADO_INVALIDO: return RES_ESTADO_INVALIDO;
        case ResultadoOrden::DATO_INVALIDO: return RES_DATO_INVALIDO;
        case ResultadoOrden::LIMITE_LINEAS: return RES_LIMITE_DETALLES;
        case ResultadoOrden::LINEA_NO_EXISTE: return RES_REPUESTO_NO_EN_ORDEN;
        case ResultadoOrden::ORDEN_VACIA: return RES_ORDEN_VACIA;
    }
    return RES_DATO_INVALIDO;
}
}

int OperacionesOrdenes::contarPorVehiculo(int idVehiculo) {
    int n = 0;
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (o.getIdVehiculo() == idVehiculo) n++;
        return true;
    });
    return e == ARCH_OK ? n : -1;
}

int OperacionesOrdenes::contarAbiertasDeMecanico(int idMecanico) {
    int n = 0;
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (o.getIdMecanico() == idMecanico && o.estaAbierta()) n++;
        return true;
    });
    return e == ARCH_OK ? n : -1;
}

Resultado OperacionesOrdenes::buscarAbiertaDeVehiculo(int idVehiculo, int* idOrden) {
    bool hallada = false;
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (o.getIdVehiculo() == idVehiculo && o.estaAbierta()) {
            if (idOrden) *idOrden = o.getId();
            hallada = true;
            return false;
        }
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    return hallada ? RES_OK : RES_ORDEN_NO_EXISTE;
}

Resultado OperacionesOrdenes::obtenerPorID(int id, OrdenServicio& out, long long* pos) {
    EstadoArchivo e = GestorArchivos::leerPorID<OrdenServicio>(RUTA_ORDENES, id, out, pos);
    if (e == ARCH_ID_INEXISTENTE) return RES_ORDEN_NO_EXISTE;
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesOrdenes::abrir(int idVehiculo, int idMecanico, int kilometraje, const char* descripcionFalla, int* idNueva) {
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorID(idVehiculo, v);
    if (r != RES_OK) return r;                             // no existe, eliminado o error de archivo
    Mecanico m;
    r = OperacionesMecanicos::obtenerPorID(idMecanico, m);
    if (r != RES_OK) return r;                             // no existe, dado de baja o error de archivo
    char hoy[11];
    Formatos::fechaActual(hoy);
    OrdenServicio nueva(idVehiculo, idMecanico, kilometraje, descripcionFalla, hoy);
    if (!nueva.estaCompleto()) return RES_DATO_INVALIDO;
    int idAbierta;
    r = buscarAbiertaDeVehiculo(idVehiculo, &idAbierta);
    if (r == RES_OK) return RES_VEHICULO_CON_ORDEN_ABIERTA;
    if (r != RES_ORDEN_NO_EXISTE) return r;
    int abiertas = contarAbiertasDeMecanico(idMecanico);
    if (abiertas < 0) return RES_ERROR_ARCHIVO;
    if (abiertas >= MAX_ORDENES_ABIERTAS_MECANICO) return RES_MECANICO_SATURADO;
    if (kilometraje < v.getKilometraje()) return RES_KM_MENOR;

    if (GestorArchivos::guardar(RUTA_ORDENES, nueva) != ARCH_OK) return RES_ERROR_ARCHIVO;
    v.setKilometraje(kilometraje);
    if (GestorArchivos::sobrescribir(RUTA_VEHICULOS, v) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNueva) *idNueva = nueva.getId();
    return RES_OK;
}

Resultado OperacionesOrdenes::agregarRepuesto(int idOrden, int idRepuesto, int cantidad) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.estaAbierta()) return RES_ESTADO_INVALIDO;
    Repuesto rep;
    r = OperacionesRepuestos::obtenerPorID(idRepuesto, rep);
    if (r != RES_OK) return r;                             // no existe, eliminado o error de archivo
    if (cantidad <= 0) return RES_DATO_INVALIDO;
    if (rep.getStock() < cantidad) return RES_STOCK_INSUFICIENTE;

    // Las reglas de las lineas viven en OrdenServicio (acumular, limite, precio historico)
    r = aResultado(o.agregarLinea(idRepuesto, cantidad, rep.getPrecio()));
    if (r != RES_OK) return r;
    rep.descontarStock(cantidad);
    if (GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (GestorArchivos::sobrescribir(RUTA_ORDENES, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesOrdenes::quitarRepuesto(int idOrden, int idRepuesto) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.estaAbierta()) return RES_ESTADO_INVALIDO;
    if (o.buscarLinea(idRepuesto) < 0) return RES_REPUESTO_NO_EN_ORDEN;
    Repuesto rep;
    r = OperacionesRepuestos::obtenerPorID(idRepuesto, rep);
    if (r == RES_REPUESTO_NO_EXISTE || r == RES_ERROR_ARCHIVO) return r;
    int devueltas = 0;
    r = aResultado(o.quitarLinea(idRepuesto, devueltas));
    if (r != RES_OK) return r;
    if (GestorArchivos::sobrescribir(RUTA_ORDENES, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    rep.agregarStock(devueltas);
    if (GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesOrdenes::cerrar(int idOrden, float manoObra) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    char hoy[11];
    Formatos::fechaActual(hoy);
    r = aResultado(o.cerrar(manoObra, hoy));
    if (r != RES_OK) return r;
    if (GestorArchivos::sobrescribir(RUTA_ORDENES, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesOrdenes::anular(int idOrden) {
    OrdenServicio o;
    Resultado r = obtenerPorID(idOrden, o);
    if (r != RES_OK) return r;
    if (!o.estaAbierta() && !o.estaCerrada()) return RES_ESTADO_INVALIDO;
    for (int i = 0; i < o.getNumDetalles(); i++) {         // validar que todos los repuestos existan
        Repuesto rep;
        r = OperacionesRepuestos::obtenerPorID(o.getDetalle(i).getIdRepuesto(), rep);
        if (r == RES_REPUESTO_NO_EXISTE || r == RES_ERROR_ARCHIVO) return r;
    }
    r = aResultado(o.anular());
    if (r != RES_OK) return r;
    // Primero el estado: una anulacion interrumpida no puede repetirse y devolver el stock dos veces.
    if (GestorArchivos::sobrescribir(RUTA_ORDENES, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
    for (int i = 0; i < o.getNumDetalles(); i++) {
        DetalleOrden d = o.getDetalle(i);
        Repuesto rep;
        if (GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, d.getIdRepuesto(), rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
        rep.agregarStock(d.getCantidad());
        if (GestorArchivos::sobrescribir(RUTA_REPUESTOS, rep) != ARCH_OK) return RES_ERROR_ARCHIVO;
    }
    return RES_OK;
}

namespace {
// modo: 0 = todas, 1 = por estado, 2 = por vehiculo
Resultado listarFiltrado(int modo, const char* estado, int idVehiculo, OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (modo == 1 && std::strcmp(o.getEstado(), estado) != 0) return true;
        if (modo == 2 && o.getIdVehiculo() != idVehiculo) return true;
        if (*cantidad >= max) { *hayMas = true; return false; }
        res[(*cantidad)++] = o;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}
}

Resultado OperacionesOrdenes::listar(OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    return listarFiltrado(0, nullptr, 0, res, max, cantidad, hayMas);
}
Resultado OperacionesOrdenes::listarPorEstado(const char* estado, OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    return listarFiltrado(1, estado, 0, res, max, cantidad, hayMas);
}
Resultado OperacionesOrdenes::listarPorVehiculo(int idVehiculo, OrdenServicio* res, int max, int* cantidad, bool* hayMas) {
    return listarFiltrado(2, nullptr, idVehiculo, res, max, cantidad, hayMas);
}
