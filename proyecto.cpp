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


//constantes





// estructuras

















// Codigo de resultado para las operaciones de la capa de logica



 // utilidades generales















// capa de persistencia
// Lee y escribe registros crudos en archivos binarios con <fstream>.

// Nombre del ultimo archivo que fallo (para que la presentacion lo informe)










// 1.- Guardar un registro nuevo


// 2.- Leer por ID


// 3.- Sobrescribir el registro en su posicion original y actualizar fechaUltimaModificacion


// 4.- Borrado logico


// 5.- Contar activos






// ordenes.bin: OrdenServicio








// RES_OK (activo), RES_MECANICO_DADO_BAJA (dado de baja; 'out' igual se llena),
// RES_MECANICO_NO_EXISTE o RES_ERROR_ARCHIVO






// MANTENIMIENTO: verificacion de integridad y respaldo






using namespace std;

// ---------------- VEHICULOS ----------------
void mostrarVehiculo(const Vehiculo& v) {
    char fecha[24];
    fmtFechaHora(fecha, sizeof fecha, v.fechaCreacion);
    cout << "\nVehiculo: " << v.placa << " - " << v.marca << " " << v.modelo << " " << v.anio << "\n";
    cout << "  Kilometraje : " << v.kilometraje << " km\n";
    cout << "  Propietario : " << v.nombrePropietario << " (Cedula: " << v.cedulaPropietario << ")\n";
    cout << "  Telefono    : " << v.telefonoPropietario << "\n";
    cout << "  Registrado  : " << fecha << " (ID " << v.id << ")\n";
}

void mostrarListaVehiculos(const Vehiculo* lista, int cantidad) {
    const int w[] = {6, 11, 24, 7, 10, 22};
    cout << "\n";
    lineaTabla("╔", "╦", "╗", w, 6);
    cout << "|"; celda("ID", w[0]); cout << "|"; celda("Placa", w[1]); cout << "|"; celda("Vehiculo", w[2]);
    cout << "|"; celda("Ano", w[3]); cout << "|"; celda("Km", w[4]); cout << "|"; celda("Propietario", w[5]); cout << "|\n";
    lineaTabla("+", "-", "+", w, 6);
    for (int i = 0; i < cantidad; i++) {
        const Vehiculo& v = lista[i];
        char b0[16], nom[120], b3[16], b4[16];
        snprintf(b0, sizeof b0, "%d", v.id);
        snprintf(nom, sizeof nom, "%s %s", v.marca, v.modelo);
        snprintf(b3, sizeof b3, "%d", v.anio);
        snprintf(b4, sizeof b4, "%d", v.kilometraje);
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(v.placa, w[1]); cout << "|"; celda(nom, w[2]);
        cout << "|"; celda(b3, w[3]); cout << "|"; celda(b4, w[4], true); cout << "|"; celda(v.nombrePropietario, w[5]); cout << "|\n";
    }
    lineaTabla("+", "-", "+", w, 6);
    cout << "Total de vehiculos mostrados: " << cantidad << "\n";
}

void menuRegistrarVehiculo() {
    cout << "\n--- REGISTRAR VEHICULO (escriba CANCELAR en cualquier momento para abortar) ---\n";
    Vehiculo d;
    memset(&d, 0, sizeof d);
    if (!leerPlaca("Placa: ", d.placa, sizeof d.placa)) return;
    Vehiculo existente;
    if (obtenerVehiculoPorPlaca(d.placa, existente) == RES_OK) {
        cout << "ERROR: La placa '" << d.placa << "' ya esta registrada.\n";
        return;
    }
    if (!leerTexto("Marca: ", d.marca, sizeof d.marca)) return;
    if (!leerTexto("Modelo: ", d.modelo, sizeof d.modelo)) return;
    if (!leerEntero("Año (1950-2027): ", &d.anio, 1950, 2027)) return;
    if (!leerEntero("Kilometraje: ", &d.kilometraje, 0, INT_MAX)) return;
    if (!leerTexto("Nombre del propietario: ", d.nombrePropietario, sizeof d.nombrePropietario)) return;
    if (!leerCedula("Cedula del propietario: ", d.cedulaPropietario, sizeof d.cedulaPropietario)) return;
    if (!leerTexto("Telefono del propietario: ", d.telefonoPropietario, sizeof d.telefonoPropietario)) return;
    bool ok;
    if (!leerSN("Confirmar el registro (S/N): ", &ok)) return;
    if (!ok) { cout << "Registro descartado.\n"; return; }
    int idNuevo = 0;
    Resultado res = registrarVehiculo(d, &idNuevo);
    if (res == RES_OK) cout << "Vehiculo '" << d.placa << "' (" << d.marca << " " << d.modelo << ") registrado correctamente (ID " << idNuevo << ").\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void menuBuscarVehiculo() {
    cout << "\nBuscar por: 1. Placa   2. Propietario   3. ID\n";
    int modo;
    if (!leerEntero("Seleccione: ", &modo, 1, 3)) return;
    if (modo == 1) {
        char placa[10];
        if (!leerPlaca("Placa exacta: ", placa, sizeof placa)) return;
        Vehiculo v;
        Resultado r = obtenerVehiculoPorPlaca(placa, v);
        if (r == RES_OK) mostrarVehiculo(v);
        else if (r == RES_VEHICULO_NO_EXISTE) cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n";
        else mostrarError(r, 0, 0, 0, 0, 0, 0);
    } else if (modo == 2) {
        char sub[100];
        if (!leerTexto("Nombre del propietario (parcial): ", sub, sizeof sub)) return;
        Vehiculo lista[MAX_RESULTADOS];
        int n;
        bool hayMas;
        Resultado r = buscarVehiculosPorPropietario(sub, lista, MAX_RESULTADOS, &n, &hayMas);
        if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
        if (n == 0) cout << "No hay vehiculos cuyo propietario contenga '" << sub << "'.\n";
        else { mostrarListaVehiculos(lista, n); avisarSiHayMas(hayMas); }
    } else {
        int id;
        if (!leerEntero("ID del vehiculo: ", &id, 1, INT_MAX)) return;
        Vehiculo v;
        long long pos = -1;
        Resultado r = obtenerVehiculoPorID(id, v, &pos);
        if (r == RES_OK || r == RES_VEHICULO_ELIMINADO) {
            // mensaje de depuracion: prueba del acceso directo por calculo de posicion
            cout << "[DEPURACION] Vehiculo ID " << id << " leido en la posicion " << pos << " bytes (header "
                 << sizeof(ArchivoHeader) << " + indice " << (id - 1) << " x " << sizeof(Vehiculo) << " bytes)\n";
            if (r == RES_OK) mostrarVehiculo(v);
            else cout << "El vehiculo con ID " << id << " (placa " << v.placa << ") fue ELIMINADO y no esta disponible.\n";
        }
        else if (r == RES_VEHICULO_NO_EXISTE) cout << "ERROR: No existe un vehiculo con ID " << id << ".\n";
        else mostrarError(r, 0, 0, 0, 0, 0, 0);
    }
}

void menuActualizarVehiculo() {
    cout << "\n--- ACTUALIZAR VEHICULO (escriba CANCELAR para abortar) ---\n";
    char placa[10];
    if (!leerPlaca("Placa del vehiculo a actualizar: ", placa, sizeof placa)) return;
    Vehiculo v;
    Resultado r = obtenerVehiculoPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    mostrarVehiculo(v);
    cout << "(La placa, el kilometraje y la fecha de registro no se modifican)\n";
    Vehiculo d;
    memset(&d, 0, sizeof d);
    if (!leerTexto("Nueva marca: ", d.marca, sizeof d.marca)) return;
    if (!leerTexto("Nuevo modelo: ", d.modelo, sizeof d.modelo)) return;
    if (!leerEntero("Nuevo ano (1950-2027): ", &d.anio, 1950, 2027)) return;
    if (!leerTexto("Nuevo nombre del propietario: ", d.nombrePropietario, sizeof d.nombrePropietario)) return;
    if (!leerCedula("Nueva cedula del propietario: ", d.cedulaPropietario, sizeof d.cedulaPropietario)) return;
    if (!leerTexto("Nuevo telefono del propietario: ", d.telefonoPropietario, sizeof d.telefonoPropietario)) return;
    bool ok;
    if (!leerSN("Confirmar la actualizacion (S/N): ", &ok)) return;
    if (!ok) { cout << "Actualizacion descartada.\n"; return; }
    r = actualizarVehiculo(v.id, d);
    if (r == RES_OK) cout << "Vehiculo '" << placa << "' actualizado correctamente.\n";
    else mostrarError(r, 0, v.id, 0, 0, 0, 0);
}

void menuEliminarVehiculo() {
    cout << "\n--- ELIMINAR VEHICULO (escriba CANCELAR para abortar) ---\n";
    char placa[10];
    if (!leerPlaca("Placa del vehiculo a eliminar: ", placa, sizeof placa)) return;
    Vehiculo v;
    Resultado r = obtenerVehiculoPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    int n = contarOrdenesVehiculo(v.id);
    if (n < 0) { mostrarError(RES_ERROR_ARCHIVO, 0, 0, 0, 0, 0, 0); return; }
    if (n > 0) { mostrarError(RES_VEHICULO_CON_ORDENES, 0, v.id, 0, 0, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la eliminacion (S/N): ", &ok)) return;
    if (!ok) { cout << "Eliminacion descartada.\n"; return; }
    r = eliminarVehiculo(v.id);
    if (r == RES_OK) cout << "Vehiculo '" << placa << "' eliminado (borrado logico: el registro se conserva en el archivo).\n";
    else mostrarError(r, 0, v.id, 0, 0, 0, 0);
}

void menuListarVehiculos() {
    Vehiculo lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado r = listarVehiculos(lista, MAX_RESULTADOS, &n, &hayMas);
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay vehiculos registrados.\n";
    else { mostrarListaVehiculos(lista, n); avisarSiHayMas(hayMas); }
}

void menuVehiculos() {
    const char* items[] = {"1. Registrar vehiculo", "2. Buscar vehiculo", "3. Actualizar vehiculo",
                           "4. Eliminar vehiculo", "5. Listar vehiculos", "0. Volver al menu principal"};
    while (!gEOF) {
        cout << "\n";
        caja("GESTION DE VEHICULOS", nullptr, items, 6);
        int op;
        if (!leerOpcion(&op, 5)) continue;
        switch (op) {
            case 1: menuRegistrarVehiculo(); break;
            case 2: menuBuscarVehiculo(); break;
            case 3: menuActualizarVehiculo(); break;
            case 4: menuEliminarVehiculo(); break;
            case 5: menuListarVehiculos(); break;
            case 0: return;
        }
    }
}


// MECANICOS 
    void mostrarMecanico(const Mecanico& m) {
    int abiertas = contarOrdenesAbiertasMecanico(m.id);
    cout << "\nMecanico: " << m.nombre << " (" << m.especialidad << ")" << (m.eliminado ? "  *** DADO DE BAJA ***" : "") << "\n";
    cout << "  Cedula        : " << m.cedula << "\n";
    cout << "  Ingreso       : " << m.fechaIngreso << " (ID " << m.id << ")\n";
    cout << "  ordenes abiertas: " << (abiertas < 0 ? 0 : abiertas) << "\n";
}

void mostrarListaMecanicos(const Mecanico* lista, int cantidad) {
    const int w[] = {6, 24, 16, 16, 13, 10, 10};
    cout << "\n";
    lineaTabla("+", "+", "+", w, 7);
    cout << "|"; celda("ID", w[0]); cout << "|"; celda("Nombre", w[1]); cout << "|"; celda("cedula", w[2]);
    cout << "|"; celda("Especialidad", w[3]); cout << "|"; celda("Ingreso", w[4]); cout << "|"; celda("Abiertas", w[5]);
    cout << "|"; celda("Estado", w[6]); cout << "|\n";
    lineaTabla("+", "+", "+", w, 7);
    for (int i = 0; i < cantidad; i++) {
        const Mecanico& m = lista[i];
        char b0[16], b5[16];
        int abiertas = contarOrdenesAbiertasMecanico(m.id);
        snprintf(b0, sizeof b0, "%d", m.id);
        snprintf(b5, sizeof b5, "%d", abiertas < 0 ? 0 : abiertas);
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(m.nombre, w[1]); cout << "|"; celda(m.cedula, w[2]);
        cout << "|"; celda(m.especialidad, w[3]); cout << "|"; celda(m.fechaIngreso, w[4]); cout << "|"; celda(b5, w[5], true);
        cout << "|"; celda(m.eliminado ? "BAJA" : "ACTIVO", w[6]); cout << "|\n";
    }
    lineaTabla("+", "+", "+", w, 7);
    cout << "Total de mecanicos mostrados: " << cantidad << "\n";
}

void menuRegistrarMecanico() {
    cout << "\n--- REGISTRAR MECANICO (escriba CANCELAR para abortar) ---\n";
    Mecanico d;
    memset(&d, 0, sizeof d);
    if (!leerTexto("Nombre completo: ", d.nombre, sizeof d.nombre)) return;
    if (!leerCedula("Cedula: ", d.cedula, sizeof d.cedula)) return;
    if (!leerEspecialidad("Especialidad (MOTOR/FRENOS/ELECTRICIDAD/SUSPENSION/GENERAL): ", d.especialidad, sizeof d.especialidad)) return;
    if (!leerFecha("Fecha de ingreso (YYYY-MM-DD): ", d.fechaIngreso)) return;
    bool ok;
    if (!leerSN("Confirmar el registro? (S/N): ", &ok)) return;
    if (!ok) { cout << "Registro descartado.\n"; return; }
    int idNuevo = 0;
    Resultado res = registrarMecanico(d, &idNuevo);
    if (res == RES_OK) cout << "Mecanico '" << d.nombre << "' (" << d.especialidad << ") registrado correctamente (ID " << idNuevo << ").\n";
    else if (res == RES_DUPLICADO) cout << "ERROR: La cedula '" << d.cedula << "' ya está registrada para otro mecanico.\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void menuBuscarMecanico() {
    int id;
    if (!leerEntero("ID del mecanico: ", &id, 1, INT_MAX)) return;
    Mecanico m;
    Resultado r = obtenerMecanicoPorID(id, m);
    if (r == RES_OK || r == RES_MECANICO_DADO_BAJA) mostrarMecanico(m);
    else if (r == RES_MECANICO_NO_EXISTE) cout << "ERROR: No existe un mecanico con ID " << id << ".\n";
    else mostrarError(r, 0, 0, 0, 0, 0, 0);
}

void menuListarMecanicos() {
    Mecanico lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado r = listarMecanicos(lista, MAX_RESULTADOS, &n, &hayMas);
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay mecanicos registrados.\n";
    else { mostrarListaMecanicos(lista, n); avisarSiHayMas(hayMas); }
}

void menuDarBajaMecanico() {
    cout << "\n--- DAR DE BAJA MECANICO (escriba CANCELAR para abortar) ---\n";
    Mecanico lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado r = listarMecanicos(lista, MAX_RESULTADOS, &n, &hayMas);
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) { cout << "No hay mecanicos registrados.\n"; return; }
    mostrarListaMecanicos(lista, n);
    avisarSiHayMas(hayMas);
    int id;
    if (!leerEntero("ID del mecanico a dar de baja (segun la lista): ", &id, 1, INT_MAX)) return;
    Mecanico m;
    r = obtenerMecanicoPorID(id, m);
    if (r == RES_MECANICO_NO_EXISTE) { cout << "ERROR: No existe un mecanico con ID " << id << ".\n"; return; }
    if (r == RES_MECANICO_DADO_BAJA) { cout << "ERROR: El mecanico '" << m.nombre << "' ya estaba dado de baja.\n"; return; }
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la baja del mecanico? (S/N): ", &ok)) return;
    if (!ok) { cout << "Baja descartada.\n"; return; }
    r = darDeBajaMecanico(id);
    if (r == RES_OK) cout << "Mecanico '" << m.nombre << "' dado de baja. Su historial de ordenes se conserva.\n";
    else mostrarError(r, 0, 0, id, 0, 0, 0);
}

void menuMecanicos() {
    const char* items[] = {"1. Registrar mecanico", "2. Buscar mecanico por ID", "3. Listar mecanicos",
                           "4. Dar de baja mecanico", "0. Volver al menu principal"};
    while (!gEOF) {
        cout << "\n";
        caja("GESTION DE MECANICOS", nullptr, items, 5);
        int op;
        if (!leerOpcion(&op, 4)) continue;
        switch (op) {
            case 1: menuRegistrarMecanico(); break;
            case 2: menuBuscarMecanico(); break;
            case 3: menuListarMecanicos(); break;
            case 4: menuDarBajaMecanico(); break;
            case 0: return;
        }
    }
}

//REPUESTOS
void mostrarRepuesto(const Repuesto& r) {
    char fecha[24];
    fmtFechaHora(fecha, sizeof fecha, r.fechaCreacion);
    cout << "\nRepuesto: " << r.codigo << " - " << r.nombre << " (" << r.marca << ")\n";
    cout << "  Precio vigente : " << std::fixed;
    cout.precision(2);
    cout << r.precio << "\n";
    cout << "  Stock          : " << r.stock << " (minimo: " << r.stockMinimo << ")"
         << (estaBajoStock(&r) ? "  *** BAJO STOCK ***" : "") << "\n";
    cout << "  Registrado     : " << fecha << " (ID " << r.id << ")\n";
}

void mostrarListaRepuestos(const Repuesto* lista, int cantidad) {
    const int w[] = {6, 11, 26, 12, 10, 8, 7, 14};
    cout << "\n";
    lineaTabla("+", "+", "+", w, 8);
    cout << "|"; celda("ID", w[0]); cout << "|"; celda("Codigo", w[1]); cout << "|"; celda("Nombre", w[2]);
    cout << "|"; celda("Marca", w[3]); cout << "|"; celda("Precio", w[4]); cout << "|"; celda("Stock", w[5]);
    cout << "|"; celda("Mín", w[6]); cout << "|"; celda("Estado", w[7]); cout << "|\n";
    lineaTabla("+", "+", "+", w, 8);
    for (int i = 0; i < cantidad; i++) {
        const Repuesto& r = lista[i];
        char b0[16], b4[24], b5[16], b6[16];
        snprintf(b0, sizeof b0, "%d", r.id);
        fmtMoneda(b4, sizeof b4, r.precio);
        snprintf(b5, sizeof b5, "%d", r.stock);
        snprintf(b6, sizeof b6, "%d", r.stockMinimo);
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(r.codigo, w[1]); cout << "|"; celda(r.nombre, w[2]);
        cout << "|"; celda(r.marca, w[3]); cout << "|"; celda(b4, w[4], true); cout << "|"; celda(b5, w[5], true);
        cout << "|"; celda(b6, w[6], true); cout << "|"; celda(estaBajoStock(&r) ? "BAJO STOCK" : "OK", w[7]); cout << "|\n";
    }
    lineaTabla("+", "+", "+", w, 8);
    cout << "Total de repuestos mostrados: " << cantidad << "\n";
}

void menuRegistrarRepuesto() {
    cout << "\n--- REGISTRAR REPUESTO (escriba CANCELAR para abortar) ---\n";
    Repuesto d;
    memset(&d, 0, sizeof d);
    if (!leerCodigo("Código: ", d.codigo, sizeof d.codigo)) return;
    Repuesto existente;
    if (obtenerRepuestoPorCodigo(d.codigo, existente) == RES_OK) {
        cout << "ERROR: El codigo '" << d.codigo << "' ya esta registrado.\n";
        return;
    }
    if (!leerTexto("Nombre: ", d.nombre, sizeof d.nombre)) return;
    if (!leerTexto("Marca: ", d.marca, sizeof d.marca)) return;
    if (!leerFloat("Precio unitario (> 0): ", &d.precio, 0, true)) return;
    if (!leerEntero("Stock inicial (>= 0): ", &d.stock, 0, INT_MAX)) return;
    if (!leerEntero("Stock mínimo (>= 0): ", &d.stockMinimo, 0, INT_MAX)) return;
    bool ok;
    if (!leerSN("Confirmar el registro? (S/N): ", &ok)) return;
    if (!ok) { cout << "Registro descartado.\n"; return; }
    int idNuevo = 0;
    Resultado res = registrarRepuesto(d, &idNuevo);
    if (res == RES_OK) cout << "Repuesto '" << d.codigo << " - " << d.nombre << "' registrado correctamente (ID " << idNuevo << ").\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void menuBuscarRepuesto() {
    cout << "\nBuscar por: 1. ID   2. Codigo o nombre parcial\n";
    int modo;
    if (!leerEntero("Seleccione: ", &modo, 1, 2)) return;
    if (modo == 1) {
        int id;
        if (!leerEntero("ID del repuesto: ", &id, 1, INT_MAX)) return;
        Repuesto r;
        Resultado res = obtenerRepuestoPorID(id, r);
        if (res == RES_OK) mostrarRepuesto(r);
        else if (res == RES_REPUESTO_ELIMINADO) cout << "El repuesto con ID " << id << " ('" << r.nombre << "') fue ELIMINADO y no esta disponible.\n";
        else if (res == RES_REPUESTO_NO_EXISTE) cout << "ERROR: No existe un repuesto con ID " << id << ".\n";
        else mostrarError(res, 0, 0, 0, 0, 0, 0);
    } else {
        char sub[100];
        if (!leerTexto("Codigo o nombre (parcial): ", sub, sizeof sub)) return;
        Repuesto lista[MAX_RESULTADOS];
        int n;
        bool hayMas;
        Resultado res = buscarRepuestosPorTexto(sub, lista, MAX_RESULTADOS, &n, &hayMas);
        if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
        if (n == 0) cout << "No hay repuestos que coincidan con '" << sub << "'.\n";
        else { mostrarListaRepuestos(lista, n); avisarSiHayMas(hayMas); }
    }
}

void menuEntradaMercancia() {
    cout << "\n--- ENTRADA DE MERCANCÍA (escriba CANCELAR para abortar) ---\n";
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = obtenerRepuestoPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    cout << "Repuesto: " << r.nombre << " - stock actual: " << r.stock << "\n";
    int cant;
    if (!leerEntero("Cantidad que ingresa (> 0): ", &cant, 1, INT_MAX)) return;
    bool ok;
    if (!leerSN("Confirmar la entrada? (S/N): ", &ok)) return;
    if (!ok) { cout << "Entrada descartada.\n"; return; }
    int antes = r.stock;
    res = registrarEntradaMercancia(r.id, cant);
    if (res == RES_OK) {
        Repuesto despues;
        obtenerRepuestoPorID(r.id, despues);
        cout << "Entrada registrada. Stock de '" << r.nombre << "': " << antes << " -> " << despues.stock << ".\n";
    } else mostrarError(res, 0, 0, 0, r.id, cant, 0);
}

void menuCambiarPrecio() {
    cout << "\n--- CAMBIAR PRECIO (escriba CANCELAR para abortar) ---\n";
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = obtenerRepuestoPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    cout << fixed;
    cout.precision(2);
    cout << "Repuesto: " << r.nombre << " - precio actual: " << r.precio << "\n";
    float nuevo;
    if (!leerFloat("Nuevo precio (> 0): ", &nuevo, 0, true)) return;
    bool ok;
    if (!leerSN("Confirmar el cambio de precio? (S/N): ", &ok)) return;
    if (!ok) { cout << "Cambio descartado.\n"; return; }
    float antes = r.precio;
    res = cambiarPrecioRepuesto(r.id, nuevo);
    if (res == RES_OK) cout << "Precio de '" << r.nombre << "': " << antes << " -> " << nuevo
                            << " (las ordenes ya registradas no cambian).\n";
    else mostrarError(res, 0, 0, 0, r.id, 0, 0);
}

void menuEliminarRepuesto() {
    cout << "\n--- ELIMINAR REPUESTO (escriba CANCELAR para abortar) ---\n";
    char cod[20];
    if (!leerCodigo("Código del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = obtenerRepuestoPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    bool enUso;
    res = repuestoEnUso(r.id, &enUso);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (enUso) { mostrarError(RES_REPUESTO_EN_USO, 0, 0, 0, r.id, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la eliminacion? (S/N): ", &ok)) return;
    if (!ok) { cout << "Eliminación descartada.\n"; return; }
    res = eliminarRepuesto(r.id);
    if (res == RES_OK) cout << "Repuesto '" << cod << "' eliminado (borrado logico).\n";
    else mostrarError(res, 0, 0, 0, r.id, 0, 0);
}

void menuListarRepuestos() {
    Repuesto lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado res = listarRepuestos(lista, MAX_RESULTADOS, &n, &hayMas);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay repuestos registrados.\n";
    else { mostrarListaRepuestos(lista, n); avisarSiHayMas(hayMas); }
}

void menuInventario() {
    const char* items[] = {"1. Registrar repuesto", "2. Buscar repuesto", "3. Registrar entrada de mercancia",
                           "4. Cambiar precio", "5. Eliminar repuesto", "6. Listar repuestos",
                           "0. Volver al menu principal"};
    while (!gEOF) {
        cout << "\n";
        caja("INVENTARIO DE REPUESTOS", nullptr, items, 7);
        int op;
        if (!leerOpcion(&op, 6)) continue;
        switch (op) {
            case 1: menuRegistrarRepuesto(); break;
            case 2: menuBuscarRepuesto(); break;
            case 3: menuEntradaMercancia(); break;
            case 4: menuCambiarPrecio(); break;
            case 5: menuEliminarRepuesto(); break;
            case 6: menuListarRepuestos(); break;
            case 0: return;
        }
    }
}

//ORDENES        
void mostrarOrden(const OrdenServicio& o) {
    const int W1 = 10, W2 = 25, W3 = 6, W4 = 10, W5 = 12;
    const int INNER = W1 + W2 + W3 + W4 + W5 + 4;   // ancho interior de la caja
    const int LABEL = W1 + W2 + W3 + W4 + 3;        // ancho de las etiquetas de totales
    char linea[400], tmp[200];
    Vehiculo v;
    Mecanico m; 
    bool hayV = cargarVehiculo(o.idVehiculo, v);
    bool hayM = cargarMecanico(o.idMecanico, m);  
  
    auto fila = [&](const char* txt) {
        cout << "| "; imprimirPad(txt, INNER - 2, false); cout << " |\n";
    };

    cout << "\n+"; rep("-", INNER); cout << "+\n";
    snprintf(tmp, sizeof tmp, "ORDEN DE SERVICIO #%d", o.id);
    {
        int izq = (INNER - largoUtf8(tmp)) / 2;
        cout << "|" << string(izq, ' '); imprimirPad(tmp, INNER - izq, false); cout << "|\n";
    }
   
    cout << "+"; rep("-", INNER); cout << "+\n";
    snprintf(linea, sizeof linea, "Estado   : %-10s Apertura: %s", o.estado, o.fechaApertura);
    fila(linea);
    snprintf(linea, sizeof linea, "Cierre   : %s", o.fechaCierre[0] ? o.fechaCierre : "-");
    fila(linea);
    if (hayV) snprintf(linea, sizeof linea, "Vehiculo : %s - %s %s %d (%d km)", v.placa, v.marca, v.modelo, v.anio, v.kilometraje);
    else snprintf(linea, sizeof linea, "Vehiculo : (no disponible)");
    fila(linea);
    snprintf(linea, sizeof linea, "Dueno    : %s", hayV ? v.nombrePropietario : "-");
    fila(linea);
    if (hayM) snprintf(linea, sizeof linea, "Mecanico : %s (%s)%s", m.nombre, m.especialidad, m.eliminado ? " - DADO DE BAJA" : "");
    else snprintf(linea, sizeof linea, "Mecanico : (no disponible)");
    fila(linea);
    snprintf(linea, sizeof linea, "Km ingreso: %d", o.kilometrajeIngreso);
    fila(linea);
    snprintf(linea, sizeof linea, "Falla    : %s", o.descripcionFalla);
    fila(linea);

    const int w[] = {W1, W2, W3, W4, W5};
    lineaTabla("+", "+", "+", w, 5);
    cout << "|"; celda("Codigo", W1); cout << "|"; celda("Repuesto", W2); cout << "|"; celda("Cant", W3);
    cout << "|"; celda("P.Unit", W4); cout << "|"; celda("Total", W5); cout << "|\n";
    lineaTabla("+", "+", "+", w, 5);
    for (int i = 0; i < o.numDetalles && i < MAX_DETALLES; i++) {
        const DetalleOrden& d = o.detalles[i];
        Repuesto r;
        bool hayR = cargarRepuesto(d.idRepuesto, r);
        char b3[16], b4[24], b5[24];
        snprintf(b3, sizeof b3, "%d", d.cantidad);
        fmtMoneda(b4, sizeof b4, d.precioUnitario);
        fmtMoneda(b5, sizeof b5, d.cantidad * d.precioUnitario);
        cout << "|"; celda(hayR ? r.codigo : "?", W1); cout << "|"; celda(hayR ? r.nombre : "?", W2);
        cout << "|"; celda(b3, W3, true); cout << "|"; celda(b4, W4, true); cout << "|"; celda(b5, W5, true); cout << "|\n";
    }
    cout << "+"; rep("-", W1); cout << "+"; rep("-", W2); cout << "+"; rep("-", W3); cout << "+";
    rep("-", W4); cout << "+"; rep("-", W5); cout << "+\n";
    char val[24];
    fmtMoneda(val, sizeof val, calcularSubtotalRepuestos(&o));
    cout << "|"; celda("Repuestos", LABEL); cout << "|"; celda(val, W5, true); cout << "|\n";
    fmtMoneda(val, sizeof val, o.manoObra);
    cout << "|"; celda("Mano de obra", LABEL); cout << "|"; celda(val, W5, true); cout << "|\n";
    fmtMoneda(val, sizeof val, calcularTotalOrden(&o));
    cout << "|"; celda("TOTAL", LABEL); cout << "|"; celda(val, W5, true); cout << "|\n";
    cout << "+"; rep("-", LABEL); cout << "+"; rep("-", W5); cout << "+\n";
    cout << "Lineas de detalle: " << o.numDetalles << " (maximo por orden: " << MAX_DETALLES << ")\n";
}

void mostrarListaOrdenes(const OrdenServicio* lista, int cantidad) {
    const int w[] = {7, 11, 30, 24, 12, 12};
    cout << "\n";
    lineaTabla("+", "+", "+", w, 6);
    cout << "|"; celda("Orden", w[0]); cout << "|"; celda("Estado", w[1]); cout << "|"; celda("vehiculo", w[2]);
    cout << "|"; celda("Mecanico", w[3]); cout << "|"; celda("Apertura", w[4]); cout << "|"; celda("Total", w[5]); cout << "|\n";
    lineaTabla("+", "+", "+", w, 6);
    for (int i = 0; i < cantidad; i++) {
        const OrdenServicio& o = lista[i];
        Vehiculo v;
        Mecanico m;
        bool hayV = cargarVehiculo(o.idVehiculo, v);
        bool hayM = cargarMecanico(o.idMecanico, m);
        char b0[16], veh[160], mec[130], tot[24];
        snprintf(b0, sizeof b0, "#%d", o.id);
        if (hayV) snprintf(veh, sizeof veh, "%s - %s %s", v.placa, v.marca, v.modelo);
        else snprintf(veh, sizeof veh, "-");
        if (hayM) snprintf(mec, sizeof mec, "%s%s", m.nombre, m.eliminado ? " (BAJA)" : "");
        else snprintf(mec, sizeof mec, "-");
        fmtMoneda(tot, sizeof tot, calcularTotalOrden(&o));
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(o.estado, w[1]); cout << "|"; celda(veh, w[2]);
        cout << "|"; celda(mec, w[3]); cout << "|"; celda(o.fechaApertura, w[4]);
        cout << "|"; celda(tot, w[5], true); cout << "|\n";
    }
    lineaTabla("+", "+", "+", w, 6);
    cout << "Total de ordenes mostradas: " << cantidad << "\n";
}

void menuAbrirOrden() {
    cout << "\n--- ABRIR ORDEN DE SERVICIO (escriba CANCELAR para abortar) ---\n";
    Mecanico lm[MAX_RESULTADOS];
    int nm;
    bool hayMas;
    Resultado res = listarMecanicos(lm, MAX_RESULTADOS, &nm, &hayMas);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (nm == 0) { cout << "ERROR: No hay mecanicos registrados.\n"; return; }
    mostrarListaMecanicos(lm, nm);
    avisarSiHayMas(hayMas);
    char placa[10];
    if (!leerPlaca("Placa del vehiculo: ", placa, sizeof placa)) return;
    Vehiculo v;
    res = obtenerVehiculoPorPlaca(placa, v);
    if (res == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    int idMec;
    if (!leerEntero("ID del mecanico responsable (segun la lista): ", &idMec, 1, INT_MAX)) return;
    Mecanico m;
    res = obtenerMecanicoPorID(idMec, m);
    if (res == RES_MECANICO_NO_EXISTE) { cout << "ERROR: No existe un mecanico con ID " << idMec << ".\n"; return; }
    if (res == RES_MECANICO_DADO_BAJA) { mostrarError(res, 0, 0, idMec, 0, 0, 0); return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    int km;
    if (!leerEntero("Kilometraje de ingreso: ", &km, 0, INT_MAX)) return;
    char falla[200];
    if (!leerTexto("Falla reportada: ", falla, sizeof falla)) return;
    bool ok;
    if (!leerSN("Confirmar la apertura de la orden (S/N): ", &ok)) return;
    if (!ok) { cout << "Apertura descartada.\n"; return; }
    int idNueva = 0;
    res = abrirOrden(v.id, m.id, km, falla, &idNueva);
    if (res == RES_OK) cout << "Orden #" << idNueva << " abierta para el vehiculo '" << placa << "' (mecanico: " << m.nombre << ").\n";
    else mostrarError(res, 0, v.id, m.id, 0, 0, km);
}

void menuAgregarRepuestoOrden() {
    cout << "\n--- AGREGAR REPUESTO A ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("Numero de orden: ", &idOrden, 1, INT_MAX)) return;
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = obtenerRepuestoPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    int cant;
    if (!leerEntero("Cantidad (> 0): ", &cant, 1, INT_MAX)) return;
    res = agregarRepuestoAOrden(idOrden, r.id, cant);
    if (res == RES_OK) {
        Repuesto despues;
        obtenerRepuestoPorID(r.id, despues);
        cout << "Se agregaron " << cant << " unidad(es) de '" << r.nombre << "' a la orden #" << idOrden
             << ". Stock restante: " << despues.stock << ".\n";
    } else mostrarError(res, idOrden, 0, 0, r.id, cant, 0);
}

void menuQuitarRepuestoOrden() {
    cout << "\n--- QUITAR REPUESTO DE ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("Numero de orden: ", &idOrden, 1, INT_MAX)) return;
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = obtenerRepuestoPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    res = quitarRepuestoDeOrden(idOrden, r.id);
    if (res == RES_OK) {
        Repuesto despues;
        obtenerRepuestoPorID(r.id, despues);
        cout << "Se quito '" << r.nombre << "' de la orden #" << idOrden << ". Stock: " << r.stock
             << " -> " << despues.stock << ".\n";
    } else mostrarError(res, idOrden, 0, 0, r.id, 0, 0);
}

void menuCerrarOrden() {
    cout << "\n--- CERRAR ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("numero de orden: ", &idOrden, 1, INT_MAX)) return;
    OrdenServicio o;
    Resultado res = obtenerOrdenPorID(idOrden, o);
    if (res != RES_OK) { mostrarError(res, idOrden, 0, 0, 0, 0, 0); return; }
    float mano;
    if (!leerFloat("Mano de obra (>= 0): ", &mano, 0, false)) return;
    bool ok;
    if (!leerSN("Confirmar el cierre de la orden? (S/N): ", &ok)) return;
    if (!ok) { cout << "Cierre descartado.\n"; return; }
    res = cerrarOrden(idOrden, mano);
    if (res == RES_OK) {
        obtenerOrdenPorID(idOrden, o);                 // se relee: ahora esta CERRADA y con su mano de obra
        cout << fixed;
        cout.precision(2);
        cout << "Orden #" << idOrden << " cerrada. Total: " << calcularTotalOrden(&o) << ".\n";
    } else mostrarError(res, idOrden, 0, 0, 0, 0, 0);
}

void menuAnularOrden() {
    cout << "\n--- ANULAR ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("numero de orden: ", &idOrden, 1, INT_MAX)) return;
    OrdenServicio o;
    Resultado res = obtenerOrdenPorID(idOrden, o);
    if (res != RES_OK) { mostrarError(res, idOrden, 0, 0, 0, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la anulación? Se devolverá el stock al inventario (S/N): ", &ok)) return;
    if (!ok) { cout << "Anulación descartada.\n"; return; }
    res = anularOrden(idOrden);
    if (res == RES_OK) cout << "Orden #" << idOrden << " ANULADA. El inventario fue restituido.\n";
    else mostrarError(res, idOrden, 0, 0, 0, 0, 0);
}

void menuVerDetalleOrden() {
    int idOrden;
    if (!leerEntero("numero de orden: ", &idOrden, 1, INT_MAX)) return;
    OrdenServicio o;
    long long pos = -1;
    Resultado res = obtenerOrdenPorID(idOrden, o, &pos);
    if (res == RES_OK) {
        cout << "[DEPURACION] Orden #" << idOrden << " leida en la posicion " << pos << " bytes\n";
        mostrarOrden(o);
    } else mostrarError(res, idOrden, 0, 0, 0, 0, 0);
}

void menuListarOrdenes() {
    cout << "\nListar: 1. Todas   2. Por estado   3. Historial de un vehiculo\n";
    int modo;
    if (!leerEntero("Seleccione: ", &modo, 1, 3)) return;
    int n = 0;
    bool hayMas = false;
    OrdenServicio lista[MAX_RESULTADOS];
    Resultado res;
    if (modo == 1) {
        res = listarOrdenes(lista, MAX_RESULTADOS, &n, &hayMas);
    } else if (modo == 2) {
        string t;
        while (true) {
            if (!leerLinea("Estado (ABIERTA/CERRADA/ANULADA): ", t)) return;
            mayusculas(t);
            if (t == "ABIERTA" || t == "CERRADA" || t == "ANULADA") break;
            cout << "ERROR: Estado inválido.\n";
        }
        res = listarOrdenesPorEstado(t.c_str(), lista, MAX_RESULTADOS, &n, &hayMas);
    } else {
        char placa[10];
        if (!leerPlaca("Placa del vehiculo: ", placa, sizeof placa)) return;
        Vehiculo v;
        res = obtenerVehiculoPorPlaca(placa, v);
        if (res == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
        if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
        res = listarOrdenesPorVehiculo(v.id, lista, MAX_RESULTADOS, &n, &hayMas);
    }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay ordenes que mostrar.\n";
    else { mostrarListaOrdenes(lista, n); avisarSiHayMas(hayMas); }
}

void menuOrdenes() {
    const char* items[] = {"1. Abrir orden", "2. Agregar repuesto a orden", "3. Quitar repuesto de orden",
                           "4. Cerrar orden", "5. Anular orden", "6. Ver detalle de orden",
                           "7. Listar ordenes", "0. Volver al menu principal"};
    while (!gEOF) {
        cout << "\n";
        caja("ORDENES DE SERVICIO", nullptr, items, 8);
        int op;
        if (!leerOpcion(&op, 7)) continue;
        switch (op) {
            case 1: menuAbrirOrden(); break;
            case 2: menuAgregarRepuestoOrden(); break;
            case 3: menuQuitarRepuestoOrden(); break;
            case 4: menuCerrarOrden(); break;
            case 5: menuAnularOrden(); break;
            case 6: menuVerDetalleOrden(); break;
            case 7: menuListarOrdenes(); break;
            case 0: return;
        }
    }
}

// ---------------- REPORTES ----------------
void menuReporteHistorial() {
    cout << "\n--- REPORTE 1: HISTORIAL DE VEHICULO (escriba CANCELAR para abortar) ---\n";
    char placa[10];
    if (!leerPlaca("Placa del vehiculo: ", placa, sizeof placa)) return;
    Vehiculo v;
    OrdenServicio ordenes[MAX_RESULTADOS];
    int n;
    bool hayMas;
    float totalFacturado;
    Resultado res = reporteHistorialVehiculo(placa, v, ordenes, MAX_RESULTADOS, &n, &hayMas, &totalFacturado);
    if (res == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    mostrarVehiculo(v);
    if (n == 0) cout << "\nEl vehiculo no tiene ordenes registradas.\n";
    else {
        const int w[] = {7, 12, 24, 11, 12};
        cout << "\n";
        lineaTabla("+", "+", "+", w, 5);
        cout << "|"; celda("Orden", w[0]); cout << "|"; celda("Fecha", w[1]); cout << "|"; celda("Mecanico", w[2]);
        cout << "|"; celda("Estado", w[3]); cout << "|"; celda("Total", w[4]); cout << "|\n";
        lineaTabla("+", "+", "+", w, 5);
        for (int i = 0; i < n; i++) {
            Mecanico m;
            bool hayM = cargarMecanico(ordenes[i].idMecanico, m);
            char b0[16], mec[130], tot[24];
            snprintf(b0, sizeof b0, "#%d", ordenes[i].id);
            if (hayM) snprintf(mec, sizeof mec, "%s%s", m.nombre, m.eliminado ? " (BAJA)" : "");
            else snprintf(mec, sizeof mec, "-");
            fmtMoneda(tot, sizeof tot, calcularTotalOrden(&ordenes[i]));
            cout << "|"; celda(b0, w[0]); cout << "|"; celda(ordenes[i].fechaApertura, w[1]); cout << "|"; celda(mec, w[2]);
            cout << "|"; celda(ordenes[i].estado, w[3]); cout << "|"; celda(tot, w[4], true); cout << "|\n";
        }
        lineaTabla("+", "+", "+", w, 5);
        avisarSiHayMas(hayMas);
    }
    cout << fixed;
    cout << setprecision(2);
    cout << "Total facturado en ordenes CERRADAS: " << totalFacturado << "\n";
}

void menuReporteRepuestos() {
    cout << "\n--- REPORTE 2: REPUESTOS MAS UTILIZADOS (ordenes CERRADAS) ---\n";
    FilaUsoRepuesto filas[TOP_REPUESTOS];
    int n;
    Resultado res = reporteRepuestosMasUsados(filas, &n);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) { cout << "No hay repuestos consumidos en ordenes cerradas.\n"; return; }
    const int w[] = {6, 11, 30, 10};
    cout << "\n";
    lineaTabla("╔", "╦", "╗", w, 4);
    cout << "║"; celda("Pos", w[0]); cout << "║"; celda("Codigo", w[1]); cout << "║"; celda("Repuesto", w[2]);
    cout << "║"; celda("Unidades", w[3]); cout << "║\n";
    lineaTabla("╠", "╬", "╣", w, 4);
    for (int i = 0; i < n; i++) {
        Repuesto r;
        bool hayR = cargarRepuesto(filas[i].idRepuesto, r);
        char b0[16], b3[16];
        snprintf(b0, sizeof b0, "%d", i + 1);
        snprintf(b3, sizeof b3, "%d", filas[i].unidades);
        cout << "║"; celda(b0, w[0], true); cout << "║"; celda(hayR ? r.codigo : "?", w[1]); cout << "║"; celda(hayR ? r.nombre : "?", w[2]);
        cout << "║"; celda(b3, w[3], true); cout << "║\n";
    }
    lineaTabla("╚", "╩", "╝", w, 4);
}

void menuReporteFacturacion() {
    cout << "\n--- REPORTE 3: FACTURACION POR MECANICO (ordenes CERRADAS) ---\n";
    FilaFacturacion filas[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado res = reporteFacturacionMecanicos(filas, MAX_RESULTADOS, &n, &hayMas);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) { cout << "No hay mecanicos registrados.\n"; return; }
    const int w[] = {26, 11, 11, 11};
    cout << "\n";
    lineaTabla("╔", "╦", "╗", w, 4);
    cout << "║"; celda("Mecánico", w[0]); cout << "║"; celda("ordenes", w[1]); cout << "║"; celda("M. obra", w[2]);
    cout << "║"; celda("Repuestos", w[3]); cout << "║\n";
    lineaTabla("╠", "╬", "╣", w, 4);
    for (int i = 0; i < n; i++) {
        char nom[130], b1[16], b2[24], b3[24];
        snprintf(nom, sizeof nom, "%s%s", filas[i].mecanico.nombre, filas[i].mecanico.eliminado ? " (BAJA)" : "");
        snprintf(b1, sizeof b1, "%d", filas[i].ordenesCerradas);
        fmtMoneda(b2, sizeof b2, filas[i].manoObra);
        fmtMoneda(b3, sizeof b3, filas[i].repuestos);
        cout << "║"; celda(nom, w[0]); cout << "║"; celda(b1, w[1], true); cout << "║"; celda(b2, w[2], true);
        cout << "║"; celda(b3, w[3], true); cout << "║\n";
    }
    lineaTabla("╚", "╩", "╝", w, 4);
    avisarSiHayMas(hayMas);
}

void menuReportes() {
    const char* items[] = {"1. Historial de vehiculo", "2. Repuestos mas utilizados", "3. Facturacion por mecanico",
                           "0. Volver al menu principal"};
    while (!gEOF) {
        cout << "\n";
        caja("REPORTES", nullptr, items, 4);
        int op;
        if (!leerOpcion(&op, 3)) continue;
        switch (op) {
            case 1: menuReporteHistorial(); break;
            case 2: menuReporteRepuestos(); break;
            case 3: menuReporteFacturacion(); break;
            case 0: return;
        }
    }
}

// ---------------- MANTENIMIENTO ----------------
static void filaDoble(const char* txt, bool centrar) {
    const int ancho = 55;
    cout << "║";
    if (centrar) {
        int izq = (ancho - largoUtf8(txt)) / 2;
        if (izq < 0) izq = 0;
        cout << string(izq, ' ');
        imprimirPad(txt, ancho - izq, false);
    } else {
        cout << ' ';
        imprimirPad(txt, ancho - 1, false);
    }
    cout << "║\n";
}

static void bordeDoble(const char* izq, const char* der) {
    cout << izq; rep("═", 55); cout << der << "\n";
}

void menuVerificarIntegridad() {
    cout << "\n--- VERIFICACION DE INTEGRIDAD ---\n";
    ReporteIntegridad r;
    Resultado res = verificarIntegridad(r);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    for (int i = 0; i < r.mensajesGuardados; i++) cout << "ROTO: " << r.mensajes[i] << "\n";
    if (r.problemas > r.mensajesGuardados)
        cout << "... y " << (r.problemas - r.mensajesGuardados) << " problema(s) mas no listados.\n";
    char l[100];
    cout << "\n";
    bordeDoble("╔", "╗");
    filaDoble("REPORTE DE INTEGRIDAD DEL SISTEMA", true);
    bordeDoble("╠", "╣");
    snprintf(l, sizeof l, "vehiculos verificados : %d", r.vehiculos); filaDoble(l, false);
    snprintf(l, sizeof l, "mecanicos verificados : %d", r.mecanicos); filaDoble(l, false);
    snprintf(l, sizeof l, "Repuestos verificados : %d", r.repuestos); filaDoble(l, false);
    snprintf(l, sizeof l, "ordenes verificadas   : %d", r.ordenes); filaDoble(l, false);
    filaDoble("", false);
    snprintf(l, sizeof l, "Problemas encontrados : %d", r.problemas); filaDoble(l, false);
    filaDoble(r.problemas == 0 ? "Estado: SISTEMA ÍNTEGRO" : "Estado: SISTEMA CON PROBLEMAS", false);
    bordeDoble("╚", "╝");
}

void menuCrearBackup() {
    cout << "\n--- RESPALDO DE DATOS ---\n";
    char ruta[100];
    Resultado res = crearBackup(ruta, sizeof ruta);
    if (res == RES_OK) cout << "Respaldo creado correctamente en la carpeta: " << ruta << "\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void menuMantenimiento() {
    const char* items[] = {"1. Verificar integridad", "2. Crear respaldo (backup)", "0. Volver al menu principal"};
    while (!gEOF) {
        cout << "\n";
        caja("MANTENIMIENTO", nullptr, items, 3);
        int op;
        if (!leerOpcion(&op, 2)) continue;
        switch (op) {
            case 1: menuVerificarIntegridad(); break;
            case 2: menuCrearBackup(); break;
            case 0: return;
        }
    }
}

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

