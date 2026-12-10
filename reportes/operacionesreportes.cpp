#include "reportes/OperacionesReportes.hpp"

#include "ordenes/OrdenServicio.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "repuestos/Repuesto.hpp"
#include "utilidades/Constantes.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"
#include "vehiculos/Vehiculos.hpp"

Resultado OperacionesReportes::historialVehiculo(const char* placa, Vehiculo& veh, OrdenServicio* ordenes, int max,
                                                 int* cantidad, bool* hayMas, float* totalFacturado) {
    *cantidad = 0; *hayMas = false; *totalFacturado = 0;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, veh);
    if (r != RES_OK) return r;
    int idVeh = veh.getId();
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (o.getIdVehiculo() != idVeh) return true;
        if (o.estaCerrada()) *totalFacturado += o.calcularTotal();
        if (*cantidad < max) ordenes[(*cantidad)++] = o; else *hayMas = true;
        return true;
    });
    return e == ARCH_OK ? RES_OK : RES_ERROR_ARCHIVO;
}

// Una sola pasada por ordenes.bin con un contador entero por repuesto (no se cargan los registros).
Resultado OperacionesReportes::repuestosMasUsados(FilaUsoRepuesto* filas, int* cantidad) {
    *cantidad = 0;
    int nRep = GestorArchivos::totalRegistros<Repuesto>(RUTA_REPUESTOS);
    if (nRep < 0) return RES_ERROR_ARCHIVO;
    int* usos = new int[nRep + 1]();
    EstadoArchivo e = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
        if (!o.estaCerrada()) return true;
        for (int j = 0; j < o.getNumDetalles() && j < OrdenServicio::MAX_DETALLES; j++) {
            DetalleOrden d = o.getDetalle(j);
            if (d.getIdRepuesto() >= 1 && d.getIdRepuesto() <= nRep) usos[d.getIdRepuesto()] += d.getCantidad();
        }
        return true;
    });
    if (e != ARCH_OK) { delete[] usos; return RES_ERROR_ARCHIVO; }
    for (int k = 0; k < TOP_REPUESTOS; k++) {
        int mejor = 0;
        for (int id = 1; id <= nRep; id++) if (usos[id] > 0 && (mejor == 0 || usos[id] > usos[mejor])) mejor = id;
        if (mejor == 0) break;
        filas[*cantidad].idRep = mejor;
        filas[*cantidad].unidades = usos[mejor];
        (*cantidad)++;
        usos[mejor] = 0;                                   // ya fue elegido
    }
    delete[] usos;
    return RES_OK;
}

Resultado OperacionesReportes::facturacionMecanicos(FilaFacturacion* filas, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    bool falloIO = false;
    EstadoArchivo e = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& m) {
        if (*cantidad >= max) { *hayMas = true; return false; }
        FilaFacturacion f;
        f.mecanico = m;
        int idMec = m.getId();
        EstadoArchivo eo = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& o) {
            if (o.getIdMecanico() != idMec || !o.estaCerrada()) return true;
            f.ordenesCerradas++;
            f.totalManoObra += o.getManoObra();
            f.totalRepuestos += o.calcularSubtotalRepuestos();
            return true;
        });
        if (eo != ARCH_OK) { falloIO = true; return false; }
        filas[(*cantidad)++] = f;
        return true;
    });
    return (e == ARCH_OK && !falloIO) ? RES_OK : RES_ERROR_ARCHIVO;
}
