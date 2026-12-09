#ifndef TALLER_TALLER_HPP
#define TALLER_TALLER_HPP
#include <ctime>

struct Taller {
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif // TALLER_TALLER_HPP