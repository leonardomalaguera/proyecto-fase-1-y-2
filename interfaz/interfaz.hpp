#ifndef INTERFAZ_INTERFAZ_HPP
#define INTERFAZ_INTERFAZ_HPP

#include <cstddef>
#include <ctime>
#include <string>
#include "utilidades/Resultado.hpp"

struct Mecanico;
struct Repuesto;
struct Vehiculo;

extern bool gEOF;
extern bool gEco;

bool entradaTerminada();
void mayusculas(std::string& s);
void recortar(std::string& s);
bool igualCI(const std::string& a, const char* b);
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
int largoUtf8(const char* s);
void imprimirPad(const char* s, int ancho, bool derecha);
void rep(const char* s, int n);
void celda(const char* s, int ancho, bool derecha = false);
void lineaTabla(const char* izq, const char* med, const char* der, const int* w, int n);
void caja(const char* titulo, const char* sub, const char* const* items, int n);
void fmtMoneda(char* buf, std::size_t n, float v);
void fmtFechaHora(char* buf, std::size_t n, std::time_t t);
void avisarSiHayMas(bool hayMas);
bool cargarVehiculo(int id, Vehiculo& v);
bool cargarMecanico(int id, Mecanico& m);
bool cargarRepuesto(int id, Repuesto& rp);
void mostrarError(Resultado r, int idOrden, int idVeh, int idMec, int idRep, int cantidad, int km);

void mostrarVehiculo(const Vehiculo& v);
void mostrarListaVehiculos(const Vehiculo* lista, int cantidad);
void menuRegistrarVehiculo();
void menuBuscarVehiculo();
void menuActualizarVehiculo();
void menuEliminarVehiculo();
void menuListarVehiculos();
void menuVehiculos();

void mostrarMecanico(const Mecanico& m);
void mostrarListaMecanicos(const Mecanico* lista, int cantidad);
void menuRegistrarMecanico();
void menuBuscarMecanico();
void menuListarMecanicos();
void menuDarBajaMecanico();
void menuMecanicos();

void mostrarRepuesto(const Repuesto& r);
void mostrarListaRepuestos(const Repuesto* lista, int cantidad);
void menuRegistrarRepuesto();
void menuBuscarRepuesto();
void menuEntradaMercancia();
void menuCambiarPrecio();
void menuEliminarRepuesto();
void menuListarRepuestos();
void menuInventario();


struct OrdenServicio;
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
void menuVerificarIntegridad();
void menuCrearBackup();
void menuMantenimiento();

struct Taller;
void menuPrincipal(Taller& taller);
bool pedirDatosTaller(Taller& t);

#endif