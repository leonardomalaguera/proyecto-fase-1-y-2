#ifndef MANTENIMIENTO_OPERACIONESMANTENIMIENTO_HPP
#define MANTENIMIENTO_OPERACIONESMANTENIMIENTO_HPP
#include "utilidades/resultado.hpp"
#include "utilidades/constantes.hpp"


struct ReporteIntegridad {
    int vehiculos = 0, mecanicos = 0, repuestos = 0, ordenes = 0;   // registros verificados
    int problemas = 0;                                              // total de problemas hallados
    int mensajesGuardados = 0;                                      // cuantos mensajes caben en 'mensajes'
    char mensajes[MAX_PROBLEMAS][160] = {};
};

class OperacionesMantenimiento {
public:
    OperacionesMantenimiento() = delete;

    // Recorre los archivos y reporta: (a) ordenes con vehiculo o mecanico inexistente, (b) ordenes ABIERTAS con
    // vehiculo o mecanico no activo, (c) lineas con repuesto inexistente, (d) stock negativo y (e) headers que no
    // coinciden con el contenido real. Ademas: ID distinto de posicion + 1 y numero de lineas fuera de rango.
    static Resultado verificarIntegridad(ReporteIntegridad& rep);
    // Crea la carpeta backup_AAAA-MM-DD_HH-MM, copia byte a byte todos los .bin y deja la ruta en rutaOut.
    static Resultado crearBackup(char* rutaOut, int tam);
};

#endif
