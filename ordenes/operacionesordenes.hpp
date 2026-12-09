#ifndef ORDENES_OPERACIONESORDENES_HPP
#define ORDENES_OPERACIONESORDENES_HPP
#include "utilidades/resultado.hpp"

int contarOrdenesVehiculo(int idVehiculo);
int contarOrdenesAbiertasMecanico(int idMecanico);
Resultado buscarOrdenAbiertaDeVehiculo(int idVehiculo, int* idOrdenAbierta);

#endif // ORDENES_OPERACIONESORDENES_HPP