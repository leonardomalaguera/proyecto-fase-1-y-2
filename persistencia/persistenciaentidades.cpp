#include "persistencia/persistenciaentidades.hpp"
#include "vehiculos/vehiculos.hpp"
#include "persistencia/rutas.hpp"
#include "persistencia/archivoheader.hpp"
#include <fstream>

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


