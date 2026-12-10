
#include "interfaz/Interfaz.hpp"

#include <climits>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#ifdef _WIN32
#include <io.h>
#define ES_TTY() _isatty(_fileno(stdin))
#else
#include <unistd.h>
#define ES_TTY() isatty(fileno(stdin))
#endif

#include "mantenimiento/OperacionesMantenimiento.hpp"
#include "mecanicos/Mecanico.hpp"
#include "mecanicos/OperacionesMecanicos.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "ordenes/OrdenServicio.hpp"
#include "persistencia/ArchivoHeader.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "reportes/OperacionesReportes.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "repuestos/Repuesto.hpp"
#include "taller/OperacionesTaller.hpp"
#include "taller/Taller.hpp"
#include "utilidades/Constantes.hpp"
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"
#include "vehiculos/Vehiculos.hpp"

using namespace std;
 bool gEOF = false;
 bool gEco = !ES_TTY();
 
using namespace std;


// ---------------- wrappers a Formatos (la Interfaz imprime, Formatos solo da formato) ----------------
void Interfaz::mayusculas(string& s) { Formatos::aMayusculas(s); }
bool Interfaz::igualCI(const string& a, const char* b) { return Formatos::igualIgnorandoCase(a, b); }
int Interfaz::largoUtf8(const char* s) { return Formatos::largoUtf8(s); }
void Interfaz::imprimirPad(const char* s, int ancho, bool derecha) { cout << Formatos::pad(s, ancho, derecha); }
void Interfaz::rep(const char* s, int n) { cout << Formatos::repetir(s, n); }
void Interfaz::celda(const char* s, int ancho, bool derecha) { cout << Formatos::celda(s, ancho, derecha); }
void Interfaz::lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n) {
    cout << Formatos::lineaTabla(izq, med, der, w, n);
}
void Interfaz::fmtMoneda(char* buf, size_t n, float v) { snprintf(buf, n, "%s", Formatos::moneda(v).c_str()); }
void Interfaz::fmtFechaHora(char* buf, size_t n, time_t t) { snprintf(buf, n, "%s", Formatos::fechaHora(t).c_str()); }

// ---------------- lectura de numeros: el SETTER de la entidad decide si el valor es aceptable ----------------
string Interfaz::mensajeRango(long minV, long maxV) {
    return "ERROR: El valor debe estar entre " + to_string(minV) + " y " + to_string(maxV) + ".\n";
}

bool Interfaz::leerEnteroSetter(const char* prompt, const std::function<bool(int)>& aceptar, const string& msgRechazo) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        char* fin = nullptr;
        long v = strtol(t.c_str(), &fin, 10);
        if (t.empty() || *fin != '\0') {
            cout << "ERROR: '" << t << "' no es un numero entero válido.\n";
            continue;
        }
        if (v < INT_MIN || v > INT_MAX || !aceptar((int)v)) { cout << msgRechazo; continue; }
        return true;
    }
}

bool Interfaz::leerFloatSetter(const char* prompt, const std::function<bool(float)>& aceptar, const string& msgRechazo) {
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
        if (!aceptar((float)v)) { cout << msgRechazo; continue; }
        return true;
    }
}

// ---------------- formularios: cada dato se valida con su nivel (Validaciones -> setter -> Operaciones) ----------------
void Interfaz::menuRegistrarVehiculo() {
    cout << "\n--- REGISTRAR VEHICULO (escriba CANCELAR en cualquier momento para abortar) ---\n";
    char placa[10], marca[50], modelo[50], nombre[100], cedula[20], telefono[20];
    Vehiculo d;                    // objeto auxiliar: sus setters (nivel 2) validan el año y el kilometraje
    if (!leerPlaca("Placa: ", placa, sizeof placa)) return;
    Vehiculo existente;
    if (OperacionesVehiculos::obtenerPorPlaca(placa, existente) == RES_OK) {
        cout << "ERROR: La placa '" << placa << "' ya esta registrada.\n";
        return;
    }
    if (!leerTexto("Marca: ", marca, sizeof marca)) return;
    if (!leerTexto("Modelo: ", modelo, sizeof modelo)) return;
    if (!leerEnteroSetter("Año (1950-2027): ", [&](int x) { return d.setAnio(x); },
                          mensajeRango(Vehiculo::ANIO_MIN, Vehiculo::ANIO_MAX))) return;
    if (!leerEnteroSetter("Kilometraje: ", [&](int x) { return d.setKilometraje(x); },
                          "ERROR: El valor debe ser mayor o igual a 0.\n")) return;
    if (!leerTexto("Nombre del propietario: ", nombre, sizeof nombre)) return;
    if (!leerCedula("Cedula del propietario: ", cedula, sizeof cedula)) return;
    if (!leerTexto("Telefono del propietario: ", telefono, sizeof telefono)) return;
    bool ok;
    if (!leerSN("Confirmar el registro (S/N): ", &ok)) return;
    if (!ok) { cout << "Registro descartado.\n"; return; }
    Vehiculo v(placa, marca, modelo, d.getAnio(), d.getKilometraje(), nombre, cedula, telefono);
    int idNuevo = 0;
    Resultado res = OperacionesVehiculos::registrar(v, &idNuevo);
    if (res == RES_OK) cout << "Vehiculo '" << placa << "' (" << marca << " " << modelo << ") registrado correctamente (ID " << idNuevo << ").\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void Interfaz::menuActualizarVehiculo() {
    cout << "\n--- ACTUALIZAR VEHICULO (escriba CANCELAR para abortar) ---\n";
    char placa[10];
    if (!leerPlaca("Placa del vehiculo a actualizar: ", placa, sizeof placa)) return;
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    mostrarVehiculo(v);
    cout << "(La placa, el kilometraje y la fecha de registro no se modifican)\n";
    Vehiculo d = v;                // copia del vehiculo actual: si un setter rechaza un valor, d conserva el anterior
    char marca[50], modelo[50], nombre[100], cedula[20], telefono[20];
    if (!leerTexto("Nueva marca: ", marca, sizeof marca)) return;
    d.setMarca(marca);
    if (!leerTexto("Nuevo modelo: ", modelo, sizeof modelo)) return;
    d.setModelo(modelo);
    if (!leerEnteroSetter("Nuevo ano (1950-2027): ", [&](int x) { return d.setAnio(x); },
                          mensajeRango(Vehiculo::ANIO_MIN, Vehiculo::ANIO_MAX))) return;
    if (!leerTexto("Nuevo nombre del propietario: ", nombre, sizeof nombre)) return;
    d.setNombrePropietario(nombre);
    if (!leerCedula("Nueva cedula del propietario: ", cedula, sizeof cedula)) return;
    d.setCedulaPropietario(cedula);
    if (!leerTexto("Nuevo telefono del propietario: ", telefono, sizeof telefono)) return;
    d.setTelefonoPropietario(telefono);
    bool ok;
    if (!leerSN("Confirmar la actualizacion (S/N): ", &ok)) return;
    if (!ok) { cout << "Actualizacion descartada.\n"; return; }
    r = OperacionesVehiculos::actualizar(v.getId(), d);
    if (r == RES_OK) cout << "Vehiculo '" << placa << "' actualizado correctamente.\n";
    else mostrarError(r, 0, v.getId(), 0, 0, 0, 0);
}

void Interfaz::menuRegistrarMecanico() {
    cout << "\n--- REGISTRAR MECANICO (escriba CANCELAR para abortar) ---\n";
    char nombre[100], cedula[20], especialidad[20], fecha[11];
    if (!leerTexto("Nombre completo: ", nombre, sizeof nombre)) return;
    if (!leerCedula("Cedula: ", cedula, sizeof cedula)) return;
    if (!leerEspecialidad("Especialidad (MOTOR/FRENOS/ELECTRICIDAD/SUSPENSION/GENERAL): ", especialidad, sizeof especialidad)) return;
    if (!leerFecha("Fecha de ingreso (YYYY-MM-DD): ", fecha)) return;
    bool ok;
    if (!leerSN("Confirmar el registro? (S/N): ", &ok)) return;
    if (!ok) { cout << "Registro descartado.\n"; return; }
    Mecanico m(nombre, cedula, especialidad, fecha);
    int idNuevo = 0;
    Resultado res = OperacionesMecanicos::registrar(m, &idNuevo);
    if (res == RES_OK) cout << "Mecanico '" << nombre << "' (" << especialidad << ") registrado correctamente (ID " << idNuevo << ").\n";
    else if (res == RES_DUPLICADO) cout << "ERROR: La cedula '" << cedula << "' ya está registrada para otro mecanico.\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void Interfaz::menuRegistrarRepuesto() {
    cout << "\n--- REGISTRAR REPUESTO (escriba CANCELAR para abortar) ---\n";
    char codigo[20], nombre[100], marca[50];
    Repuesto d;                    // objeto auxiliar: sus setters (nivel 2) validan precio y stocks
    if (!leerCodigo("Código: ", codigo, sizeof codigo)) return;
    Repuesto existente;
    if (OperacionesRepuestos::obtenerPorCodigo(codigo, existente) == RES_OK) {
        cout << "ERROR: El codigo '" << codigo << "' ya esta registrado.\n";
        return;
    }
    if (!leerTexto("Nombre: ", nombre, sizeof nombre)) return;
    if (!leerTexto("Marca: ", marca, sizeof marca)) return;
    if (!leerFloatSetter("Precio unitario (> 0): ", [&](float x) { return d.setPrecio(x); },
                         "ERROR: El valor debe ser mayor que 0.\n")) return;
    if (!leerEnteroSetter("Stock inicial (>= 0): ", [&](int x) { return d.setStock(x); },
                          "ERROR: El valor debe ser mayor o igual a 0.\n")) return;
    if (!leerEnteroSetter("Stock mínimo (>= 0): ", [&](int x) { return d.setStockMinimo(x); },
                          "ERROR: El valor debe ser mayor o igual a 0.\n")) return;
    bool ok;
    if (!leerSN("Confirmar el registro? (S/N): ", &ok)) return;
    if (!ok) { cout << "Registro descartado.\n"; return; }
    Repuesto r(codigo, nombre, marca, d.getPrecio(), d.getStock(), d.getStockMinimo());
    int idNuevo = 0;
    Resultado res = OperacionesRepuestos::registrar(r, &idNuevo);
    if (res == RES_OK) cout << "Repuesto '" << codigo << " - " << nombre << "' registrado correctamente (ID " << idNuevo << ").\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

// Primer arranque: pide los datos del taller y crea taller.bin
bool Interfaz::pedirDatosTaller(Taller& t) {
    cout << "PRIMER ARRANQUE: no existe taller.bin. Ingrese los datos del taller.\n";
    char nombre[100], rif[20], direccion[200], telefono[20];
    if (!leerTexto("Nombre del taller: ", nombre, sizeof nombre)) return false;
    if (!leerTexto("RIF: ", rif, sizeof rif)) return false;
    if (!leerTexto("Direccion: ", direccion, sizeof direccion)) return false;
    if (!leerTexto("Telefono: ", telefono, sizeof telefono)) return false;
    t = Taller(nombre, rif, direccion, telefono);
    return OperacionesTaller::registrar(t);
}

Interfaz::Interfaz() : eof_(false), eco_(!ES_TTY()) {}

void Interfaz::errorInicializacion() {
    cout << "ERROR: No se pudo preparar el archivo '" << GestorArchivos::ultimoArchivoConError()
         << "'. El programa no puede continuar.\n";
}

int Interfaz::ejecutar() {
    Taller taller;
    if (!OperacionesTaller::existe()) {
        if (!pedirDatosTaller(taller)) {
            cout << "No se pudo crear taller.bin (" << GestorArchivos::ultimoArchivoConError() << "). El programa no puede continuar.\n";
            return 1;
        }
    } else if (!OperacionesTaller::obtener(taller)) {
        cout << "ERROR: No se pudo leer el archivo '" << GestorArchivos::ultimoArchivoConError() << "'. El programa no puede continuar.\n";
        return 1;
    }
    menuPrincipal(taller);
    return 0;
}

void Interfaz::recortar(string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    s = s.substr(a, b - a);
}

bool Interfaz::leerLinea(const char* prompt, string& out) {
    cout << prompt << std::flush;
    if (!getline(cin, out)) {
        eof_ = true;
        cout << "\n";
        return false;
    }
    recortar(out);
    if (eco_) cout << out << "\n";
    if (igualCI(out, "CANCELAR")) {
        cout << "Operacion cancelada. No se realizo ningun cambio.\n";
        return false;
    }
    return true;
}

bool Interfaz::leerTexto(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        if (!Validaciones::noVacio(t.c_str())) { cout << "ERROR: Este campo no puede estar vacio.\n"; continue; }
        if (!Validaciones::cabeEnBuffer(t.c_str(), max)) {
            cout << "ERROR: Texto demasiado largo (maximo " << max - 1 << " caracteres).\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool Interfaz::leerEntero(const char* prompt, int* out, long minV, long maxV) {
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

bool Interfaz::leerFloat(const char* prompt, float* out, double minV, bool estricto) {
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

bool Interfaz::leerSN(const char* prompt, bool* resp) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (t == "S") { *resp = true; return true; }
        if (t == "N") { *resp = false; return true; }
        cout << "ERROR: Responda S o N.\n";
    }
}

bool Interfaz::leerCedula(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (!Validaciones::cedulaValida(t.c_str()) || (int)t.size() >= max) {
            cout << "ERROR: Cedula invalida. Use solo digitos (se admite prefijo V-, E- o J-).\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool Interfaz::leerPlaca(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (!Validaciones::placaValida(t.c_str()) || (int)t.size() >= max) {
            cout << "ERROR: Placa invalida. Debe ser alfanumerica de 6 o 7 caracteres.\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool Interfaz::leerFecha(const char* prompt, char* dest) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        if (!Validaciones::fechaValida(t.c_str())) {
            cout << "ERROR: Fecha invalida. Use el formato YYYY-MM-DD con valores reales.\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool Interfaz::leerEspecialidad(const char* prompt, char* dest, int max) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (!Validaciones::especialidadValida(t.c_str()) || (int)t.size() >= max) {
            cout << "ERROR: Especialidad invalida. Valores permitidos: MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL.\n";
            continue;
        }
        strcpy(dest, t.c_str());
        return true;
    }
}

bool Interfaz::leerCodigo(const char* prompt, char* dest, int max) {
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

bool Interfaz::leerOpcion(int* op, int maxOp) {
    return leerEntero("Seleccione una opcion: ", op, 0, maxOp);
}

void Interfaz::filaMenu(const char* txt, bool centrar) {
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

void Interfaz::caja(const char* titulo, const char* sub, const char* const* items, int n) {
    cout << "+"; rep("-", 43); cout << "-\n";
    filaMenu(titulo, true);
    if (sub) filaMenu(sub, true);
    cout << "+"; rep("-", 43); cout << "+\n";
    for (int i = 0; i < n; i++) filaMenu(items[i], false);
    cout << "+"; rep("-", 43); cout << "+\n";
}

void Interfaz::avisarSiHayMas(bool hayMas) {
    if (hayMas) cout << "AVISO: hay mas resultados; se muestran solo los primeros " << MAX_RESULTADOS
                     << ". Refine la busqueda para ver el resto.\n";
}

bool Interfaz::cargarVehiculo(int id, Vehiculo& v) {
    Resultado r = OperacionesVehiculos::obtenerPorID(id, v);
    return r == RES_OK || r == RES_VEHICULO_ELIMINADO;
}

bool Interfaz::cargarMecanico(int id, Mecanico& m) {
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m);
    return r == RES_OK || r == RES_MECANICO_DADO_BAJA;
}

bool Interfaz::cargarRepuesto(int id, Repuesto& rp) {
    Resultado r = OperacionesRepuestos::obtenerPorID(id, rp);
    return r == RES_OK || r == RES_REPUESTO_ELIMINADO;
}

void Interfaz::mostrarError(Resultado r, int idOrden, int idVeh, int idMec, int idRep, int cantidad, int km) {
    Vehiculo v;      bool hayV = idVeh > 0 && cargarVehiculo(idVeh, v);
    Mecanico m;      bool hayM = idMec > 0 && cargarMecanico(idMec, m);
    Repuesto rp;     bool hayR = idRep > 0 && cargarRepuesto(idRep, rp);
    OrdenServicio o; bool hayO = idOrden > 0 && OperacionesOrdenes::obtenerPorID(idOrden, o) == RES_OK;
    switch (r) {
        case RES_OK: break;
        case RES_ERROR_ARCHIVO:
            cout << "ERROR: No se pudo leer o escribir el archivo '" << GestorArchivos::ultimoArchivoConError() << "'. La operacion no continua.\n";
            break;
        case RES_VEHICULO_NO_EXISTE: cout << "ERROR: El vehiculo indicado no existe.\n"; break;
        case RES_VEHICULO_ELIMINADO:
            cout << "ERROR: El vehiculo '" << (hayV ? v.getPlaca() : "?") << "' fue eliminado y no esta disponible.\n"; break;
        case RES_MECANICO_NO_EXISTE: cout << "ERROR: El mecanico indicado no existe.\n"; break;
        case RES_MECANICO_DADO_BAJA:
            cout << "ERROR: El mecanico '" << (hayM ? m.getNombre() : "?") << "' esta dado de baja.\n"; break;
        case RES_REPUESTO_NO_EXISTE: cout << "ERROR: El repuesto indicado no existe.\n"; break;
        case RES_REPUESTO_ELIMINADO:
            cout << "ERROR: El repuesto '" << (hayR ? rp.getNombre() : "?") << "' fue eliminado y no esta disponible.\n"; break;
        case RES_ORDEN_NO_EXISTE: cout << "ERROR: La orden #" << idOrden << " no existe.\n"; break;
        case RES_DUPLICADO: cout << "ERROR: Ya existe un registro con esa placa, codigo o cedula.\n"; break;
        case RES_DATO_INVALIDO: cout << "ERROR: Alguno de los datos ingresados es invalido.\n"; break;
        case RES_VEHICULO_CON_ORDEN_ABIERTA: {
            int idAb = 0;
            if (idVeh > 0) OperacionesOrdenes::buscarAbiertaDeVehiculo(idVeh, &idAb);
            cout << "ERROR: El vehiculo '" << (hayV ? v.getPlaca() : "?") << "' ya tiene la orden #" << idAb << " ABIERTA.\n";
            break;
        }
        case RES_VEHICULO_CON_ORDENES: {
            int n = idVeh > 0 ? OperacionesOrdenes::contarPorVehiculo(idVeh) : 0;
            cout << "ERROR: El vehiculo '" << (hayV ? v.getPlaca() : "?") << "' tiene " << n
                      << (n == 1 ? " orden registrada" : " ordenes registradas") << " y no puede eliminarse.\n";
            break;
        }
        case RES_MECANICO_SATURADO:
            cout << "ERROR: El mecanico '" << (hayM ? m.getNombre() : "?") << "' ya tiene "
                 << (hayM ? OperacionesOrdenes::contarAbiertasDeMecanico(m.getId()) : MAX_ORDENES_ABIERTAS_MECANICO) << " ordenes abiertas.\n";
            break;
        case RES_MECANICO_CON_ABIERTAS:
            cout << "ERROR: El mecanico '" << (hayM ? m.getNombre() : "?") << "' tiene "
                 << (hayM ? OperacionesOrdenes::contarAbiertasDeMecanico(m.getId()) : 0) << " orden(es) ABIERTA(S) y no puede darse de baja.\n";
            break;
        case RES_KM_MENOR:
            cout << "ERROR: El kilometraje " << km << " es menor al ultimo registrado del vehiculo '"
                 << (hayV ? v.getPlaca() : "?") << "' (" << (hayV ? v.getKilometraje() : 0) << " km).\n";
            break;
        case RES_STOCK_INSUFICIENTE:
            cout << "ERROR: Stock insuficiente de '" << (hayR ? rp.getNombre() : "?") << "'. Disponible: "
                 << (hayR ? rp.getStock() : 0) << ", solicitado: " << cantidad << ".\n";
            break;
        case RES_ESTADO_INVALIDO:
            cout << "ERROR: La orden #" << idOrden << " esta " << (hayO ? o.getEstado() : "?")
                 << " y no puede modificarse.\n";
            break;
        case RES_REPUESTO_NO_EN_ORDEN:
            cout << "ERROR: El repuesto '" << (hayR ? rp.getNombre() : "?") << "' no esta en la orden #" << idOrden << ".\n";
            break;
        case RES_ORDEN_VACIA:
            cout << "ERROR: La orden #" << idOrden << " no tiene repuestos ni mano de obra; no puede cerrarse.\n";
            break;
        case RES_REPUESTO_EN_USO:
            cout << "ERROR: El repuesto '" << (hayR ? rp.getNombre() : "?")
                 << "' aparece en el detalle de ordenes y no puede eliminarse.\n";
            break;
        case RES_LIMITE_DETALLES:
            cout << "ERROR: La orden #" << idOrden << " ya alcanzo el limite de " << OrdenServicio::MAX_DETALLES
                 << " lineas de detalle; el repuesto no se agrego.\n";
            break;
    }
}

void Interfaz::mostrarVehiculo(const Vehiculo& v) {
    char fecha[24];
    fmtFechaHora(fecha, sizeof fecha, v.getFechaCreacion());
    cout << "\nVehiculo: " << v.getPlaca() << " - " << v.getMarca() << " " << v.getModelo() << " " << v.getAnio() << "\n";
    cout << "  Kilometraje : " << v.getKilometraje() << " km\n";
    cout << "  Propietario : " << v.getNombrePropietario() << " (Cedula: " << v.getCedulaPropietario() << ")\n";
    cout << "  Telefono    : " << v.getTelefonoPropietario() << "\n";
    cout << "  Registrado  : " << fecha << " (ID " << v.getId() << ")\n";
}

void Interfaz::mostrarListaVehiculos(const Vehiculo* lista, int cantidad) {
    const int w[] = {6, 11, 24, 7, 10, 22};
    cout << "\n";
    lineaTabla("╔", "╦", "╗", w, 6);
    cout << "|"; celda("ID", w[0]); cout << "|"; celda("Placa", w[1]); cout << "|"; celda("Vehiculo", w[2]);
    cout << "|"; celda("Ano", w[3]); cout << "|"; celda("Km", w[4]); cout << "|"; celda("Propietario", w[5]); cout << "|\n";
    lineaTabla("+", "-", "+", w, 6);
    for (int i = 0; i < cantidad; i++) {
        const Vehiculo& v = lista[i];
        char b0[16], nom[120], b3[16], b4[16];
        snprintf(b0, sizeof b0, "%d", v.getId());
        snprintf(nom, sizeof nom, "%s %s", v.getMarca(), v.getModelo());
        snprintf(b3, sizeof b3, "%d", v.getAnio());
        snprintf(b4, sizeof b4, "%d", v.getKilometraje());
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(v.getPlaca(), w[1]); cout << "|"; celda(nom, w[2]);
        cout << "|"; celda(b3, w[3]); cout << "|"; celda(b4, w[4], true); cout << "|"; celda(v.getNombrePropietario(), w[5]); cout << "|\n";
    }
    lineaTabla("+", "-", "+", w, 6);
    cout << "Total de vehiculos mostrados: " << cantidad << "\n";
}

void Interfaz::menuBuscarVehiculo() {
    cout << "\nBuscar por: 1. Placa   2. Propietario   3. ID\n";
    int modo;
    if (!leerEntero("Seleccione: ", &modo, 1, 3)) return;
    if (modo == 1) {
        char placa[10];
        if (!leerPlaca("Placa exacta: ", placa, sizeof placa)) return;
        Vehiculo v;
        Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
        if (r == RES_OK) mostrarVehiculo(v);
        else if (r == RES_VEHICULO_NO_EXISTE) cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n";
        else mostrarError(r, 0, 0, 0, 0, 0, 0);
    } else if (modo == 2) {
        char sub[100];
        if (!leerTexto("Nombre del propietario (parcial): ", sub, sizeof sub)) return;
        Vehiculo lista[MAX_RESULTADOS];
        int n;
        bool hayMas;
        Resultado r = OperacionesVehiculos::buscarPorPropietario(sub, lista, MAX_RESULTADOS, &n, &hayMas);
        if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
        if (n == 0) cout << "No hay vehiculos cuyo propietario contenga '" << sub << "'.\n";
        else { mostrarListaVehiculos(lista, n); avisarSiHayMas(hayMas); }
    } else {
        int id;
        if (!leerEntero("ID del vehiculo: ", &id, 1, INT_MAX)) return;
        Vehiculo v;
        long long pos = -1;
        Resultado r = OperacionesVehiculos::obtenerPorID(id, v, &pos);
        if (r == RES_OK || r == RES_VEHICULO_ELIMINADO) {
            // mensaje de depuracion: prueba del acceso directo por calculo de posicion
            cout << "[DEPURACION] Vehiculo ID " << id << " leido en la posicion " << pos << " bytes (header "
                 << sizeof(ArchivoHeader) << " + indice " << (id - 1) << " x " << sizeof(Vehiculo) << " bytes)\n";
            if (r == RES_OK) mostrarVehiculo(v);
            else cout << "El vehiculo con ID " << id << " (placa " << v.getPlaca() << ") fue ELIMINADO y no esta disponible.\n";
        }
        else if (r == RES_VEHICULO_NO_EXISTE) cout << "ERROR: No existe un vehiculo con ID " << id << ".\n";
        else mostrarError(r, 0, 0, 0, 0, 0, 0);
    }
}

void Interfaz::menuEliminarVehiculo() {
    cout << "\n--- ELIMINAR VEHICULO (escriba CANCELAR para abortar) ---\n";
    char placa[10];
    if (!leerPlaca("Placa del vehiculo a eliminar: ", placa, sizeof placa)) return;
    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    int n = OperacionesOrdenes::contarPorVehiculo(v.getId());
    if (n < 0) { mostrarError(RES_ERROR_ARCHIVO, 0, 0, 0, 0, 0, 0); return; }
    if (n > 0) { mostrarError(RES_VEHICULO_CON_ORDENES, 0, v.getId(), 0, 0, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la eliminacion (S/N): ", &ok)) return;
    if (!ok) { cout << "Eliminacion descartada.\n"; return; }
    r = OperacionesVehiculos::eliminar(v.getId());
    if (r == RES_OK) cout << "Vehiculo '" << placa << "' eliminado (borrado logico: el registro se conserva en el archivo).\n";
    else mostrarError(r, 0, v.getId(), 0, 0, 0, 0);
}

void Interfaz::menuListarVehiculos() {
    Vehiculo lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado r = OperacionesVehiculos::listar(lista, MAX_RESULTADOS, &n, &hayMas);
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay vehiculos registrados.\n";
    else { mostrarListaVehiculos(lista, n); avisarSiHayMas(hayMas); }
}

void Interfaz::menuVehiculos() {
    const char* items[] = {"1. Registrar vehiculo", "2. Buscar vehiculo", "3. Actualizar vehiculo",
                           "4. Eliminar vehiculo", "5. Listar vehiculos", "0. Volver al menu principal"};
    while (!eof_) {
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

void Interfaz::mostrarMecanico(const Mecanico& m) {
    int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(m.getId());
    cout << "\nMecanico: " << m.getNombre() << " (" << m.getEspecialidad() << ")" << (m.estaEliminado() ? "  *** DADO DE BAJA ***" : "") << "\n";
    cout << "  Cedula        : " << m.getCedula() << "\n";
    cout << "  Ingreso       : " << m.getFechaIngreso() << " (ID " << m.getId() << ")\n";
    cout << "  ordenes abiertas: " << (abiertas < 0 ? 0 : abiertas) << "\n";
}

void Interfaz::mostrarListaMecanicos(const Mecanico* lista, int cantidad) {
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
        int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(m.getId());
        snprintf(b0, sizeof b0, "%d", m.getId());
        snprintf(b5, sizeof b5, "%d", abiertas < 0 ? 0 : abiertas);
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(m.getNombre(), w[1]); cout << "|"; celda(m.getCedula(), w[2]);
        cout << "|"; celda(m.getEspecialidad(), w[3]); cout << "|"; celda(m.getFechaIngreso(), w[4]); cout << "|"; celda(b5, w[5], true);
        cout << "|"; celda(m.estaEliminado() ? "BAJA" : "ACTIVO", w[6]); cout << "|\n";
    }
    lineaTabla("+", "+", "+", w, 7);
    cout << "Total de mecanicos mostrados: " << cantidad << "\n";
}

void Interfaz::menuBuscarMecanico() {
    int id;
    if (!leerEntero("ID del mecanico: ", &id, 1, INT_MAX)) return;
    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m);
    if (r == RES_OK || r == RES_MECANICO_DADO_BAJA) mostrarMecanico(m);
    else if (r == RES_MECANICO_NO_EXISTE) cout << "ERROR: No existe un mecanico con ID " << id << ".\n";
    else mostrarError(r, 0, 0, 0, 0, 0, 0);
}

void Interfaz::menuListarMecanicos() {
    Mecanico lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado r = OperacionesMecanicos::listar(lista, MAX_RESULTADOS, &n, &hayMas);
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay mecanicos registrados.\n";
    else { mostrarListaMecanicos(lista, n); avisarSiHayMas(hayMas); }
}

void Interfaz::menuDarBajaMecanico() {
    cout << "\n--- DAR DE BAJA MECANICO (escriba CANCELAR para abortar) ---\n";
    Mecanico lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado r = OperacionesMecanicos::listar(lista, MAX_RESULTADOS, &n, &hayMas);
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) { cout << "No hay mecanicos registrados.\n"; return; }
    mostrarListaMecanicos(lista, n);
    avisarSiHayMas(hayMas);
    int id;
    if (!leerEntero("ID del mecanico a dar de baja (segun la lista): ", &id, 1, INT_MAX)) return;
    Mecanico m;
    r = OperacionesMecanicos::obtenerPorID(id, m);
    if (r == RES_MECANICO_NO_EXISTE) { cout << "ERROR: No existe un mecanico con ID " << id << ".\n"; return; }
    if (r == RES_MECANICO_DADO_BAJA) { cout << "ERROR: El mecanico '" << m.getNombre() << "' ya estaba dado de baja.\n"; return; }
    if (r != RES_OK) { mostrarError(r, 0, 0, 0, 0, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la baja del mecanico? (S/N): ", &ok)) return;
    if (!ok) { cout << "Baja descartada.\n"; return; }
    r = OperacionesMecanicos::darDeBaja(id);
    if (r == RES_OK) cout << "Mecanico '" << m.getNombre() << "' dado de baja. Su historial de ordenes se conserva.\n";
    else mostrarError(r, 0, 0, id, 0, 0, 0);
}

void Interfaz::menuMecanicos() {
    const char* items[] = {"1. Registrar mecanico", "2. Buscar mecanico por ID", "3. Listar mecanicos",
                           "4. Dar de baja mecanico", "0. Volver al menu principal"};
    while (!eof_) {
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

void Interfaz::mostrarRepuesto(const Repuesto& r) {
    char fecha[24];
    fmtFechaHora(fecha, sizeof fecha, r.getFechaCreacion());
    cout << "\nRepuesto: " << r.getCodigo() << " - " << r.getNombre() << " (" << r.getMarca() << ")\n";
    cout << "  Precio vigente : " << std::fixed;
    cout.precision(2);
    cout << r.getPrecio() << "\n";
    cout << "  Stock          : " << r.getStock() << " (minimo: " << r.getStockMinimo() << ")"
         << (r.estaBajoStock() ? "  *** BAJO STOCK ***" : "") << "\n";
    cout << "  Registrado     : " << fecha << " (ID " << r.getId() << ")\n";
}

void Interfaz::mostrarListaRepuestos(const Repuesto* lista, int cantidad) {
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
        snprintf(b0, sizeof b0, "%d", r.getId());
        fmtMoneda(b4, sizeof b4, r.getPrecio());
        snprintf(b5, sizeof b5, "%d", r.getStock());
        snprintf(b6, sizeof b6, "%d", r.getStockMinimo());
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(r.getCodigo(), w[1]); cout << "|"; celda(r.getNombre(), w[2]);
        cout << "|"; celda(r.getMarca(), w[3]); cout << "|"; celda(b4, w[4], true); cout << "|"; celda(b5, w[5], true);
        cout << "|"; celda(b6, w[6], true); cout << "|"; celda(r.estaBajoStock() ? "BAJO STOCK" : "OK", w[7]); cout << "|\n";
    }
    lineaTabla("+", "+", "+", w, 8);
    cout << "Total de repuestos mostrados: " << cantidad << "\n";
}

void Interfaz::menuBuscarRepuesto() {
    cout << "\nBuscar por: 1. ID   2. Codigo o nombre parcial\n";
    int modo;
    if (!leerEntero("Seleccione: ", &modo, 1, 2)) return;
    if (modo == 1) {
        int id;
        if (!leerEntero("ID del repuesto: ", &id, 1, INT_MAX)) return;
        Repuesto r;
        Resultado res = OperacionesRepuestos::obtenerPorID(id, r);
        if (res == RES_OK) mostrarRepuesto(r);
        else if (res == RES_REPUESTO_ELIMINADO) cout << "El repuesto con ID " << id << " ('" << r.getNombre() << "') fue ELIMINADO y no esta disponible.\n";
        else if (res == RES_REPUESTO_NO_EXISTE) cout << "ERROR: No existe un repuesto con ID " << id << ".\n";
        else mostrarError(res, 0, 0, 0, 0, 0, 0);
    } else {
        char sub[100];
        if (!leerTexto("Codigo o nombre (parcial): ", sub, sizeof sub)) return;
        Repuesto lista[MAX_RESULTADOS];
        int n;
        bool hayMas;
        Resultado res = OperacionesRepuestos::buscarPorTexto(sub, lista, MAX_RESULTADOS, &n, &hayMas);
        if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
        if (n == 0) cout << "No hay repuestos que coincidan con '" << sub << "'.\n";
        else { mostrarListaRepuestos(lista, n); avisarSiHayMas(hayMas); }
    }
}

void Interfaz::menuEntradaMercancia() {
    cout << "\n--- ENTRADA DE MERCANCÍA (escriba CANCELAR para abortar) ---\n";
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    cout << "Repuesto: " << r.getNombre() << " - stock actual: " << r.getStock() << "\n";
    int cant;
    if (!leerEntero("Cantidad que ingresa (> 0): ", &cant, 1, INT_MAX)) return;
    bool ok;
    if (!leerSN("Confirmar la entrada? (S/N): ", &ok)) return;
    if (!ok) { cout << "Entrada descartada.\n"; return; }
    int antes = r.getStock();
    res = OperacionesRepuestos::registrarEntrada(r.getId(), cant);
    if (res == RES_OK) {
        Repuesto despues;
        OperacionesRepuestos::obtenerPorID(r.getId(), despues);
        cout << "Entrada registrada. Stock de '" << r.getNombre() << "': " << antes << " -> " << despues.getStock() << ".\n";
    } else mostrarError(res, 0, 0, 0, r.getId(), cant, 0);
}

void Interfaz::menuCambiarPrecio() {
    cout << "\n--- CAMBIAR PRECIO (escriba CANCELAR para abortar) ---\n";
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    cout << fixed;
    cout.precision(2);
    cout << "Repuesto: " << r.getNombre() << " - precio actual: " << r.getPrecio() << "\n";
    float nuevo;
    if (!leerFloat("Nuevo precio (> 0): ", &nuevo, 0, true)) return;
    bool ok;
    if (!leerSN("Confirmar el cambio de precio? (S/N): ", &ok)) return;
    if (!ok) { cout << "Cambio descartado.\n"; return; }
    float antes = r.getPrecio();
    res = OperacionesRepuestos::cambiarPrecio(r.getId(), nuevo);
    if (res == RES_OK) cout << "Precio de '" << r.getNombre() << "': " << antes << " -> " << nuevo
                            << " (las ordenes ya registradas no cambian).\n";
    else mostrarError(res, 0, 0, 0, r.getId(), 0, 0);
}

void Interfaz::menuEliminarRepuesto() {
    cout << "\n--- ELIMINAR REPUESTO (escriba CANCELAR para abortar) ---\n";
    char cod[20];
    if (!leerCodigo("Código del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    bool enUso;
    res = OperacionesRepuestos::estaEnUso(r.getId(), &enUso);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (enUso) { mostrarError(RES_REPUESTO_EN_USO, 0, 0, 0, r.getId(), 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la eliminacion? (S/N): ", &ok)) return;
    if (!ok) { cout << "Eliminación descartada.\n"; return; }
    res = OperacionesRepuestos::eliminar(r.getId());
    if (res == RES_OK) cout << "Repuesto '" << cod << "' eliminado (borrado logico).\n";
    else mostrarError(res, 0, 0, 0, r.getId(), 0, 0);
}

void Interfaz::menuListarRepuestos() {
    Repuesto lista[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado res = OperacionesRepuestos::listar(lista, MAX_RESULTADOS, &n, &hayMas);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay repuestos registrados.\n";
    else { mostrarListaRepuestos(lista, n); avisarSiHayMas(hayMas); }
}

void Interfaz::menuInventario() {
    const char* items[] = {"1. Registrar repuesto", "2. Buscar repuesto", "3. Registrar entrada de mercancia",
                           "4. Cambiar precio", "5. Eliminar repuesto", "6. Listar repuestos",
                           "0. Volver al menu principal"};
    while (!eof_) {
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

void Interfaz::mostrarOrden(const OrdenServicio& o) {
    const int W1 = 10, W2 = 25, W3 = 6, W4 = 10, W5 = 12;
    const int INNER = W1 + W2 + W3 + W4 + W5 + 4;   // ancho interior de la caja
    const int LABEL = W1 + W2 + W3 + W4 + 3;        // ancho de las etiquetas de totales
    char linea[400], tmp[200];
    Vehiculo v;
    Mecanico m; 
    bool hayV = cargarVehiculo(o.getIdVehiculo(), v);
    bool hayM = cargarMecanico(o.getIdMecanico(), m);  
  
    auto fila = [&](const char* txt) {
        cout << "| "; imprimirPad(txt, INNER - 2, false); cout << " |\n";
    };

    cout << "\n+"; rep("-", INNER); cout << "+\n";
    snprintf(tmp, sizeof tmp, "ORDEN DE SERVICIO #%d", o.getId());
    {
        int izq = (INNER - largoUtf8(tmp)) / 2;
        cout << "|" << string(izq, ' '); imprimirPad(tmp, INNER - izq, false); cout << "|\n";
    }
   
    cout << "+"; rep("-", INNER); cout << "+\n";
    snprintf(linea, sizeof linea, "Estado   : %-10s Apertura: %s", o.getEstado(), o.getFechaApertura());
    fila(linea);
    snprintf(linea, sizeof linea, "Cierre   : %s", o.getFechaCierre()[0] ? o.getFechaCierre() : "-");
    fila(linea);
    if (hayV) snprintf(linea, sizeof linea, "Vehiculo : %s - %s %s %d (%d km)", v.getPlaca(), v.getMarca(), v.getModelo(), v.getAnio(), v.getKilometraje());
    else snprintf(linea, sizeof linea, "Vehiculo : (no disponible)");
    fila(linea);
    snprintf(linea, sizeof linea, "Dueno    : %s", hayV ? v.getNombrePropietario() : "-");
    fila(linea);
    if (hayM) snprintf(linea, sizeof linea, "Mecanico : %s (%s)%s", m.getNombre(), m.getEspecialidad(), m.estaEliminado() ? " - DADO DE BAJA" : "");
    else snprintf(linea, sizeof linea, "Mecanico : (no disponible)");
    fila(linea);
    snprintf(linea, sizeof linea, "Km ingreso: %d", o.getKilometrajeIngreso());
    fila(linea);
    snprintf(linea, sizeof linea, "Falla    : %s", o.getDescripcionFalla());
    fila(linea);

    const int w[] = {W1, W2, W3, W4, W5};
    lineaTabla("+", "+", "+", w, 5);
    cout << "|"; celda("Codigo", W1); cout << "|"; celda("Repuesto", W2); cout << "|"; celda("Cant", W3);
    cout << "|"; celda("P.Unit", W4); cout << "|"; celda("Total", W5); cout << "|\n";
    lineaTabla("+", "+", "+", w, 5);
    for (int i = 0; i < o.getNumDetalles() && i < OrdenServicio::MAX_DETALLES; i++) {
        DetalleOrden d = o.getDetalle(i);
        Repuesto r;
        bool hayR = cargarRepuesto(d.getIdRepuesto(), r);
        char b3[16], b4[24], b5[24];
        snprintf(b3, sizeof b3, "%d", d.getCantidad());
        fmtMoneda(b4, sizeof b4, d.getPrecioUnitario());
        fmtMoneda(b5, sizeof b5, d.getCantidad() * d.getPrecioUnitario());
        cout << "|"; celda(hayR ? r.getCodigo() : "?", W1); cout << "|"; celda(hayR ? r.getNombre() : "?", W2);
        cout << "|"; celda(b3, W3, true); cout << "|"; celda(b4, W4, true); cout << "|"; celda(b5, W5, true); cout << "|\n";
    }
    cout << "+"; rep("-", W1); cout << "+"; rep("-", W2); cout << "+"; rep("-", W3); cout << "+";
    rep("-", W4); cout << "+"; rep("-", W5); cout << "+\n";
    char val[24];
    fmtMoneda(val, sizeof val, o.calcularSubtotalRepuestos());
    cout << "|"; celda("Repuestos", LABEL); cout << "|"; celda(val, W5, true); cout << "|\n";
    fmtMoneda(val, sizeof val, o.getManoObra());
    cout << "|"; celda("Mano de obra", LABEL); cout << "|"; celda(val, W5, true); cout << "|\n";
    fmtMoneda(val, sizeof val, o.calcularTotal());
    cout << "|"; celda("TOTAL", LABEL); cout << "|"; celda(val, W5, true); cout << "|\n";
    cout << "+"; rep("-", LABEL); cout << "+"; rep("-", W5); cout << "+\n";
    cout << "Lineas de detalle: " << o.getNumDetalles() << " (maximo por orden: " << OrdenServicio::MAX_DETALLES << ")\n";
}

void Interfaz::mostrarListaOrdenes(const OrdenServicio* lista, int cantidad) {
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
        bool hayV = cargarVehiculo(o.getIdVehiculo(), v);
        bool hayM = cargarMecanico(o.getIdMecanico(), m);
        char b0[16], veh[160], mec[130], tot[24];
        snprintf(b0, sizeof b0, "#%d", o.getId());
        if (hayV) snprintf(veh, sizeof veh, "%s - %s %s", v.getPlaca(), v.getMarca(), v.getModelo());
        else snprintf(veh, sizeof veh, "-");
        if (hayM) snprintf(mec, sizeof mec, "%s%s", m.getNombre(), m.estaEliminado() ? " (BAJA)" : "");
        else snprintf(mec, sizeof mec, "-");
        fmtMoneda(tot, sizeof tot, o.calcularTotal());
        cout << "|"; celda(b0, w[0]); cout << "|"; celda(o.getEstado(), w[1]); cout << "|"; celda(veh, w[2]);
        cout << "|"; celda(mec, w[3]); cout << "|"; celda(o.getFechaApertura(), w[4]);
        cout << "|"; celda(tot, w[5], true); cout << "|\n";
    }
    lineaTabla("+", "+", "+", w, 6);
    cout << "Total de ordenes mostradas: " << cantidad << "\n";
}

void Interfaz::menuAbrirOrden() {
    cout << "\n--- ABRIR ORDEN DE SERVICIO (escriba CANCELAR para abortar) ---\n";
    Mecanico lm[MAX_RESULTADOS];
    int nm;
    bool hayMas;
    Resultado res = OperacionesMecanicos::listar(lm, MAX_RESULTADOS, &nm, &hayMas);
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (nm == 0) { cout << "ERROR: No hay mecanicos registrados.\n"; return; }
    mostrarListaMecanicos(lm, nm);
    avisarSiHayMas(hayMas);
    char placa[10];
    if (!leerPlaca("Placa del vehiculo: ", placa, sizeof placa)) return;
    Vehiculo v;
    res = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (res == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    int idMec;
    if (!leerEntero("ID del mecanico responsable (segun la lista): ", &idMec, 1, INT_MAX)) return;
    Mecanico m;
    res = OperacionesMecanicos::obtenerPorID(idMec, m);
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
    res = OperacionesOrdenes::abrir(v.getId(), m.getId(), km, falla, &idNueva);
    if (res == RES_OK) cout << "Orden #" << idNueva << " abierta para el vehiculo '" << placa << "' (mecanico: " << m.getNombre() << ").\n";
    else mostrarError(res, 0, v.getId(), m.getId(), 0, 0, km);
}

void Interfaz::menuAgregarRepuestoOrden() {
    cout << "\n--- AGREGAR REPUESTO A ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("Numero de orden: ", &idOrden, 1, INT_MAX)) return;
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    int cant;
    if (!leerEntero("Cantidad (> 0): ", &cant, 1, INT_MAX)) return;
    res = OperacionesOrdenes::agregarRepuesto(idOrden, r.getId(), cant);
    if (res == RES_OK) {
        Repuesto despues;
        OperacionesRepuestos::obtenerPorID(r.getId(), despues);
        cout << "Se agregaron " << cant << " unidad(es) de '" << r.getNombre() << "' a la orden #" << idOrden
             << ". Stock restante: " << despues.getStock() << ".\n";
    } else mostrarError(res, idOrden, 0, 0, r.getId(), cant, 0);
}

void Interfaz::menuQuitarRepuestoOrden() {
    cout << "\n--- QUITAR REPUESTO DE ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("Numero de orden: ", &idOrden, 1, INT_MAX)) return;
    char cod[20];
    if (!leerCodigo("Codigo del repuesto: ", cod, sizeof cod)) return;
    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(cod, r);
    if (res == RES_REPUESTO_NO_EXISTE) { cout << "ERROR: No existe un repuesto con el codigo '" << cod << "'.\n"; return; }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    res = OperacionesOrdenes::quitarRepuesto(idOrden, r.getId());
    if (res == RES_OK) {
        Repuesto despues;
        OperacionesRepuestos::obtenerPorID(r.getId(), despues);
        cout << "Se quito '" << r.getNombre() << "' de la orden #" << idOrden << ". Stock: " << r.getStock()
             << " -> " << despues.getStock() << ".\n";
    } else mostrarError(res, idOrden, 0, 0, r.getId(), 0, 0);
}

void Interfaz::menuCerrarOrden() {
    cout << "\n--- CERRAR ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("numero de orden: ", &idOrden, 1, INT_MAX)) return;
    OrdenServicio o;
    Resultado res = OperacionesOrdenes::obtenerPorID(idOrden, o);
    if (res != RES_OK) { mostrarError(res, idOrden, 0, 0, 0, 0, 0); return; }
    float mano;
    if (!leerFloat("Mano de obra (>= 0): ", &mano, 0, false)) return;
    bool ok;
    if (!leerSN("Confirmar el cierre de la orden? (S/N): ", &ok)) return;
    if (!ok) { cout << "Cierre descartado.\n"; return; }
    res = OperacionesOrdenes::cerrar(idOrden, mano);
    if (res == RES_OK) {
        OperacionesOrdenes::obtenerPorID(idOrden, o);                 // se relee: ahora esta CERRADA y con su mano de obra
        cout << fixed;
        cout.precision(2);
        cout << "Orden #" << idOrden << " cerrada. Total: " << o.calcularTotal() << ".\n";
    } else mostrarError(res, idOrden, 0, 0, 0, 0, 0);
}

void Interfaz::menuAnularOrden() {
    cout << "\n--- ANULAR ORDEN (escriba CANCELAR para abortar) ---\n";
    int idOrden;
    if (!leerEntero("numero de orden: ", &idOrden, 1, INT_MAX)) return;
    OrdenServicio o;
    Resultado res = OperacionesOrdenes::obtenerPorID(idOrden, o);
    if (res != RES_OK) { mostrarError(res, idOrden, 0, 0, 0, 0, 0); return; }
    bool ok;
    if (!leerSN("Confirmar la anulación? Se devolverá el stock al inventario (S/N): ", &ok)) return;
    if (!ok) { cout << "Anulación descartada.\n"; return; }
    res = OperacionesOrdenes::anular(idOrden);
    if (res == RES_OK) cout << "Orden #" << idOrden << " ANULADA. El inventario fue restituido.\n";
    else mostrarError(res, idOrden, 0, 0, 0, 0, 0);
}

void Interfaz::menuVerDetalleOrden() {
    int idOrden;
    if (!leerEntero("numero de orden: ", &idOrden, 1, INT_MAX)) return;
    OrdenServicio o;
    long long pos = -1;
    Resultado res = OperacionesOrdenes::obtenerPorID(idOrden, o, &pos);
    if (res == RES_OK) {
        cout << "[DEPURACION] Orden #" << idOrden << " leida en la posicion " << pos << " bytes\n";
        mostrarOrden(o);
    } else mostrarError(res, idOrden, 0, 0, 0, 0, 0);
}

void Interfaz::menuListarOrdenes() {
    cout << "\nListar: 1. Todas   2. Por estado   3. Historial de un vehiculo\n";
    int modo;
    if (!leerEntero("Seleccione: ", &modo, 1, 3)) return;
    int n = 0;
    bool hayMas = false;
    OrdenServicio lista[MAX_RESULTADOS];
    Resultado res;
    if (modo == 1) {
        res = OperacionesOrdenes::listar(lista, MAX_RESULTADOS, &n, &hayMas);
    } else if (modo == 2) {
        string t;
        while (true) {
            if (!leerLinea("Estado (ABIERTA/CERRADA/ANULADA): ", t)) return;
            mayusculas(t);
            if (t == "ABIERTA" || t == "CERRADA" || t == "ANULADA") break;
            cout << "ERROR: Estado inválido.\n";
        }
        res = OperacionesOrdenes::listarPorEstado(t.c_str(), lista, MAX_RESULTADOS, &n, &hayMas);
    } else {
        char placa[10];
        if (!leerPlaca("Placa del vehiculo: ", placa, sizeof placa)) return;
        Vehiculo v;
        res = OperacionesVehiculos::obtenerPorPlaca(placa, v);
        if (res == RES_VEHICULO_NO_EXISTE) { cout << "ERROR: No existe un vehiculo con la placa '" << placa << "'.\n"; return; }
        if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
        res = OperacionesOrdenes::listarPorVehiculo(v.getId(), lista, MAX_RESULTADOS, &n, &hayMas);
    }
    if (res != RES_OK) { mostrarError(res, 0, 0, 0, 0, 0, 0); return; }
    if (n == 0) cout << "No hay ordenes que mostrar.\n";
    else { mostrarListaOrdenes(lista, n); avisarSiHayMas(hayMas); }
}

void Interfaz::menuOrdenes() {
    const char* items[] = {"1. Abrir orden", "2. Agregar repuesto a orden", "3. Quitar repuesto de orden",
                           "4. Cerrar orden", "5. Anular orden", "6. Ver detalle de orden",
                           "7. Listar ordenes", "0. Volver al menu principal"};
    while (!eof_) {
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

void Interfaz::menuReporteHistorial() {
    cout << "\n--- REPORTE 1: HISTORIAL DE VEHICULO (escriba CANCELAR para abortar) ---\n";
    char placa[10];
    if (!leerPlaca("Placa del vehiculo: ", placa, sizeof placa)) return;
    Vehiculo v;
    OrdenServicio ordenes[MAX_RESULTADOS];
    int n;
    bool hayMas;
    float totalFacturado;
    Resultado res = OperacionesReportes::historialVehiculo(placa, v, ordenes, MAX_RESULTADOS, &n, &hayMas, &totalFacturado);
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
            bool hayM = cargarMecanico(ordenes[i].getIdMecanico(), m);
            char b0[16], mec[130], tot[24];
            snprintf(b0, sizeof b0, "#%d", ordenes[i].getId());
            if (hayM) snprintf(mec, sizeof mec, "%s%s", m.getNombre(), m.estaEliminado() ? " (BAJA)" : "");
            else snprintf(mec, sizeof mec, "-");
            fmtMoneda(tot, sizeof tot, ordenes[i].calcularTotal());
            cout << "|"; celda(b0, w[0]); cout << "|"; celda(ordenes[i].getFechaApertura(), w[1]); cout << "|"; celda(mec, w[2]);
            cout << "|"; celda(ordenes[i].getEstado(), w[3]); cout << "|"; celda(tot, w[4], true); cout << "|\n";
        }
        lineaTabla("+", "+", "+", w, 5);
        avisarSiHayMas(hayMas);
    }
    cout << fixed;
    cout << setprecision(2);
    cout << "Total facturado en ordenes CERRADAS: " << totalFacturado << "\n";
}

void Interfaz::menuReporteRepuestos() {
    cout << "\n--- REPORTE 2: REPUESTOS MAS UTILIZADOS (ordenes CERRADAS) ---\n";
    FilaUsoRepuesto filas[TOP_REPUESTOS];
    int n;
    Resultado res = OperacionesReportes::repuestosMasUsados(filas, &n);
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
        bool hayR = cargarRepuesto(filas[i].idRep, r);
        char b0[16], b3[16];
        snprintf(b0, sizeof b0, "%d", i + 1);
        snprintf(b3, sizeof b3, "%d", filas[i].unidades);
        cout << "║"; celda(b0, w[0], true); cout << "║"; celda(hayR ? r.getCodigo() : "?", w[1]); cout << "║"; celda(hayR ? r.getNombre() : "?", w[2]);
        cout << "║"; celda(b3, w[3], true); cout << "║\n";
    }
    lineaTabla("╚", "╩", "╝", w, 4);
}

void Interfaz::menuReporteFacturacion() {
    cout << "\n--- REPORTE 3: FACTURACION POR MECANICO (ordenes CERRADAS) ---\n";
    FilaFacturacion filas[MAX_RESULTADOS];
    int n;
    bool hayMas;
    Resultado res = OperacionesReportes::facturacionMecanicos(filas, MAX_RESULTADOS, &n, &hayMas);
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
        snprintf(nom, sizeof nom, "%s%s", filas[i].mecanico.getNombre(), filas[i].mecanico.estaEliminado() ? " (BAJA)" : "");
        snprintf(b1, sizeof b1, "%d", filas[i].ordenesCerradas);
        fmtMoneda(b2, sizeof b2, filas[i].totalManoObra);
        fmtMoneda(b3, sizeof b3, filas[i].totalRepuestos);
        cout << "║"; celda(nom, w[0]); cout << "║"; celda(b1, w[1], true); cout << "║"; celda(b2, w[2], true);
        cout << "║"; celda(b3, w[3], true); cout << "║\n";
    }
    lineaTabla("╚", "╩", "╝", w, 4);
    avisarSiHayMas(hayMas);
}

void Interfaz::menuReportes() {
    const char* items[] = {"1. Historial de vehiculo", "2. Repuestos mas utilizados", "3. Facturacion por mecanico",
                           "0. Volver al menu principal"};
    while (!eof_) {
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

void Interfaz::filaDoble(const char* txt, bool centrar) {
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

void Interfaz::bordeDoble(const char* izq, const char* der) {
    cout << izq; rep("═", 55); cout << der << "\n";
}

void Interfaz::menuVerificarIntegridad() {
    cout << "\n--- VERIFICACION DE INTEGRIDAD ---\n";
    ReporteIntegridad r;
    Resultado res = OperacionesMantenimiento::verificarIntegridad(r);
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

void Interfaz::menuCrearBackup() {
    cout << "\n--- RESPALDO DE DATOS ---\n";
    char ruta[100];
    Resultado res = OperacionesMantenimiento::crearBackup(ruta, sizeof ruta);
    if (res == RES_OK) cout << "Respaldo creado correctamente en la carpeta: " << ruta << "\n";
    else mostrarError(res, 0, 0, 0, 0, 0, 0);
}

void Interfaz::menuMantenimiento() {
    const char* items[] = {"1. Verificar integridad", "2. Crear respaldo (backup)", "0. Volver al menu principal"};
    while (!eof_) {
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

void Interfaz::menuPrincipal(const Taller& taller) {
    const char* items[] = {"1. Gestion de Vehiculos", "2. Gestion de Mecanicos", "3. Inventario de Repuestos",
                           "4. Ordenes de Servicio", "5. Reportes", "6. Mantenimiento", "0. Salir"};
    char sub[150];
    snprintf(sub, sizeof sub, "Taller: %s", taller.getNombre());
    while (!eof_) {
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