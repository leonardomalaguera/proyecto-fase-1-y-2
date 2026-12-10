#include "mecanicos/operacionesmecanicos.hpp"
#include <cstring>
#include "ordenes/operacionesordenes.hpp"

#include "utilidades/validaciones.hpp"
#include "utilidades/formatos.hpp"

#include "mecanicos/Mecanico.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"

Resultado OperacionesMecanicos::obtenerPorID(int id, Mecanico& out) {
    EstadoArchivo e = GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, id, out);
    if (e == ARCH_ID_INEXISTENTE) return RES_MECANICO_NO_EXISTE;
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (out.estaEliminado()) return RES_MECANICO_DADO_BAJA;
    return RES_OK;
}

// La cedula es unica contra TODOS los mecanicos (activos y dados de baja): la baja conserva la identidad
// de quien aparece en el historial de ordenes.
Resultado OperacionesMecanicos::registrar(const Mecanico& datos, int* idNuevo) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;
    bool duplicada = false;
    EstadoArchivo e = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        if (std::strcmp(m.getCedula(), datos.getCedula()) == 0) { duplicada = true; return false; }
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (duplicada) return RES_DUPLICADO;
    Mecanico nuevo = datos;
    if (GestorArchivos::guardar(RUTA_MECANICOS, nuevo) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNuevo) *idNuevo = nuevo.getId();
    return RES_OK;
}

Resultado OperacionesMecanicos::listar(Mecanico* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    EstadoArchivo e = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        if (*cantidad >= max) { *hayMas = true; return false; }
        res[(*cantidad)++] = m;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesMecanicos::darDeBaja(int id) {
    Mecanico m;
    Resultado r = obtenerPorID(id, m);
    if (r != RES_OK) return r;                             // no existe, ya esta de baja o error de archivo
    int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(id);
    if (abiertas < 0) return RES_ERROR_ARCHIVO;
    if (abiertas > 0) return RES_MECANICO_CON_ABIERTAS;
    if (GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}
