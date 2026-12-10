#ifndef REPORTES_OPERACIONESREPORTES_HPP
#define REPORTES_OPERACIONESREPORTES_HPP
#include "utilidades/resultado.hpp"
#include "mecanicos/mecanico.hpp"

class Vehiculo;
class OrdenServicio;

struct FilaUsoRepuesto {
    int idRep = 0;
    int unidades = 0;
};

struct FilaFacturacion {
    Mecanico mecanico;
    int ordenesCerradas = 0;
    float totalManoObra = 0;
    float totalRepuestos = 0;
};

// Reportes: leen los archivos registro por registro; solo las ordenes CERRADAS suman.
class OperacionesReportes {
public:
    OperacionesReportes() = delete;

    // Reporte 1: datos del vehiculo, sus ordenes (hasta 'max') y total facturado en ordenes CERRADAS
    // (el total se calcula sobre todas sus ordenes aunque 'hayMas' sea true).
    static Resultado historialVehiculo(const char* placa, Vehiculo& veh, OrdenServicio* ordenes, int max,
                                       int* cantidad, bool* hayMas, float* totalFacturado);
    // Reporte 2: los TOP_REPUESTOS repuestos con mas unidades en ordenes CERRADAS
    static Resultado repuestosMasUsados(FilaUsoRepuesto* filas, int* cantidad);
    // Reporte 3: por cada mecanico (activos y de baja), ordenes CERRADAS, mano de obra y repuestos
    static Resultado facturacionMecanicos(FilaFacturacion* filas, int max, int* cantidad, bool* hayMas);
};

#endif