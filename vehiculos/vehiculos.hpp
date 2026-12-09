#ifndef VEHICULOS_VEHICULOS_HPP
#define VEHICULOS_VEHICULOS_HPP
#include <ctime>

struct Vehiculo {
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif // VEHICULOS_VEHICULOS_HPP