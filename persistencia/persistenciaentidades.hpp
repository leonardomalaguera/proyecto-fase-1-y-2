#ifndef PERSISTENCIA_PERSISTENCIAENTIDADES_HPP
#define PERSISTENCIA_PERSISTENCIAENTIDADES_HPP

#include "persistencia/gestorarchivos.hpp"

struct Vehiculo;

int registrosFisicosVehiculos();
EstadoArchivo guardarVehiculo(Vehiculo& x);
EstadoArchivo leerVehiculoPorID(int id, Vehiculo& out, long long* posicion = nullptr);
EstadoArchivo sobrescribirVehiculo(Vehiculo& x);
EstadoArchivo marcarVehiculoEliminado(int id);
int contarVehiculosActivos();

#endif // PERSISTENCIA_PERSISTENCIAENTIDADES_HPP