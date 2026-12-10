#include "taller/OperacionesTaller.hpp"

#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "taller/Taller.hpp"

bool OperacionesTaller::inicializarArchivos() {
    if (!GestorArchivos::crearCarpeta(DIR_DATOS)) return false;
    return GestorArchivos::inicializarArchivo(RUTA_VEHICULOS) && GestorArchivos::inicializarArchivo(RUTA_MECANICOS) &&
           GestorArchivos::inicializarArchivo(RUTA_REPUESTOS) && GestorArchivos::inicializarArchivo(RUTA_ORDENES);
}

bool OperacionesTaller::existe() { return GestorArchivos::existeArchivo(RUTA_TALLER); }

bool OperacionesTaller::obtener(Taller& out) { return GestorArchivos::leerUnico<Taller>(RUTA_TALLER, out); }

bool OperacionesTaller::registrar(Taller& datos) {
    if (!datos.estaCompleto()) return false;
    return GestorArchivos::guardarUnico<Taller>(RUTA_TALLER, datos);
}
