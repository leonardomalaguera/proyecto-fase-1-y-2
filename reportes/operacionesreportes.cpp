#include "reportes/operacionesreportes.hpp"
#include "ordenes/operacionesordenes.hpp"
#include "vehiculos/operacionesvehiculos.hpp"
#include "ordenes/ordenservicio.hpp"
#include "persistencia/persistenciaentidades.hpp"
#include "utilidades/constantes.hpp" 


// Reporte 1: datos del vehiculo, sus ordenes y total facturado en ordenes cerradas.
Resultado reporteHistorialVehiculo(const char* placa, Vehiculo& veh, OrdenServicio* ordenes, int max,
                                   int* cantidad, bool* hayMas, float* totalFacturado) {
    *cantidad = 0; *hayMas = false; *totalFacturado = 0;
    Resultado r = obtenerVehiculoPorPlaca(placa, veh);
    if (r != RES_OK) return r;
    int total = registrosFisicosOrdenes();
    if (total < 0) return RES_ERROR_ARCHIVO;
    OrdenServicio o;
    for (int i = 1; i <= total; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (o.idVehiculo != veh.id) continue;
        if (esEstado(&o, "CERRADA")) *totalFacturado += calcularTotalOrden(&o);
        if (*cantidad < max) ordenes[(*cantidad)++] = o; else *hayMas = true;
    }
    return RES_OK;
}

// Reporte 2: los TOP_REPUESTOS repuestos con mas unidades en ordenes cerradas.
Resultado reporteRepuestosMasUsados(FilaUsoRepuesto* filas, int* cantidad) {
    *cantidad = 0;
    int nRep = registrosFisicosRepuestos();
    int nOrd = registrosFisicosOrdenes();
    if (nRep < 0 || nOrd < 0) return RES_ERROR_ARCHIVO;
    int* usos = new int[nRep + 1]();
    OrdenServicio o;
    for (int i = 1; i <= nOrd; i++) {
        if (leerOrdenPorID(i, o) != ARCH_OK) { delete[] usos; return RES_ERROR_ARCHIVO; }
        if (!esEstado(&o, "CERRADA")) continue;
        for (int j = 0; j < o.numDetalles && j < MAX_DETALLES; j++) {
            int id = o.detalles[j].idRepuesto;
            if (id >= 1 && id <= nRep) usos[id] += o.detalles[j].cantidad;
        }
    }
    for (int k = 0; k < TOP_REPUESTOS; k++) {
        int mejor = 0;
        for (int id = 1; id <= nRep; id++) if (usos[id] > 0 && (mejor == 0 || usos[id] > usos[mejor])) mejor = id;
        if (mejor == 0) break;
        filas[*cantidad].idRepuesto = mejor;
        filas[*cantidad].unidades = usos[mejor];
        (*cantidad)++;
        usos[mejor] = 0;                               // ya fue elegido
    }
    delete[] usos;
    return RES_OK;
}

// Reporte 3: por cada mecanico (activos y de baja), ordenes cerradas, mano de obra y repuestos.
Resultado reporteFacturacionMecanicos(FilaFacturacion* filas, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int nMec = registrosFisicosMecanicos();
    int nOrd = registrosFisicosOrdenes();
    if (nMec < 0 || nOrd < 0) return RES_ERROR_ARCHIVO;
    for (int i = 1; i <= nMec; i++) {
        if (*cantidad >= max) { *hayMas = true; break; }
        FilaFacturacion f;
        memset(&f, 0, sizeof f);
        if (leerMecanicoPorID(i, f.mecanico) != ARCH_OK) return RES_ERROR_ARCHIVO;
        OrdenServicio o;
        for (int j = 1; j <= nOrd; j++) {
            if (leerOrdenPorID(j, o) != ARCH_OK) return RES_ERROR_ARCHIVO;
            if (o.idMecanico != f.mecanico.id || !esEstado(&o, "CERRADA")) continue;
            f.ordenesCerradas++;
            f.manoObra += o.manoObra;
            f.repuestos += calcularSubtotalRepuestos(&o);
        }
        filas[(*cantidad)++] = f;
    }
    return RES_OK;
}