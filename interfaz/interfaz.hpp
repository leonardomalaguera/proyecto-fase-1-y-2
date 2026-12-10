#ifndef INTERFAZ_INTERFAZ_HPP
#define INTERFAZ_INTERFAZ_HPP

#include <functional>
#include <cstddef>
#include <ctime>
#include <string>
#include "utilidades/Resultado.hpp"

class Vehiculo;
class Mecanico;
class Repuesto;
class OrdenServicio;
class Taller;

// Todos los menus, la lectura de datos del usuario y la presentacion de resultados.
// No abre archivos ni modifica registros directamente: delega en los modulos Operaciones*.
class Interfaz {
public:
    Interfaz();
    int ejecutar();                       // ciclo principal del programa (devuelve el codigo de salida)
    static void errorInicializacion();    // mensaje cuando no se pudieron preparar los archivos

private:
    bool eof_;                            // se acabo la entrada
    bool eco_;                            // repetir lo leido (cuando la entrada es redirigida)

    void mayusculas(std::string& s);
    bool igualCI(const std::string& a, const char* b);
    static int largoUtf8(const char* s);
    static void imprimirPad(const char* s, int ancho, bool derecha);
    static void rep(const char* s, int n);
    static void celda(const char* s, int ancho, bool derecha = false);
    static void lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n);
    static void fmtMoneda(char* buf, std::size_t n, float v);
    static void fmtFechaHora(char* buf, std::size_t n, std::time_t t);
    static std::string mensajeRango(long minV, long maxV);
    bool leerEnteroSetter(const char* prompt, const std::function<bool(int)>& aceptar, const std::string& msgRechazo);
    bool leerFloatSetter(const char* prompt, const std::function<bool(float)>& aceptar, const std::string& msgRechazo);
    void menuRegistrarVehiculo();
    void menuActualizarVehiculo();
    void menuRegistrarMecanico();
    void menuRegistrarRepuesto();
    bool pedirDatosTaller(Taller& t);
    void recortar(std::string& s);
    bool leerLinea(const char* prompt, std::string& out);
    bool leerTexto(const char* prompt, char* dest, int max);
    bool leerEntero(const char* prompt, int* out, long minV, long maxV);
    bool leerFloat(const char* prompt, float* out, double minV, bool estricto);
    bool leerSN(const char* prompt, bool* resp);
    bool leerCedula(const char* prompt, char* dest, int max);
    bool leerPlaca(const char* prompt, char* dest, int max);
    bool leerFecha(const char* prompt, char* dest);
    bool leerEspecialidad(const char* prompt, char* dest, int max);
    bool leerCodigo(const char* prompt, char* dest, int max);
    bool leerOpcion(int* op, int maxOp);
    void filaMenu(const char* txt, bool centrar);
    void caja(const char* titulo, const char* sub, const char* const* items, int n);
    void avisarSiHayMas(bool hayMas);
    bool cargarVehiculo(int id, Vehiculo& v);
    bool cargarMecanico(int id, Mecanico& m);
    bool cargarRepuesto(int id, Repuesto& rp);
    void mostrarError(Resultado r, int idOrden, int idVeh, int idMec, int idRep, int cantidad, int km);
    void mostrarVehiculo(const Vehiculo& v);
    void mostrarListaVehiculos(const Vehiculo* lista, int cantidad);
    void menuBuscarVehiculo();
    void menuEliminarVehiculo();
    void menuListarVehiculos();
    void menuVehiculos();
    void mostrarMecanico(const Mecanico& m);
    void mostrarListaMecanicos(const Mecanico* lista, int cantidad);
    void menuBuscarMecanico();
    void menuListarMecanicos();
    void menuDarBajaMecanico();
    void menuMecanicos();
    void mostrarRepuesto(const Repuesto& r);
    void mostrarListaRepuestos(const Repuesto* lista, int cantidad);
    void menuBuscarRepuesto();
    void menuEntradaMercancia();
    void menuCambiarPrecio();
    void menuEliminarRepuesto();
    void menuListarRepuestos();
    void menuInventario();
    void mostrarOrden(const OrdenServicio& o);
    void mostrarListaOrdenes(const OrdenServicio* lista, int cantidad);
    void menuAbrirOrden();
    void menuAgregarRepuestoOrden();
    void menuQuitarRepuestoOrden();
    void menuCerrarOrden();
    void menuAnularOrden();
    void menuVerDetalleOrden();
    void menuListarOrdenes();
    void menuOrdenes();
    void menuReporteHistorial();
    void menuReporteRepuestos();
    void menuReporteFacturacion();
    void menuReportes();
    void filaDoble(const char* txt, bool centrar);
    void bordeDoble(const char* izq, const char* der);
    void menuVerificarIntegridad();
    void menuCrearBackup();
    void menuMantenimiento();
    void menuPrincipal(const Taller& taller);
};

#endif
