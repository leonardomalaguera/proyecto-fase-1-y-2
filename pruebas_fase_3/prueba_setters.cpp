// Prueba directa de los setters y de las Operaciones (Caso de Uso 3), sin pasar por los menus.
// Compilar y ejecutar con:  sh pruebas/correr_pruebas_p3.sh
#include <cstdio>
#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Rutas.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "repuestos/Repuesto.hpp"
#include "vehiculos/Vehiculo.hpp"

int main() {
    // 1) setter de Vehiculo: el anio 1900 se rechaza y el objeto conserva su valor
    Vehiculo v("AB123CD", "Toyota", "Corolla", 2015, 40000, "Maria Gonzalez", "V-12345678", "0414-1111111");
    std::printf("Vehiculo creado: anio = %d, estaCompleto = %d\n", v.getAnio(), v.estaCompleto());
    bool aceptado = v.setAnio(1900);
    std::printf("setAnio(1900) -> %s | anio sigue siendo %d\n", aceptado ? "ACEPTADO" : "RECHAZADO", v.getAnio());
    aceptado = v.setAnio(2020);
    std::printf("setAnio(2020) -> %s | anio ahora es %d\n", aceptado ? "ACEPTADO" : "RECHAZADO", v.getAnio());

    // 2) Repuesto con precio 0: se rechaza y NO se escribe en disco
    int antes = GestorArchivos::contarActivos(RUTA_REPUESTOS);
    Repuesto malo("TST-999", "Prueba", "Marca", 0.0f, 5, 1);
    std::printf("Repuesto con precio 0: estaCompleto = %d (precio quedo en %.2f)\n", malo.estaCompleto(), malo.getPrecio());
    int id = 0;
    Resultado r = OperacionesRepuestos::registrar(malo, &id);
    int despues = GestorArchivos::contarActivos(RUTA_REPUESTOS);
    std::printf("OperacionesRepuestos::registrar -> %s\n", r == RES_DATO_INVALIDO ? "RES_DATO_INVALIDO (rechazado)" : "OTRO RESULTADO");
    std::printf("Repuestos activos en el header: antes = %d, despues = %d\n", antes, despues);
    return 0;
}
