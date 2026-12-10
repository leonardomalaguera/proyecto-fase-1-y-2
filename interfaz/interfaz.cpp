#include "interfaz/Interfaz.hpp"

#include <climits>
#include <cstring>
#include <iostream>

#include "mecanicos/OperacionesMecanicos.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "ordenes/OrdenServicio.hpp"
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
static bool gEOF = false;
static bool gEco = !ES_TTY();

bool entradaTerminada() { return gEOF; }

//lectura de entrada
static void mayusculas(string& s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)toupper((unsigned char)s[i]);
}

static void recortar(string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    s = s.substr(a, b - a);
}

static bool igualCI(const string& a, const char* b) {
    if (a.size() != strlen(b)) return false;
    for (size_t i = 0; i < a.size(); i++)
        if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i])) return false;
    return true;
}    


//devuelve false si el usuario escribe cancelar o si se acabo la entrada.
static bool leerLinea(const char* prompt, string& out) {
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

static bool leerTexto(const char* prompt, char* dest, int max) {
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

static bool leerEntero(const char* prompt, int* out, long minV, long maxV) {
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

static bool leerFloat(const char* prompt, float* out, double minV, bool estricto) {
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

static bool leerSN(const char* prompt, bool* resp) {
    string t;
    while (true) {
        if (!leerLinea(prompt, t)) return false;
        mayusculas(t);
        if (t == "S") { *resp = true; return true; }
        if (t == "N") { *resp = false; return true; }
        cout << "ERROR: Responda S o N.\n";
    }
}

static bool leerCedula(const char* prompt, char* dest, int max) {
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

static bool leerPlaca(const char* prompt, char* dest, int max) {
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

static bool leerFecha(const char* prompt, char* dest) {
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

static bool leerEspecialidad(const char* prompt, char* dest, int max) {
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

static bool leerCodigo(const char* prompt, char* dest, int max) {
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

static bool leerOpcion(int* op, int maxOp) {
    return leerEntero("Seleccione una opcion: ", op, 0, maxOp);
}

static int largoUtf8(const char* s) {
    int n = 0;
    for (; *s; ++s) if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

// Imprime s ocupando exactamente 'ancho' caracteres.
static void imprimirPad(const char* s, int ancho, bool derecha) {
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

static void rep(const char* s, int n) { for (int i = 0; i < n; i++) cout << s; }

static void celda(const char* s, int ancho, bool derecha = false) {
    cout << ' ';
    imprimirPad(s, ancho - 2, derecha);
    cout << ' ';
}

static void lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n) {
    cout << izq;
    for (int i = 0; i < n; i++) {
        rep("-", w[i]);
        if (i < n - 1) cout << med;
    }
    cout << der << "\n";
}

static void filaMenu(const char* txt, bool centrar) {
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

static void caja(const char* titulo, const char* sub, const char* const* items, int n) {
    cout << "+"; rep("-", 43); cout << "-\n";
    filaMenu(titulo, true);
    if (sub) filaMenu(sub, true);
    cout << "+"; rep("-", 43); cout << "+\n";
    for (int i = 0; i < n; i++) filaMenu(items[i], false);
    cout << "+"; rep("-", 43); cout << "+\n";
}

static void fmtMoneda(char* buf, size_t n, float v) { snprintf(buf, n, "%.2f", v); }

// convierte un time_t guardado en disco a texto legible AAAA-MM-DD HH:MM
static void fmtFechaHora(char* buf, size_t n, time_t t) {
    struct tm* l = localtime(&t);
    if (l) strftime(buf, n, "%Y-%m-%d %H:%M", l);
    else snprintf(buf, n, "-");
}

static void avisarSiHayMas(bool hayMas) {
    if (hayMas) cout << "AVISO: hay mas resultados; se muestran solo los primeros " << MAX_RESULTADOS
                     << ". Refine la busqueda para ver el resto.\n";
}

// Cargan una COPIA del registro para poder mostrar su nombre.
static bool cargarVehiculo(int id, Vehiculo& v) {
    Resultado r = obtenerVehiculoPorID(id, v);
    return r == RES_OK || r == RES_VEHICULO_ELIMINADO;
}
static bool cargarMecanico(int id, Mecanico& m) {
    Resultado r = obtenerMecanicoPorID(id, m);
    return r == RES_OK || r == RES_MECANICO_DADO_BAJA;
}
static bool cargarRepuesto(int id, Repuesto& rp) {
    Resultado r = obtenerRepuestoPorID(id, rp);
    return r == RES_OK || r == RES_REPUESTO_ELIMINADO;
}

// Traduce un Resultado de la logica a un mensaje. Los datos de contexto.
static void mostrarError(Resultado r, int idOrden, int idVeh, int idMec, int idRep, int cantidad, int km) {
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