#include "persistencia/persistenciaentidades.hpp"
#include "vehiculos/vehiculos.hpp"
#include "persistencia/rutas.hpp"
#include "persistencia/archivoheader.hpp"
#include <fstream>
#include "mecanicos/mecanico.hpp"
#include "repuestos/repuesto.hpp"
#include <cstring>
#include "ordenes/ordenservicio.hpp"
#include "taller/taller.hpp"

int registrosFisicosVehiculos() { return totalRegistrosEnArchivo(RUTA_VEHICULOS, sizeof(Vehiculo)); }

EstadoArchivo guardarVehiculo(Vehiculo& x) {
    ArchivoHeader h;
    if (!leerHeader(RUTA_VEHICULOS, h)) return ARCH_NO_ABRE;
    time_t ahora = time(nullptr);
    x.id = h.proximoID;
    x.eliminado = false;
    x.fechaCreacion = ahora;
    x.fechaUltimaModificacion = ahora;
    std::fstream f(RUTA_VEHICULOS, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_VEHICULOS); return ARCH_NO_ABRE; }
    f.seekp(posicionRegistro(sizeof(Vehiculo), h.cantidadRegistros), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(Vehiculo));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_VEHICULOS); return ARCH_ERROR_IO; }
    f.close();
    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    if (!escribirHeader(RUTA_VEHICULOS, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

EstadoArchivo leerVehiculoPorID(int id, Vehiculo& out, long long* posicion) {
    std::ifstream f(RUTA_VEHICULOS, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_VEHICULOS); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(Vehiculo));
    if (id < 1 || id > total) return ARCH_ID_INEXISTENTE;
    long long pos = posicionRegistro(sizeof(Vehiculo), id - 1);
    f.seekg(pos, std::ios::beg);
    f.read(reinterpret_cast<char*>(&out), sizeof(Vehiculo));
    if (!f) { registrarFalloArchivo(RUTA_VEHICULOS); return ARCH_ERROR_IO; }
    if (posicion) *posicion = pos;
    return ARCH_OK;
}

EstadoArchivo sobrescribirVehiculo(Vehiculo& x) {
    std::fstream f(RUTA_VEHICULOS, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_VEHICULOS); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(Vehiculo));
    if (x.id < 1 || x.id > total) return ARCH_ID_INEXISTENTE;
    x.fechaUltimaModificacion = time(nullptr);
    f.seekp(posicionRegistro(sizeof(Vehiculo), x.id - 1), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(Vehiculo));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_VEHICULOS); return ARCH_ERROR_IO; }
    return ARCH_OK;
}

EstadoArchivo marcarVehiculoEliminado(int id) {
    Vehiculo x;
    EstadoArchivo e = leerVehiculoPorID(id, x);
    if (e != ARCH_OK) return e;
    if (x.eliminado) return ARCH_YA_ELIMINADO;
    x.eliminado = true;
    e = sobrescribirVehiculo(x);
    if (e != ARCH_OK) return e;
    ArchivoHeader h;
    if (!leerHeader(RUTA_VEHICULOS, h)) return ARCH_NO_ABRE;
    h.registrosActivos--;
    if (!escribirHeader(RUTA_VEHICULOS, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

int contarVehiculosActivos() {
    ArchivoHeader h;
    if (!leerHeader(RUTA_VEHICULOS, h)) return -1;
    return h.registrosActivos;
}

int registrosFisicosMecanicos() { return totalRegistrosEnArchivo(RUTA_MECANICOS, sizeof(Mecanico)); }

// 1.- Guardar un registro nuevo
EstadoArchivo guardarMecanico(Mecanico& x) {
    ArchivoHeader h;
    if (!leerHeader(RUTA_MECANICOS, h)) return ARCH_NO_ABRE;
    time_t ahora = time(nullptr);
    x.id = h.proximoID;
    x.eliminado = false;
    x.fechaCreacion = ahora;
    x.fechaUltimaModificacion = ahora;
    std::fstream f(RUTA_MECANICOS, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_MECANICOS); return ARCH_NO_ABRE; }
    f.seekp(posicionRegistro(sizeof(Mecanico), h.cantidadRegistros), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(Mecanico));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_MECANICOS); return ARCH_ERROR_IO; }
    f.close();
    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    if (!escribirHeader(RUTA_MECANICOS, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// 2.- Leer por ID
EstadoArchivo leerMecanicoPorID(int id, Mecanico& out, long long* posicion) {
    std::ifstream f(RUTA_MECANICOS, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_MECANICOS); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(Mecanico));
    if (id < 1 || id > total) return ARCH_ID_INEXISTENTE;
    long long pos = posicionRegistro(sizeof(Mecanico), id - 1);
    f.seekg(pos, std::ios::beg);
    f.read(reinterpret_cast<char*>(&out), sizeof(Mecanico));
    if (!f) { registrarFalloArchivo(RUTA_MECANICOS); return ARCH_ERROR_IO; }
    if (posicion) *posicion = pos;
    return ARCH_OK;
}

// 3.- Sobrescribir el registro en su posicion original y actualizar fechaUltimaModificacion
EstadoArchivo sobrescribirMecanico(Mecanico& x) {
    std::fstream f(RUTA_MECANICOS, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_MECANICOS); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(Mecanico));
    if (x.id < 1 || x.id > total) return ARCH_ID_INEXISTENTE;
    x.fechaUltimaModificacion = time(nullptr);
    f.seekp(posicionRegistro(sizeof(Mecanico), x.id - 1), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(Mecanico));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_MECANICOS); return ARCH_ERROR_IO; }
    return ARCH_OK;
}

// 4.- Borrado logico
EstadoArchivo marcarMecanicoEliminado(int id) {
    Mecanico x;
    EstadoArchivo e = leerMecanicoPorID(id, x);
    if (e != ARCH_OK) return e;
    if (x.eliminado) return ARCH_YA_ELIMINADO;
    x.eliminado = true;
    e = sobrescribirMecanico(x);
    if (e != ARCH_OK) return e;
    ArchivoHeader h;
    if (!leerHeader(RUTA_MECANICOS, h)) return ARCH_NO_ABRE;
    h.registrosActivos--;
    if (!escribirHeader(RUTA_MECANICOS, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// 5.- Contar activos
int contarMecanicosActivos() {
    ArchivoHeader h;
    if (!leerHeader(RUTA_MECANICOS, h)) return -1;
    return h.registrosActivos;
}

int registrosFisicosRepuestos() { return totalRegistrosEnArchivo(RUTA_REPUESTOS, sizeof(Repuesto)); }

// 1.- Guardar un registro nuevo
EstadoArchivo guardarRepuesto(Repuesto& x) {
    ArchivoHeader h;
    if (!leerHeader(RUTA_REPUESTOS, h)) return ARCH_NO_ABRE;
    time_t ahora = time(nullptr);
    x.id = h.proximoID;
    x.eliminado = false;
    x.fechaCreacion = ahora;
    x.fechaUltimaModificacion = ahora;
    std::fstream f(RUTA_REPUESTOS, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_REPUESTOS); return ARCH_NO_ABRE; }
    f.seekp(posicionRegistro(sizeof(Repuesto), h.cantidadRegistros), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(Repuesto));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_REPUESTOS); return ARCH_ERROR_IO; }
    f.close();
    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    if (!escribirHeader(RUTA_REPUESTOS, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// 2.- Leer por ID
EstadoArchivo leerRepuestoPorID(int id, Repuesto& out, long long* posicion) {
    std::ifstream f(RUTA_REPUESTOS, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_REPUESTOS); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(Repuesto));
    if (id < 1 || id > total) return ARCH_ID_INEXISTENTE;
    long long pos = posicionRegistro(sizeof(Repuesto), id - 1);
    f.seekg(pos, std::ios::beg);
    f.read(reinterpret_cast<char*>(&out), sizeof(Repuesto));
    if (!f) { registrarFalloArchivo(RUTA_REPUESTOS); return ARCH_ERROR_IO; }
    if (posicion) *posicion = pos;
    return ARCH_OK;
}

// 3.- Sobrescribir el registro en su posicion original y actualizar fechaUltimaModificacion
EstadoArchivo sobrescribirRepuesto(Repuesto& x) {
    std::fstream f(RUTA_REPUESTOS, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_REPUESTOS); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(Repuesto));
    if (x.id < 1 || x.id > total) return ARCH_ID_INEXISTENTE;
    x.fechaUltimaModificacion = time(nullptr);
    f.seekp(posicionRegistro(sizeof(Repuesto), x.id - 1), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(Repuesto));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_REPUESTOS); return ARCH_ERROR_IO; }
    return ARCH_OK;
}

// 4.- Borrado logico
EstadoArchivo marcarRepuestoEliminado(int id) {
    Repuesto x;
    EstadoArchivo e = leerRepuestoPorID(id, x);
    if (e != ARCH_OK) return e;
    if (x.eliminado) return ARCH_YA_ELIMINADO;
    x.eliminado = true;
    e = sobrescribirRepuesto(x);
    if (e != ARCH_OK) return e;
    ArchivoHeader h;
    if (!leerHeader(RUTA_REPUESTOS, h)) return ARCH_NO_ABRE;
    h.registrosActivos--;
    if (!escribirHeader(RUTA_REPUESTOS, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// 5.- Contar activos
int contarRepuestosActivos() {
    ArchivoHeader h;
    if (!leerHeader(RUTA_REPUESTOS, h)) return -1;
    return h.registrosActivos;
}

int registrosFisicosOrdenes() { return totalRegistrosEnArchivo(RUTA_ORDENES, sizeof(OrdenServicio)); }

// Guardar un registro nuevo: ID desde el header, escribe al final, actualiza el header
EstadoArchivo guardarOrden(OrdenServicio& x) {
    ArchivoHeader h;
    if (!leerHeader(RUTA_ORDENES, h)) return ARCH_NO_ABRE;
    time_t ahora = time(nullptr);
    x.id = h.proximoID;
    x.eliminado = false;
    x.fechaCreacion = ahora;
    x.fechaUltimaModificacion = ahora;
    std::fstream f(RUTA_ORDENES, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_ORDENES); return ARCH_NO_ABRE; }
    f.seekp(posicionRegistro(sizeof(OrdenServicio), h.cantidadRegistros), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(OrdenServicio));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_ORDENES); return ARCH_ERROR_IO; }
    f.close();
    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    if (!escribirHeader(RUTA_ORDENES, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// Leer por ID: posicion calculada (indice = id - 1), sin recorrer el archivo.
//    Entrega el registro este activo o eliminado. 'posicion' (opcional) recibe el byte leido.
EstadoArchivo leerOrdenPorID(int id, OrdenServicio& out, long long* posicion) {
    std::ifstream f(RUTA_ORDENES, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_ORDENES); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(OrdenServicio));
    if (id < 1 || id > total) return ARCH_ID_INEXISTENTE;
    long long pos = posicionRegistro(sizeof(OrdenServicio), id - 1);
    f.seekg(pos, std::ios::beg);
    f.read(reinterpret_cast<char*>(&out), sizeof(OrdenServicio));
    if (!f) { registrarFalloArchivo(RUTA_ORDENES); return ARCH_ERROR_IO; }
    if (posicion) *posicion = pos;
    return ARCH_OK;
}

//Sobrescribir el registro en su posicion original y actualizar fechaUltimaModificacion
EstadoArchivo sobrescribirOrden(OrdenServicio& x) {
    std::fstream f(RUTA_ORDENES, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_ORDENES); return ARCH_NO_ABRE; }
    long long total = totalRegistrosEnStream(f, sizeof(OrdenServicio));
    if (x.id < 1 || x.id > total) return ARCH_ID_INEXISTENTE;
    x.fechaUltimaModificacion = time(nullptr);
    f.seekp(posicionRegistro(sizeof(OrdenServicio), x.id - 1), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), sizeof(OrdenServicio));
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_ORDENES); return ARCH_ERROR_IO; }
    return ARCH_OK;
}

//Borrado logico: eliminado = true y registrosActivos-- en el header
EstadoArchivo marcarOrdenEliminado(int id) {
    OrdenServicio x;
    EstadoArchivo e = leerOrdenPorID(id, x);
    if (e != ARCH_OK) return e;
    if (x.eliminado) return ARCH_YA_ELIMINADO;
    x.eliminado = true;
    e = sobrescribirOrden(x);
    if (e != ARCH_OK) return e;
    ArchivoHeader h;
    if (!leerHeader(RUTA_ORDENES, h)) return ARCH_NO_ABRE;
    h.registrosActivos--;
    if (!escribirHeader(RUTA_ORDENES, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// 5) Contar activos: lee solo el header. Retorna -1 si no se pudo leer.
int contarOrdenesActivas() {
    ArchivoHeader h;
    if (!leerHeader(RUTA_ORDENES, h)) return -1;
    return h.registrosActivos;
}

bool existeArchivoTaller() { return existeArchivo(RUTA_TALLER); }

bool leerTaller(Taller& t) {
    std::ifstream f(RUTA_TALLER, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_TALLER); return false; }
    f.seekg(0, std::ios::beg);
    f.read(reinterpret_cast<char*>(&t), sizeof t);
    if (!f) { registrarFalloArchivo(RUTA_TALLER); return false; }
    return true;
}

bool guardarTaller(Taller& t) {
    time_t ahora = time(nullptr);
    t.fechaCreacion = ahora;
    t.fechaUltimaModificacion = ahora;
    std::ofstream f(RUTA_TALLER, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(RUTA_TALLER); return false; }
    f.write(reinterpret_cast<const char*>(&t), sizeof t);
    f.flush();
    if (!f) { registrarFalloArchivo(RUTA_TALLER); return false; }
    return true;
}

// Crea la carpeta datos/ y los archivos de entidades que falten (con su header inicial).
bool inicializarArchivosSistema() {
    if (!crearCarpeta(DIR_DATOS)) return false;
    return inicializarArchivo(RUTA_VEHICULOS) && inicializarArchivo(RUTA_MECANICOS) &&
           inicializarArchivo(RUTA_REPUESTOS) && inicializarArchivo(RUTA_ORDENES);
}