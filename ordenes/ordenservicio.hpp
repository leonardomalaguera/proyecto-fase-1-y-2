#ifndef ORDENES_ORDENSERVICIO_HPP
#define ORDENES_ORDENSERVICIO_HPP
#include "detalleorden.hpp"
#include <ctime>
#include <cstring>

const int MAX_DETALLES = 20;

struct OrdenServicio {
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];        // "ABIERTA", "CERRADA", "ANULADA"
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden detalles[MAX_DETALLES];   
    int numDetalles;                       
    bool eliminado;          
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

inline bool esEstado(const OrdenServicio* o, const char* estado) {
    return strcmp(o->estado, estado) == 0;
}

#endif // ORDENES_ORDENSERVICIO_HPP