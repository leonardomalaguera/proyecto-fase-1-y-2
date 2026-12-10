#ifndef vehiculos_OPERACIONESVEHICULOS_HPP
#define vehiculos_OPERACIONESVEHICULOS_HPP
#include "utilidades/resultado.hpp"


class Vehiculo;

// Nivel 3 de validacion: reglas de vehiculos que involucran otros registros (placa unica entre activos,
// no eliminar si tiene ordenes). Usa GestorArchivos; no usa cin/cout ni calcula offsets.
class OperacionesVehiculos {
public:
    OperacionesVehiculos() = delete;

    // Solo vehiculos ACTIVOS. RES_OK / RES_VEHICULO_NO_EXISTE / RES_ERROR_ARCHIVO
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo& out);
    // RES_OK (activo), RES_VEHICULO_ELIMINADO ('out' igual se llena), RES_VEHICULO_NO_EXISTE o RES_ERROR_ARCHIVO.
    static Resultado obtenerPorID(int id, Vehiculo& out, long long* pos = nullptr);
    static Resultado registrar(const Vehiculo& datos, int* idNuevo);
    static Resultado buscarPorPropietario(const char* sub, Vehiculo* res, int max, int* cantidad, bool* hayMas);
    static Resultado listar(Vehiculo* res, int max, int* cantidad, bool* hayMas);
    // Aplica marca, modelo, anio y datos del propietario de 'datos'. No cambia placa, kilometraje ni ID.
    static Resultado actualizar(int id, const Vehiculo& datos);
    static Resultado eliminar(int id);                     // borrado logico; rechazado si tiene ordenes
};

#endif