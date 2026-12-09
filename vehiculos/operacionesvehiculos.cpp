#include "vehiculos/operacionesvehiculos.hpp"
#include "persistencia/persistenciaentidades.hpp"
#include "ordenes/operacionesordenes.hpp"
#include "utilidades/formatos.hpp"
#include "utilidades/validaciones.hpp"
#include <cstring>


static bool propietarioYModeloValidos(const Vehiculo& v) {
    if (vacio(v.marca) || vacio(v.modelo) || vacio(v.nombrePropietario) || vacio(v.telefonoPropietario)) return false;
    if (v.anio < 1950 || v.anio > 2027) return false;
    if (!cedulaValida(v.cedulaPropietario)) return false;
    return true;
}

// Solo vehiculos ACTIVOS. RES_OK / RES_VEHICULO_NO_EXISTE / RES_ERROR_ARCHIVO
Resultado obtenerVehiculoPorPlaca(const char* placa, Vehiculo& out) {
    int total = registrosFisicosVehiculos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Vehiculo v;
    for (int i = 1; i <= total; i++) {
        if (leerVehiculoPorID(i, v) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (!v.eliminado && strcmp(v.placa, placa) == 0) { out = v; return RES_OK; }
    }
    return RES_VEHICULO_NO_EXISTE;
}

// RES_OK (activo), RES_VEHICULO_ELIMINADO (existe pero fue eliminado; 'out' igual se llena)
Resultado obtenerVehiculoPorID(int id, Vehiculo& out, long long* pos) {
    EstadoArchivo e = leerVehiculoPorID(id, out, pos);
    if (e != ARCH_OK) return mapear(e, RES_VEHICULO_NO_EXISTE);
    if (out.eliminado) return RES_VEHICULO_ELIMINADO;
    return RES_OK;
}

Resultado registrarVehiculo(Vehiculo datos, int* idNuevo) {
    aMayusculas(datos.placa);
    if (!placaValida(datos.placa)) return RES_DATO_INVALIDO;
    if (!propietarioYModeloValidos(datos)) return RES_DATO_INVALIDO;
    if (datos.kilometraje < 0) return RES_DATO_INVALIDO;
    Vehiculo existente;
    Resultado r = obtenerVehiculoPorPlaca(datos.placa, existente);
    if (r == RES_OK) return RES_DUPLICADO;            // placa unica entre los ACTIVOS
    if (r != RES_VEHICULO_NO_EXISTE) return r;        // error de archivo
    if (guardarVehiculo(datos) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNuevo) *idNuevo = datos.id;
    return RES_OK;
}

Resultado buscarVehiculosPorPropietario(const char* sub, Vehiculo* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int total = registrosFisicosVehiculos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Vehiculo v;
    for (int i = 1; i <= total; i++) {
        if (leerVehiculoPorID(i, v) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (v.eliminado || !contieneIgnorandoCase(v.nombrePropietario, sub)) continue;
        if (*cantidad >= max) { *hayMas = true; break; }
        res[(*cantidad)++] = v;
    }
    return RES_OK;
}

Resultado listarVehiculos(Vehiculo* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int total = registrosFisicosVehiculos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Vehiculo v;
    for (int i = 1; i <= total; i++) {
        if (leerVehiculoPorID(i, v) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (v.eliminado) continue;
        if (*cantidad >= max) { *hayMas = true; break; }
        res[(*cantidad)++] = v;
    }
    return RES_OK;
}

Resultado actualizarVehiculo(int id, Vehiculo datos) {
    Vehiculo v;
    Resultado r = obtenerVehiculoPorID(id, v);
    if (r != RES_OK) return r;
    if (!propietarioYModeloValidos(datos)) return RES_DATO_INVALIDO;
    copiar(v.marca, datos.marca, sizeof v.marca);
    copiar(v.modelo, datos.modelo, sizeof v.modelo);
    v.anio = datos.anio;
    copiar(v.nombrePropietario, datos.nombrePropietario, sizeof v.nombrePropietario);
    copiar(v.cedulaPropietario, datos.cedulaPropietario, sizeof v.cedulaPropietario);
    copiar(v.telefonoPropietario, datos.telefonoPropietario, sizeof v.telefonoPropietario);
    if (sobrescribirVehiculo(v) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}

Resultado eliminarVehiculo(int id) {
    Vehiculo v;
    Resultado r = obtenerVehiculoPorID(id, v);
    if (r != RES_OK) return r;
    int n = contarOrdenesVehiculo(id);
    if (n < 0) return RES_ERROR_ARCHIVO;
    if (n > 0) return RES_VEHICULO_CON_ORDENES;       // tiene ordenes en cualquier estado
    if (marcarVehiculoEliminado(id) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}
