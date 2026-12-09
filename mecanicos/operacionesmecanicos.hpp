#ifndef MECANICOS_OPERACIONESMECANICOS_HPP
#define MECANICOS_OPERACIONESMECANICOS_HPP
#include "utilidades/resultado.hpp"
#include "mecanicos/mecanico.hpp"

Resultado obtenerMecanicoPorID(int id, Mecanico& out);
Resultado registrarMecanico(Mecanico datos, int* idNuevo);
Resultado listarMecanicos(Mecanico* res, int max, int* cantidad, bool* hayMas);
Resultado darDeBajaMecanico(int id);

#endif // MECANICOS_OPERACIONESMECANICOS_HPP