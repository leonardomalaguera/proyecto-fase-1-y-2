#ifndef MECANICOS_OPERACIONESMECANICOS_HPP
#define MECANICOS_OPERACIONESMECANICOS_HPP
#include "utilidades/resultado.hpp"
#include "mecanicos/mecanico.hpp"

class Mecanico;

// Reglas de mecanicos que involucran otros registros: cedula unica y baja con ordenes ABIERTAS.
class OperacionesMecanicos {
public:
    OperacionesMecanicos() = delete;

    // RES_OK (activo), RES_MECANICO_DADO_BAJA ('out' igual se llena), RES_MECANICO_NO_EXISTE o RES_ERROR_ARCHIVO
    static Resultado obtenerPorID(int id, Mecanico& out);
    static Resultado registrar(const Mecanico& datos, int* idNuevo);
    static Resultado listar(Mecanico* res, int max, int* cantidad, bool* hayMas);   // activos y dados de baja
    static Resultado darDeBaja(int id);                    // borrado logico; rechazado si tiene ordenes ABIERTAS
};

#endif