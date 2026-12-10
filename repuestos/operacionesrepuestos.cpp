#include "repuestos/operacionesrepuestos.hpp"
#include <cstring>
#include "persistencia/persistenciaentidades.hpp"
#include "utilidades/validaciones.hpp"
#include "utilidades/formatos.hpp"
#include "ordenes/ordenservicio.hpp"

// REPUESTOS
// RES_OK (activo), RES_REPUESTO_ELIMINADO ('out' igual se llena), RES_REPUESTO_NO_EXISTE, RES_ERROR_ARCHIVO
Resultado obtenerRepuestoPorID(int id, Repuesto& out, long long* pos) {
    EstadoArchivo e = leerRepuestoPorID(id, out, pos);
    if (e != ARCH_OK) return mapear(e, RES_REPUESTO_NO_EXISTE);
    if (out.eliminado) return RES_REPUESTO_ELIMINADO;
    return RES_OK;
}

// Solo activos
Resultado obtenerRepuestoPorCodigo(const char* codigo, Repuesto& out) {
    int total = registrosFisicosRepuestos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Repuesto r;
    for (int i = 1; i <= total; i++) {
        if (leerRepuestoPorID(i, r) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (!r.eliminado && strcmp(r.codigo, codigo) == 0) { out = r; return RES_OK; }
    }
    return RES_REPUESTO_NO_EXISTE;
}

Resultado registrarRepuesto(Repuesto datos, int* idNuevo) {
    aMayusculas(datos.codigo);
    if (vacio(datos.codigo) || vacio(datos.nombre) || vacio(datos.marca) ||
        datos.precio <= 0 || datos.stock < 0 || datos.stockMinimo < 0) return RES_DATO_INVALIDO;
    Repuesto existente;
    Resultado r = obtenerRepuestoPorCodigo(datos.codigo, existente);
    if (r == RES_OK) return RES_DUPLICADO;
    if (r != RES_REPUESTO_NO_EXISTE) return r;
    if (guardarRepuesto(datos) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNuevo) *idNuevo = datos.id;
    return RES_OK;
}

// Codigo o nombre parcial, sin distinguir mayusculas. Solo activos.
Resultado buscarRepuestosPorTexto(const char* sub, Repuesto* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int total = registrosFisicosRepuestos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Repuesto r;
    for (int i = 1; i <= total; i++) {
        if (leerRepuestoPorID(i, r) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (r.eliminado) continue;
        if (!contieneIgnorandoCase(r.codigo, sub) && !contieneIgnorandoCase(r.nombre, sub)) continue;
        if (*cantidad >= max) { *hayMas = true; break; }
        res[(*cantidad)++] = r;
    }
    return RES_OK;
}

Resultado listarRepuestos(Repuesto* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int total = registrosFisicosRepuestos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Repuesto r;
    for (int i = 1; i <= total; i++) {
        if (leerRepuestoPorID(i, r) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (r.eliminado) continue;
        if (*cantidad >= max) { *hayMas = true; break; }
        res[(*cantidad)++] = r;
    }
    return RES_OK;
}

Resultado registrarEntradaMercancia(int idRepuesto, int cantidad) {
    Repuesto r;
    Resultado res = obtenerRepuestoPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    if (cantidad <= 0) return RES_DATO_INVALIDO;
    r.stock += cantidad;
    if (sobrescribirRepuesto(r) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado cambiarPrecioRepuesto(int idRepuesto, float nuevoPrecio) {
    Repuesto r;
    Resultado res = obtenerRepuestoPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    if (nuevoPrecio <= 0) return RES_DATO_INVALIDO;
    r.precio = nuevoPrecio;   // las ordenes conservan su propio precioUnitario
    if (sobrescribirRepuesto(r) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

// *enUso = true si el repuesto aparece en el detalle de CUALQUIER orden (cualquier estado)
Resultado repuestoEnUso(int idRepuesto, bool* enUso) {
    *enUso = false;
    int total = registrosFisicosOrdenes();
    if (total < 0) return RES_ERROR_ARCHIVO;
    OrdenServicio o;
    for (int i = 1; i <= total; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
        for (int j = 0; j < o.numDetalles && j < MAX_DETALLES; j++)
            if (o.detalles[j].idRepuesto == idRepuesto) { *enUso = true; return RES_OK; }
    }
    return RES_OK;
}

Resultado eliminarRepuesto(int idRepuesto) {
    Repuesto r;
    Resultado res = obtenerRepuestoPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    bool enUso;
    res = repuestoEnUso(idRepuesto, &enUso);
    if (res != RES_OK) return res;
    if (enUso) return RES_REPUESTO_EN_USO;
    if (marcarRepuestoEliminado(idRepuesto) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}