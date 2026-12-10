#include "interfaz/Interfaz.hpp"

#include <climits>
#include <cstring>
#include <iostream>

#include "mecanicos/OperacionesMecanicos.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "ordenes/OrdenServicio.hpp"
#include "persistencia/ArchivoHeader.hpp"
#include "persistencia/PersistenciaEntidades.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Validaciones.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"

#ifdef _WIN32
#include <io.h>
#define ES_TTY() _isatty(_fileno(stdin))
#else
#include <unistd.h>

using namespace std;
#define ES_TTY() isatty(fileno(stdin))
#endif

using namespace std;
 bool gEOF = false;
 bool gEco = !ES_TTY();

bool entradaTerminada() { return gEOF; }

//lectura de entrada
void mayusculas(string& s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)toupper((unsigned char)s[i]);
}

void recortar(string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    s = s.substr(a, b - a);
}

bool igualCI(const string& a, const char* b) {
    if (a.size() != strlen(b)) return false;
    for (size_t i = 0; i < a.size(); i++)
        if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i])) return false;
    return true;
}    


//devuelve false si el usuario escribe cancelar o si se acabo la entrada.
 bool leerLinea(const char* prompt, string& out) {
    cout << prompt << std::flush;
    if (!getline(cin, out)) {
        gEOF = true;
        cout << "\n";
        return false;
    }
    recortar(out);
    if (gEco) cout << out << "\n";
    if (igualCI(out, "CANCELAR")) {
        cout << "Operacion cancelada. No se realizo ningun cambio.\n";
        return false;
    }
    return true;
}

 bool leerTexto(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        if (t.empty()) { cout << "ERROR: Este campo no puede estar vacio.\n"; continue; }
        if ((int)t.size() >= max) {
            cout << "ERROR: Texto demasiado largo (maximo " << max - 1 << " caracteres).\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool leerEntero(const char* prompt, int* out, long minV, long maxV) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        char* fin = nullptr;
        long v = strtol(t.c_str(), &fin, 10);
        if (t.empty() || *fin != '\0') {
            cout << "ERROR: '" << t << "' no es un numero entero válido.\n";
            continue;
        }
        if (v < minV || v > maxV) {
            if (maxV >= INT_MAX) cout << "ERROR: El valor debe ser mayor o igual a " << minV << ".\n";
            else cout << "ERROR: El valor debe estar entre " << minV << " y " << maxV << ".\n";
            continue;
        }
        *out = (int)v;
        return true;
    }
}

 bool leerFloat(const char* prompt, float* out, double minV, bool estricto) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        for (size_t i = 0; i < t.size(); i++) if (t[i] == ',') t[i] = '.';
        char* fin = nullptr;
        double v = strtod(t.c_str(), &fin);
        if (t.empty() || *fin != '\0') {
            cout << "ERROR: '" << t << "' no es un numero valido.\n";
            continue;
        }
        if (estricto ? !(v > minV) : !(v >= minV)) {
            cout << "ERROR: El valor debe ser " << (estricto ? "mayor que " : "mayor o igual a ") << minV << ".\n";
            continue;
        }
        *out = (float)v;
        return true;
    }
}

bool leerSN(const char* prompt, bool* resp) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (t == "S") { *resp = true; return true; }
        if (t == "N") { *resp = false; return true; }
        cout << "ERROR: Responda S o N.\n";
    }
}

 bool leerCedula(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (!cedulaValida(t.c_str()) || (int)t.size() >= max) {
            cout << "ERROR: Cedula invalida. Use solo digitos (se admite prefijo V-, E- o J-).\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool leerPlaca(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (!placaValida(t.c_str()) || (int)t.size() >= max) {
            cout << "ERROR: Placa invalida. Debe ser alfanumerica de 6 o 7 caracteres.\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool leerFecha(const char* prompt, char* dest) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        if (!fechaValida(t.c_str())) {
            cout << "ERROR: Fecha invalida. Use el formato YYYY-MM-DD con valores reales.\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

 bool leerEspecialidad(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (!especialidadValida(t.c_str()) || (int)t.size() >= max) {
            cout << "ERROR: Especialidad invalida. Valores permitidos: MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL.\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool leerCodigo(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (t.empty()) { cout << "ERROR: Este campo no puede estar vacio.\n"; continue; }
        if ((int)t.size() >= max) { cout << "ERROR: Codigo demasiado largo.\n"; continue; }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool leerOpcion(int* op, int maxOp) {
    return leerEntero("Seleccione una opcion: ", op, 0, maxOp);
}

 int largoUtf8(const char* s) {
    int n = 0;
    for (; *s; ++s) if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

// Imprime s ocupando exactamente 'ancho' caracteres.
void imprimirPad(const char* s, int ancho, bool derecha) {
    string r;
    int n = 0;
    const char* p = s;
    while (*p && n < ancho) {
        unsigned char c = (unsigned char)*p;
        size_t len = 1;
        if (c >= 0xF0) len = 4; else if (c >= 0xE0) len = 3; else if (c >= 0xC0) len = 2;
        size_t resto = strlen(p);
        if (len > resto) len = resto;
        r.append(p, len);
        p += len;
        n++;
    }
    int pad = ancho - n;
    if (pad < 0) pad = 0;
    if (derecha) cout << string(pad, ' ') << r;
    else cout << r << string(pad, ' ');
}

void rep(const char* s, int n) { for (int i = 0; i < n; i++) cout << s; }

void celda(const char* s, int ancho, bool derecha ) {
    cout << ' ';
    imprimirPad(s, ancho - 2, derecha);
    cout << ' ';
}

 void lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n) {
    cout << izq;
    for (int i = 0; i < n; i++) {
        rep("-", w[i]);
        if (i < n - 1) cout << med;
    }
    cout << der << "\n";
}

 void filaMenu(const char* txt, bool centrar) {
    const int ancho = 43;
    cout << "|";
    if (centrar) {
        int izq = (ancho - largoUtf8(txt)) / 2;
        if (izq < 0) izq = 0;
        cout << string(izq, ' ');
        imprimirPad(txt, ancho - izq, false);
    } else {
        cout << ' ';
        imprimirPad(txt, ancho - 1, false);
    }
    cout << "|\n";
}

void caja(const char* titulo, const char* sub, const char* const* items, int n) {
    cout << "+"; rep("-", 43); cout << "-\n";
    filaMenu(titulo, true);
    if (sub) filaMenu(sub, true);
    cout << "+"; rep("-", 43); cout << "+\n";
    for (int i = 0; i < n; i++) filaMenu(items[i], false);
    cout << "+"; rep("-", 43); cout << "+\n";
}

void fmtMoneda(char* buf, size_t n, float v) { snprintf(buf, n, "%.2f", v); }

// convierte un time_t guardado en disco a texto legible AAAA-MM-DD HH:MM
void fmtFechaHora(char* buf, size_t n, time_t t) {
    struct tm* l = localtime(&t);
    if (l) strftime(buf, n, "%Y-%m-%d %H:%M", l);
    else snprintf(buf, n, "-");
}

void avisarSiHayMas(bool hayMas) {
    if (hayMas) cout << "AVISO: hay mas resultados; se muestran solo los primeros " << MAX_RESULTADOS
                     << ". Refine la busqueda para ver el resto.\n";
}

// Cargan una COPIA del registro para poder mostrar su nombre.
bool cargarVehiculo(int id, Vehiculo& v) {
    Resultado r = obtenerVehiculoPorID(id, v);
    return r == RES_OK || r == RES_VEHICULO_ELIMINADO;
}
bool cargarMecanico(int id, Mecanico& m) {
    Resultado r = obtenerMecanicoPorID(id, m);
    return r == RES_OK || r == RES_MECANICO_DADO_BAJA;
}
bool cargarRepuesto(int id, Repuesto& rp) {
    Resultado r = obtenerRepuestoPorID(id, rp);
    return r == RES_OK || r == RES_REPUESTO_ELIMINADO;
}

// Traduce un Resultado de la logica a un mensaje. Los datos de contexto.
void mostrarError(Resultado r, int idOrden, int idVeh, int idMec, int idRep, int cantidad, int km) {
    Vehiculo v;      bool hayV = idVeh > 0 && cargarVehiculo(idVeh, v);
    Mecanico m;      bool hayM = idMec > 0 && cargarMecanico(idMec, m);
    Repuesto rp;     bool hayR = idRep > 0 && cargarRepuesto(idRep, rp);
    OrdenServicio o; bool hayO = idOrden > 0 && obtenerOrdenPorID(idOrden, o) == RES_OK;
    switch (r) {
        case RES_OK: break;
        case RES_ERROR_ARCHIVO:
            cout << "ERROR: No se pudo leer o escribir el archivo '" << ultimoArchivoConError() << "'. La operacion no continua.\n";
            break;
        case RES_VEHICULO_NO_EXISTE: cout << "ERROR: El vehiculo indicado no existe.\n"; break;
        case RES_VEHICULO_ELIMINADO:
            cout << "ERROR: El vehiculo '" << (hayV ? v.placa : "?") << "' fue eliminado y no esta disponible.\n"; break;
        case RES_MECANICO_NO_EXISTE: cout << "ERROR: El mecanico indicado no existe.\n"; break;
        case RES_MECANICO_DADO_BAJA:
            cout << "ERROR: El mecanico '" << (hayM ? m.nombre : "?") << "' esta dado de baja.\n"; break;
        case RES_REPUESTO_NO_EXISTE: cout << "ERROR: El repuesto indicado no existe.\n"; break;
        case RES_REPUESTO_ELIMINADO:
            cout << "ERROR: El repuesto '" << (hayR ? rp.nombre : "?") << "' fue eliminado y no esta disponible.\n"; break;
        case RES_ORDEN_NO_EXISTE: cout << "ERROR: La orden #" << idOrden << " no existe.\n"; break;
        case RES_DUPLICADO: cout << "ERROR: Ya existe un registro con esa placa, codigo o cedula.\n"; break;
        case RES_DATO_INVALIDO: cout << "ERROR: Alguno de los datos ingresados es invalido.\n"; break;
        case RES_VEHICULO_CON_ORDEN_ABIERTA: {
            int idAb = 0;
            if (idVeh > 0) buscarOrdenAbiertaDeVehiculo(idVeh, &idAb);
            cout << "ERROR: El vehiculo '" << (hayV ? v.placa : "?") << "' ya tiene la orden #" << idAb << " ABIERTA.\n";
            break;
        }
        case RES_VEHICULO_CON_ORDENES: {
            int n = idVeh > 0 ? contarOrdenesVehiculo(idVeh) : 0;
            cout << "ERROR: El vehiculo '" << (hayV ? v.placa : "?") << "' tiene " << n
                      << (n == 1 ? " orden registrada" : " ordenes registradas") << " y no puede eliminarse.\n";
            break;
        }
        case RES_MECANICO_SATURADO:
            cout << "ERROR: El mecanico '" << (hayM ? m.nombre : "?") << "' ya tiene "
                 << (hayM ? contarOrdenesAbiertasMecanico(m.id) : MAX_ORDENES_ABIERTAS_MECANICO) << " ordenes abiertas.\n";
            break;
        case RES_MECANICO_CON_ABIERTAS:
            cout << "ERROR: El mecanico '" << (hayM ? m.nombre : "?") << "' tiene "
                 << (hayM ? contarOrdenesAbiertasMecanico(m.id) : 0) << " orden(es) ABIERTA(S) y no puede darse de baja.\n";
            break;
        case RES_KM_MENOR:
            cout << "ERROR: El kilometraje " << km << " es menor al ultimo registrado del vehiculo '"
                 << (hayV ? v.placa : "?") << "' (" << (hayV ? v.kilometraje : 0) << " km).\n";
            break;
        case RES_STOCK_INSUFICIENTE:
            cout << "ERROR: Stock insuficiente de '" << (hayR ? rp.nombre : "?") << "'. Disponible: "
                 << (hayR ? rp.stock : 0) << ", solicitado: " << cantidad << ".\n";
            break;
        case RES_ESTADO_INVALIDO:
            cout << "ERROR: La orden #" << idOrden << " esta " << (hayO ? o.estado : "?")
                 << " y no puede modificarse.\n";
            break;
        case RES_REPUESTO_NO_EN_ORDEN:
            cout << "ERROR: El repuesto '" << (hayR ? rp.nombre : "?") << "' no esta en la orden #" << idOrden << ".\n";
            break;
        case RES_ORDEN_VACIA:
            cout << "ERROR: La orden #" << idOrden << " no tiene repuestos ni mano de obra; no puede cerrarse.\n";
            break;
        case RES_REPUESTO_EN_USO:
            cout << "ERROR: El repuesto '" << (hayR ? rp.nombre : "?")
                 << "' aparece en el detalle de ordenes y no puede eliminarse.\n";
            break;
        case RES_LIMITE_DETALLES:
            cout << "ERROR: La orden #" << idOrden << " ya alcanzo el limite de " << MAX_DETALLES
                 << " lineas de detalle; el repuesto no se agrego.\n";
            break;
    }
}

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