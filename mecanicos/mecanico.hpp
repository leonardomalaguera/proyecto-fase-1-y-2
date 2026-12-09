#ifndef MECANICOS_MECANICO_HPP
#define MECANICOS_MECANICO_HPP
#include <ctime>

struct Mecanico {
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;          // true = dado de baja
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};
#endif // MECANICOS_MECANICO_HPP