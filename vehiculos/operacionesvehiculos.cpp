#include "vehiculos/operacionesvehiculos.hpp"
#include "ordenes/operacionesordenes.hpp"
#include "utilidades/formatos.hpp"
#include "utilidades/validaciones.hpp"
#include <cstring>

#include "ordenes/OperacionesOrdenes.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "utilidades/Formatos.hpp"
#include "vehiculos/Vehiculos.hpp"

Resultado OperacionesVehiculos::obtenerPorPlaca(const char* placa, Vehiculo& out) {
    bool hallado = false;
    EstadoArchivo e = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        if (!v.estaEliminado() && std::strcmp(v.getPlaca(), placa) == 0) { out = v; hallado = true; return false; }
        return true;
    });
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    return hallado ? RES_OK : RES_VEHICULO_NO_EXISTE;
}

Resultado OperacionesVehiculos::obtenerPorID(int id, Vehiculo& out, long long* pos) {
    EstadoArchivo e = GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, id, out, pos);
    if (e == ARCH_ID_INEXISTENTE) return RES_VEHICULO_NO_EXISTE;
    if (e != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (out.estaEliminado()) return RES_VEHICULO_ELIMINADO;
    return RES_OK;
}

Resultado OperacionesVehiculos::registrar(const Vehiculo& datos, int* idNuevo) {
    if (!datos.estaCompleto()) return RES_DATO_INVALIDO;           // niveles 1 y 2 ya resueltos por la entidad
    Vehiculo existente;
    Resultado r = obtenerPorPlaca(datos.getPlaca(), existente);
    if (r == RES_OK) return RES_DUPLICADO;                         // placa unica entre los ACTIVOS (nivel 3)
    if (r != RES_VEHICULO_NO_EXISTE) return r;
    Vehiculo nuevo = datos;
    if (GestorArchivos::guardar(RUTA_VEHICULOS, nuevo) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNuevo) *idNuevo = nuevo.getId();
    return RES_OK;
}

Resultado OperacionesVehiculos::buscarPorPropietario(const char* sub, Vehiculo* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    EstadoArchivo e = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        if (v.estaEliminado() || !Formatos::contieneIgnorandoCase(v.getNombrePropietario(), sub)) return true;
        if (*cantidad >= max) { *hayMas = true; return false; }
        res[(*cantidad)++] = v;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesVehiculos::listar(Vehiculo* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    EstadoArchivo e = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        if (v.estaEliminado()) return true;
        if (*cantidad >= max) { *hayMas = true; return false; }
        res[(*cantidad)++] = v;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

Resultado OperacionesVehiculos::actualizar(int id, const Vehiculo& datos) {
    Vehiculo v;
    Resultado r = obtenerPorID(id, v);
    if (r != RES_OK) return r;
    bool ok = v.setMarca(datos.getMarca()) && v.setModelo(datos.getModelo()) && v.setAnio(datos.getAnio()) &&
              v.setNombrePropietario(datos.getNombrePropietario()) &&
              v.setCedulaPropietario(datos.getCedulaPropietario()) &&
              v.setTelefonoPropietario(datos.getTelefonoPropietario());
    if (!ok) return RES_DATO_INVALIDO;                             // nada se escribio
    if (GestorArchivos::sobrescribir(RUTA_VEHICULOS, v) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado OperacionesVehiculos::eliminar(int id) {
    Vehiculo v;
    Resultado r = obtenerPorID(id, v);
    if (r != RES_OK) return r;
    int n = OperacionesOrdenes::contarPorVehiculo(id);
    if (n < 0) return RES_ERROR_ARCHIVO;
    if (n > 0) return RES_VEHICULO_CON_ORDENES;                    // tiene ordenes en cualquier estado
    if (GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}
