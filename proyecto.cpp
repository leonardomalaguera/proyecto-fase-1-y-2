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

