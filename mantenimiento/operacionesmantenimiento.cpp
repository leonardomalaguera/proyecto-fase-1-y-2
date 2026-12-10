#include "mantenimiento/OperacionesMantenimiento.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>

#include "mecanicos/Mecanico.hpp"
#include "ordenes/OrdenServicio.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "repuestos/Repuesto.hpp"
#include "utilidades/Formatos.hpp"
#include "vehiculos/Vehiculos.hpp"

namespace {

void agregarProblema(ReporteIntegridad& rep, const char* fmt, ...) {
    rep.problemas++;
    if (rep.mensajesGuardados >= MAX_PROBLEMAS) return;
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(rep.mensajes[rep.mensajesGuardados], sizeof rep.mensajes[0], fmt, ap);
    va_end(ap);
    rep.mensajesGuardados++;
}

const char* nombreArchivo(const char* ruta) { return ruta + std::strlen(DIR_DATOS) + 1; }

// e) el header debe coincidir con el contenido real del archivo
bool verificarHeader(ReporteIntegridad& rep, const char* ruta, int reales, int activosReales) {
    ArchivoHeader h;
    if (!GestorArchivos::leerHeader(ruta, h)) return false;
    if (h.cantidadRegistros != reales)
        agregarProblema(rep, "Header de %s indica %d registros; el archivo contiene %d",
                        nombreArchivo(ruta), h.cantidadRegistros, reales);
    if (h.registrosActivos != activosReales)
        agregarProblema(rep, "Header de %s indica %d registros activos; se contaron %d",
                        nombreArchivo(ruta), h.registrosActivos, activosReales);
    return true;
}

}  // namespace

Resultado OperacionesMantenimiento::verificarIntegridad(ReporteIntegridad& rep) {
    rep = ReporteIntegridad();
    bool falloIO = false;
    EstadoArchivo e;

    int nV = 0, activos = 0;
    e = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        nV++;
        if (v.getId() != nV) agregarProblema(rep, "vehiculos.bin: el registro en la posicion %d tiene ID %d (se esperaba %d)", nV - 1, v.getId(), nV);
        if (!v.estaEliminado()) activos++;
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    rep.vehiculos = nV;
    if (!verificarHeader(rep, RUTA_VEHICULOS, nV, activos)) return RES_ERROR_ARCHIVO;

    int nM = 0;
    activos = 0;
    e = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        nM++;
        if (m.getId() != nM) agregarProblema(rep, "mecanicos.bin: el registro en la posicion %d tiene ID %d (se esperaba %d)", nM - 1, m.getId(), nM);
        if (!m.estaEliminado()) activos++;
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    rep.mecanicos = nM;
    if (!verificarHeader(rep, RUTA_MECANICOS, nM, activos)) return RES_ERROR_ARCHIVO;

    int nR = 0;
    activos = 0;
    e = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& r) {
        nR++;
        if (r.getId() != nR) agregarProblema(rep, "repuestos.bin: el registro en la posicion %d tiene ID %d (se esperaba %d)", nR - 1, r.getId(), nR);
        if (!r.estaEliminado()) activos++;
        if (r.getStock() < 0)                                                                // d)
            agregarProblema(rep, "Repuesto %s (%s) tiene stock negativo: %d", r.getCodigo(), r.getNombre(), r.getStock());
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    rep.repuestos = nR;
    if (!verificarHeader(rep, RUTA_REPUESTOS, nR, activos)) return RES_ERROR_ARCHIVO;

    int nO = 0;
    activos = 0;
    e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        nO++;
        if (o.getId() != nO) agregarProblema(rep, "ordenes.bin: el registro en la posicion %d tiene ID %d (se esperaba %d)", nO - 1, o.getId(), nO);
        if (!o.estaEliminado()) activos++;
        bool abierta = o.estaAbierta();

        Vehiculo v;
        EstadoArchivo ev = GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, o.getIdVehiculo(), v);   // a) y b)
        if (ev == ARCH_ID_INEXISTENTE)
            agregarProblema(rep, "Orden #%d apunta al vehiculo ID %d (no existe en vehiculos.bin)", o.getId(), o.getIdVehiculo());
        else if (ev != ARCH_OK) { falloIO = true; return false; }
        else if (abierta && v.estaEliminado())
            agregarProblema(rep, "Orden #%d ABIERTA apunta al vehiculo %s que esta eliminado", o.getId(), v.getPlaca());

        Mecanico m;
        EstadoArchivo em = GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, o.getIdMecanico(), m);
        if (em == ARCH_ID_INEXISTENTE)
            agregarProblema(rep, "Orden #%d apunta al mecanico ID %d (no existe en mecanicos.bin)", o.getId(), o.getIdMecanico());
        else if (em != ARCH_OK) { falloIO = true; return false; }
        else if (abierta && m.estaEliminado())             // en ordenes CERRADAS o ANULADAS un mecanico de baja es valido
            agregarProblema(rep, "Orden #%d ABIERTA apunta al mecanico %s que esta dado de baja", o.getId(), m.getNombre());

        if (o.getNumDetalles() < 0 || o.getNumDetalles() > OrdenServicio::MAX_DETALLES) {
            agregarProblema(rep, "Orden #%d tiene un numero de lineas invalido: %d", o.getId(), o.getNumDetalles());
            return true;
        }
        for (int j = 0; j < o.getNumDetalles(); j++) {                                           // c)
            Repuesto rp;
            EstadoArchivo er = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, o.getDetalle(j).getIdRepuesto(), rp);
            if (er == ARCH_ID_INEXISTENTE)
                agregarProblema(rep, "Orden #%d, linea %d: el repuesto ID %d no existe en repuestos.bin",
                                o.getId(), j + 1, o.getDetalle(j).getIdRepuesto());
            else if (er != ARCH_OK) { falloIO = true; return false; }
        }
        return true;
    });
    if (e != ARCH_OK || falloIO) return RES_ERROR_ARCHIVO;
    rep.ordenes = nO;
    if (!verificarHeader(rep, RUTA_ORDENES, nO, activos)) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesMantenimiento::crearBackup(char* rutaOut, int tam) {
    std::time_t t = std::time(nullptr);
    struct tm* l = std::localtime(&t);
    char carpeta[64];
    std::strftime(carpeta, sizeof carpeta, "backup_%Y-%m-%d_%H-%M", l);
    if (!GestorArchivos::crearCarpeta(carpeta)) return RES_ERROR_ARCHIVO;
    const char* archivos[] = {RUTA_TALLER, RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES};
    for (int i = 0; i < 5; i++) {
        char destino[200];
        std::snprintf(destino, sizeof destino, "%s/%s", carpeta, nombreArchivo(archivos[i]));
        if (!GestorArchivos::copiarArchivoBinario(archivos[i], destino)) return RES_ERROR_ARCHIVO;
    }
    Formatos::copiar(rutaOut, carpeta, tam);
    return RES_OK;
}
