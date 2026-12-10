#ifndef ORDENES_OPERACIONESORDENES_HPP
#define ORDENES_OPERACIONESORDENES_HPP
#include "utilidades/resultado.hpp"

int contarOrdenesVehiculo(int idVehiculo);
int contarOrdenesAbiertasMecanico(int idMecanico);
Resultado buscarOrdenAbiertaDeVehiculo(int idVehiculo, int* idOrdenAbierta);

struct OrdenServicio;
Resultado obtenerOrdenPorID(int id, OrdenServicio& out, long long* pos = nullptr);
float calcularSubtotalRepuestos(const OrdenServicio* o);
float calcularTotalOrden(const OrdenServicio* o);
Resultado abrirOrden(int idVehiculo, int idMecanico, int kilometraje, const char* descripcionFalla, int* idNueva);
Resultado agregarRepuestoAOrden(int idOrden, int idRepuesto, int cantidad);
Resultado quitarRepuestoDeOrden(int idOrden, int idRepuesto);
Resultado cerrarOrden(int idOrden, float manoObra);
Resultado anularOrden(int idOrden);
Resultado listarOrdenes(OrdenServicio* res, int max, int* cantidad, bool* hayMas);
Resultado listarOrdenesPorEstado(const char* estado, OrdenServicio* res, int max, int* cantidad, bool* hayMas);
Resultado listarOrdenesPorVehiculo(int idVehiculo, OrdenServicio* res, int max, int* cantidad, bool* hayMas);

#endif // ORDENES_OPERACIONESORDENES_HPP