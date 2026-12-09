#ifndef vehiculos_OPERACIONESVEHICULOS_HPP
#define vehiculos_OPERACIONESVEHICULOS_HPP
#include "utilidades/resultado.hpp"
#include "vehiculos/vehiculos.hpp"

Resultado obtenerVehiculoPorPlaca(const char* placa, Vehiculo& out);
Resultado obtenerVehiculoPorID(int id, Vehiculo& out, long long* pos =  nullptr);
Resultado registrarVehiculo(Vehiculo datos, int* idNuevo);
Resultado buscarVehiculosPorPropietario(const char* sub, Vehiculo* res, int max, int* cantidad, bool* hayMas);
Resultado listarVehiculos(Vehiculo* res, int max, int* cantidad, bool* hayMas);
Resultado actualizarVehiculo(int id, Vehiculo datos);
Resultado eliminarVehiculo(int id);

#endif // vehiculos_OPERACIONESVEHICULOS_HPP