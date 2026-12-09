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

struct Mecanico;
int registrosFisicosMecanicos();
EstadoArchivo guardarMecanico(Mecanico& x);
EstadoArchivo leerMecanicoPorID(int id, Mecanico& out, long long* posicion = nullptr);
EstadoArchivo sobrescribirMecanico(Mecanico& x);
EstadoArchivo marcarMecanicoEliminado(int id);
int contarMecanicosActivos();

struct Repuesto;
int registrosFisicosRepuestos();
EstadoArchivo guardarRepuesto(Repuesto& x);
EstadoArchivo leerRepuestoPorID(int id, Repuesto& out, long long* posicion = nullptr);
EstadoArchivo sobrescribirRepuesto(Repuesto& x);
EstadoArchivo marcarRepuestoEliminado(int id);
int contarRepuestosActivos();

#endif // PERSISTENCIA_PERSISTENCIAENTIDADES_HPP