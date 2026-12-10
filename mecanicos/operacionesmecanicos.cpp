#include "mecanicos/operacionesmecanicos.hpp"
#include <cstring>
#include "ordenes/operacionesordenes.hpp"
#include "persistencia/persistenciaentidades.hpp"
#include "utilidades/validaciones.hpp"
#include "utilidades/formatos.hpp"

Resultado obtenerMecanicoPorID(int id, Mecanico& out) {
    EstadoArchivo e = leerMecanicoPorID(id, out);
    if (e != ARCH_OK) return mapear(e, RES_MECANICO_NO_EXISTE);
    if (out.eliminado) return RES_MECANICO_DADO_BAJA;
    return RES_OK;
}

// La cedula es unica contra TODOS los mecanicos:
Resultado registrarMecanico(Mecanico datos, int* idNuevo) {
    Formatos::aMayusculas(datos.cedula);
    Formatos::aMayusculas(datos.especialidad);
    if (vacio(datos.nombre) || !Validaciones::cedulaValida(datos.cedula) ||
        !Validaciones::especialidadValida(datos.especialidad) || !Validaciones::fechaValida(datos.fechaIngreso)) return RES_DATO_INVALIDO;
    int total = registrosFisicosMecanicos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Mecanico m;
    for (int i = 1; i <= total; i++) {
        if (leerMecanicoPorID(i, m) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (strcmp(m.cedula, datos.cedula) == 0) return RES_DUPLICADO;
    }
    if (guardarMecanico(datos) != ARCH_OK) return RES_ERROR_ARCHIVO;
    if (idNuevo) *idNuevo = datos.id;
    return RES_OK;
}

// Activos y dados de baja (el campo 'eliminado' los distingue)
Resultado listarMecanicos(Mecanico* res, int max, int* cantidad, bool* hayMas) {
    *cantidad = 0; *hayMas = false;
    int total = registrosFisicosMecanicos();
    if (total < 0) return RES_ERROR_ARCHIVO;
    Mecanico m;
    for (int i = 1; i <= total; i++) {
        if (leerMecanicoPorID(i, m) != ARCH_OK) return RES_ERROR_ARCHIVO;
        if (*cantidad >= max) { *hayMas = true; break; }
        res[(*cantidad)++] = m;
    }
    return RES_OK;
}

Resultado darDeBajaMecanico(int id) {
    Mecanico m;
    Resultado r = obtenerMecanicoPorID(id, m);
    if (r != RES_OK) return r;                         // no existe, ya esta de baja o error
    int abiertas = contarOrdenesAbiertasMecanico(id);
    if (abiertas < 0) return RES_ERROR_ARCHIVO;
    if (abiertas > 0) return RES_MECANICO_CON_ABIERTAS;
    if (marcarMecanicoEliminado(id) != ARCH_OK) return RES_ERROR_ARCHIVO;
    return RES_OK;
}