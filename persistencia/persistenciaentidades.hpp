#ifndef PERSISTENCIA_PERSISTENCIAENTIDADES_HPP
#define PERSISTENCIA_PERSISTENCIAENTIDADES_HPP
#include "ordenes/ordenservicio.hpp"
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

struct OrdenServicio;
int registrosFisicosOrdenes();
EstadoArchivo guardarOrden(OrdenServicio& x);
EstadoArchivo leerOrdenPorID(int id, OrdenServicio& out, long long* posicion = nullptr);
EstadoArchivo sobrescribirOrden(OrdenServicio& x);
EstadoArchivo marcarOrdenEliminado(int id);
int contarOrdenesActivas();

struct Taller;
bool existeArchivoTaller();
bool leerTaller(Taller& t);
bool guardarTaller(Taller& t);
bool inicializarArchivosSistema();

#endif // PERSISTENCIA_PERSISTENCIAENTIDADES_HPP