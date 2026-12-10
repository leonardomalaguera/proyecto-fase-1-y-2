#ifndef MANTENIMIENTO_OPERACIONESMANTENIMIENTO_HPP
#define MANTENIMIENTO_OPERACIONESMANTENIMIENTO_HPP
#include "utilidades/resultado.hpp"
#include "utilidades/constantes.hpp"


struct ReporteIntegridad {
    int vehiculos, mecanicos, repuestos, ordenes;   // registros verificados
    int problemas;                                  // total de problemas hallados
    int mensajesGuardados;                          // cuantos mensajes caben en 'mensajes'
    char mensajes[MAX_PROBLEMAS][160];
};

Resultado verificarIntegridad(ReporteIntegridad& rep);
Resultado crearBackup(char* rutaOutput, int tamRuta);

#endif // MANTENIMIENTO_OPERACIONESMANTENIMIENTO_HPP