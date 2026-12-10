#ifndef REPUESTOS_OPERACIONESREPUESTOS_HPP
#define REPUESTOS_OPERACIONESREPUESTOS_HPP
#include "utilidades/resultado.hpp"
#include "repuestos/repuesto.hpp"

class Repuesto;

class OperacionesRepuestos {
public:
    OperacionesRepuestos() = delete;

    // RES_OK (activo), RES_REPUESTO_ELIMINADO ('out' igual se llena), RES_REPUESTO_NO_EXISTE, RES_ERROR_ARCHIVO
    static Resultado obtenerPorID(int id, Repuesto& out, long long* pos = nullptr);
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto& out);          // solo activos
    static Resultado registrar(const Repuesto& datos, int* idNuevo);
    static Resultado buscarPorTexto(const char* sub, Repuesto* res, int max, int* cantidad, bool* hayMas);
    static Resultado listar(Repuesto* res, int max, int* cantidad, bool* hayMas);
    static Resultado registrarEntrada(int idRepuesto, int cantidad);               // suma al stock
    static Resultado cambiarPrecio(int idRepuesto, float nuevoPrecio);
    static Resultado estaEnUso(int idRepuesto, bool* enUso);                       // aparece en alguna orden
    static Resultado eliminar(int idRepuesto);                                     // borrado logico
};

#endif