#ifndef REPORTES_OPERACIONESREPORTES_HPP
#define REPORTES_OPERACIONESREPORTES_HPP
#include "utilidades/resultado.hpp"
#include "mecanicos/mecanico.hpp"

struct OrdenServicio;
struct Vehiculo;

struct FilaUsoRepuesto {
    int idRepuesto;
    int unidades;
};

struct FilaFacturacion {
    Mecanico mecanico;
    int ordenesCerradas;
    float manoObra;
    float repuestos;
};

Resultado reporteHistorialVehiculo(const char* placa, Vehiculo& veh, OrdenServicio* ordenes, int max, int* cantidad, bool* hayMas, float* totalFacturado);
Resultado reporteRepuestosMasUsados(FilaUsoRepuesto* filas, int* cantidad);
Resultado reporteFacturacionMecanicos(FilaFacturacion* filas, int max, int* cantidad, bool* hayMas);

#endif // REPORTES_OPERACIONESREPORTES_HPP