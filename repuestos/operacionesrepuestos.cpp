#include "repuestos/operacionesrepuestos.hpp"
#include <cstring>
#include "utilidades/validaciones.hpp"
#include "utilidades/formatos.hpp"
#include "ordenes/ordenservicio.hpp"

#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "repuestos/Repuesto.hpp"
#include "utilidades/Formatos.hpp"

Resultado OperacionesRepuestos::obtenerPorID(int id, Repuesto& out, long long* pos) {
    EstadoArchivo e = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, id, out, pos);
    if (e == ARCH_ID_INEXISTENTE) return RES_REPUESTO_NO_EXISTE;
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (out.estaEliminado()) return RES_REPUESTO_ELIMINADO;
    return RES_OK;
}

Resultado OperacionesRepuestos::obtenerPorCodigo(const char* codigo, Repuesto& out) {
    bool hallado = false;
    EstadoArchivo e = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        if (!r.estaEliminado() && std::strcmp(r.getCodigo(), codigo) == 0) { out = r; hallado = true; return false; }
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    return hallado ? RES_OK : RES_REPUESTO_NO_EXISTE;
}

Resultado OperacionesRepuestos::registrar(const Repuesto& datos, int* idNuevo) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;
    Repuesto existente;
    Resultado r = obtenerPorCodigo(datos.getCodigo(), existente);
    if (r == RES_OK) return RES_DUPLICADO;                 // codigo unico entre activos
    if (r != RES_REPUESTO_NO_EXISTE) return r;
    Repuesto nuevo = datos;
    if (GestorArchivos::guardar(RUTA_REPUESTOS, nuevo) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNuevo) *idNuevo = nuevo.getId();
    return RES_OK;
}

Resultado OperacionesRepuestos::buscarPorTexto(const char* sub, Repuesto* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    EstadoArchivo e = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        if (r.estaEliminado()) return true;
        if (!Formatos::contieneIgnorandoCase(r.getCodigo(), sub) && !Formatos::contieneIgnorandoCase(r.getNombre(), sub)) return true;
        if (*cantidad >= max) { *hayMas = true; return false; }
        res[(*cantidad)++] = r;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesRepuestos::listar(Repuesto* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    EstadoArchivo e = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        if (r.estaEliminado()) return true;
        if (*cantidad >= max) { *hayMas = true; return false; }
        res[(*cantidad)++] = r;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesRepuestos::registrarEntrada(int idRepuesto, int cantidad) {
    Repuesto r;
    Resultado res = obtenerPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    if (!r.agregarStock(cantidad)) return RES_DATO_INVALIDO;
    if (GestorArchivos::sobrescribir(RUTA_REPUESTOS, r) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesRepuestos::cambiarPrecio(int idRepuesto, float nuevoPrecio) {
    Repuesto r;
    Resultado res = obtenerPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    if (!r.setPrecio(nuevoPrecio)) return RES_DATO_INVALIDO;   // las ordenes conservan su propio precio historico
    if (GestorArchivos::sobrescribir(RUTA_REPUESTOS, r) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesRepuestos::estaEnUso(int idRepuesto, bool* enUso) {
    *enUso = false;
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (o.buscarLinea(idRepuesto) >= 0) { *enUso = true; return false; }
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesRepuestos::eliminar(int idRepuesto) {
    Repuesto r;
    Resultado res = obtenerPorID(idRepuesto, r);
    if (res != RES_OK) return res;
    bool enUso;
    res = estaEnUso(idRepuesto, &enUso);
    if (res != RES_OK) return res;
    if (enUso) return RES_REPUESTO_EN_USO;
    if (GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, idRepuesto) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}
