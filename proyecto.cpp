#include "utilidades/constantes.hpp"
#include "utilidades/resultado.hpp"
#include "persistencia/rutas.hpp"
#include "persistencia/archivoheader.hpp"
#include "taller/taller.hpp"
#include "vehiculos/vehiculos.hpp"
#include "mecanicos/mecanico.hpp"
#include "repuestos/repuesto.hpp"
#include "ordenes/detalleorden.hpp"
#include "ordenes/ordenservicio.hpp"
#include "utilidades/validaciones.hpp"
#include "utilidades/formatos.hpp"
#include "persistencia/gestorarchivos.hpp"
#include "persistencia/persistenciaentidades.hpp"
#include "ordenes/operacionesordenes.hpp"
#include "vehiculos/operacionesvehiculos.hpp"
#include "mecanicos/operacionesmecanicos.hpp"
#include "repuestos/operacionesrepuestos.hpp"
#include "mantenimiento/operacionesmantenimiento.hpp"
#include "reportes/operacionesreportes.hpp"
#include "interfaz/interfaz.hpp"
#include <cstring>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <climits>
#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>





using namespace std;











// ---------------- MENU PRINCIPAL Y MAIN ----------------
void menuPrincipal(const Taller& taller) {
    const char* items[] = {"1. Gestion de Vehiculos", "2. Gestion de Mecanicos", "3. Inventario de Repuestos",
                           "4. Ordenes de Servicio", "5. Reportes", "6. Mantenimiento", "0. Salir"};
    char sub[150];
    snprintf(sub, sizeof sub, "Taller: %s", taller.nombre);
    while (!gEOF) {
        cout << "\n";
        caja("SISTEMA DE GESTION DE TALLER", sub, items, 7);
        int op;
        if (!leerOpcion(&op, 6)) continue;
        switch (op) {
            case 1: menuVehiculos(); break;
            case 2: menuMecanicos(); break;
            case 3: menuInventario(); break;
            case 4: menuOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 0: {
                bool ok;
                if (!leerSN("Seguro que desea salir? (los datos ya estan guardados en disco) (S/N): ", &ok)) break;
                if (ok) { cout << "Hasta luego.\n"; return; }
                break;
            }
        }
    }
}

// Primer arranque: pide los datos del taller y crea taller.bin
static bool pedirDatosTaller(Taller& t) {
    cout << "PRIMER ARRANQUE: no existe taller.bin. Ingrese los datos del taller.\n";
    memset(&t, 0, sizeof t);
    if (!leerTexto("Nombre del taller: ", t.nombre, sizeof t.nombre)) return false;
    if (!leerTexto("RIF: ", t.rif, sizeof t.rif)) return false;
    if (!leerTexto("Direccion: ", t.direccion, sizeof t.direccion)) return false;
    if (!leerTexto("Telefono: ", t.telefono, sizeof t.telefono)) return false;
    return guardarTaller(t);
}

int main() {
    if (!inicializarArchivosSistema()) {
        cout << "ERROR: No se pudo preparar el archivo '" << ultimoArchivoConError() << "'. El programa no puede continuar.\n";
        return 1;
    }
    Taller taller;
    memset(&taller, 0, sizeof taller);
    if (!existeArchivoTaller()) {
        if (!pedirDatosTaller(taller)) {
            cout << "No se pudo crear taller.bin (" << ultimoArchivoConError() << "). El programa no puede continuar.\n";
            return 1;
        }
    } else if (!leerTaller(taller)) {
        cout << "ERROR: No se pudo leer el archivo '" << ultimoArchivoConError() << "'. El programa no puede continuar.\n";
        return 1;
    }
    menuPrincipal(taller);
    return 0;
}

