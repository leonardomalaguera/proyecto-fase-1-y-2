#ifndef REPUESTOS_OPERACIONESREPUESTOS_HPP
#define REPUESTOS_OPERACIONESREPUESTOS_HPP
#include "utilidades/resultado.hpp"
#include "repuestos/repuesto.hpp"

Resultado obtenerRepuestoPorID(int id, Repuesto& out, long long* pos = nullptr);
Resultado obtenerRepuestoPorCodigo(const char* codigo, Repuesto& out);
Resultado buscarRepuestosPorTexto(const char* sub, Repuesto* res, int max, int* cantidad, bool* hayMas);
Resultado registrarEntradaMercancia(int idRepuesto, int cantidad);
Resultado cambiarPrecioRepuesto(int idRepuesto, float nuevoPrecio);
Resultado registrarRepuesto(Repuesto datos, int* idNuevo);
Resultado listarRepuestos(Repuesto* res, int max, int* cantidad, bool* hayMas);
Resultado eliminarRepuesto(int id);
Resultado repuestoEnUso(int idRepuesto, bool* enUso);

#endif // REPUESTOS_OPERACIONESREPUESTOS_HPP