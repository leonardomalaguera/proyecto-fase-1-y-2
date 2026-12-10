#include "persistencia/GestorArchivos.hpp"

#include <cstring>
#include <filesystem>

namespace {
char gArchivoConError[160] = "";
}

void GestorArchivos::registrarFallo(const char* ruta) {
    std::strncpy(gArchivoConError, ruta, sizeof gArchivoConError - 1);
    gArchivoConError[sizeof gArchivoConError - 1] = '\0';
}

const char* GestorArchivos::ultimoArchivoConError() { return gArchivoConError; }

long long GestorArchivos::posicionRegistro(std::size_t tamRegistro, int indice) {
    return static_cast<long long>(sizeof(ArchivoHeader)) + static_cast<long long>(indice) * static_cast<long long>(tamRegistro);
}

bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& h) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return false; }
    f.seekg(0, std::ios::beg);
    f.read(reinterpret_cast<char*>(&h), sizeof h);
    if (!f) { registrarFallo(ruta); return false; }
    return true;
}

// Sobrescribe unicamente el header (posicion 0); no toca los registros.
bool GestorArchivos::escribirHeader(const char* ruta, const ArchivoHeader& h) {
    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return false; }
    f.seekp(0, std::ios::beg);
    f.write(reinterpret_cast<const char*>(&h), sizeof h);
    f.flush();
    if (!f) { registrarFallo(ruta); return false; }
    return true;
}

// Si el archivo no existe lo crea con su header inicial; si existe no lo modifica.
// Retorna true si el archivo quedo listo para usarse.
bool GestorArchivos::inicializarArchivo(const char* ruta) {
    {
        std::ifstream existente(ruta, std::ios::binary);
        if (existente.is_open()) {
            ArchivoHeader h;
            existente.read(reinterpret_cast<char*>(&h), sizeof h);
            if (!existente) { registrarFallo(ruta); return false; }
            return true;
        }
    }
    std::ofstream nuevo(ruta, std::ios::binary);
    if (!nuevo.is_open()) { registrarFallo(ruta); return false; }
    ArchivoHeader h;
    h.cantidadRegistros = 0;
    h.proximoID = 1;
    h.registrosActivos = 0;
    h.version = 1;
    nuevo.write(reinterpret_cast<const char*>(&h), sizeof h);
    nuevo.flush();
    if (!nuevo) { registrarFallo(ruta); return false; }
    return true;
}

int GestorArchivos::contarActivos(const char* ruta) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return -1;
    return h.registrosActivos;
}

bool GestorArchivos::existeArchivo(const char* ruta) {
    std::ifstream f(ruta, std::ios::binary);
    return f.is_open();
}

bool GestorArchivos::crearCarpeta(const char* ruta) {
    std::error_code ec;
    std::filesystem::create_directories(ruta, ec);
    if (ec || !std::filesystem::is_directory(ruta, ec)) { registrarFallo(ruta); return false; }
    return true;
}

// Copia byte a byte (en bloques de 4096) un archivo binario
bool GestorArchivos::copiarArchivoBinario(const char* origen, const char* destino) {
    std::ifstream in(origen, std::ios::binary);
    if (!in.is_open()) { registrarFallo(origen); return false; }
    std::ofstream out(destino, std::ios::binary);
    if (!out.is_open()) { registrarFallo(destino); return false; }
    char buffer[4096];
    while (in) {
        in.read(buffer, sizeof buffer);
        std::streamsize leidos = in.gcount();
        if (leidos > 0) out.write(buffer, leidos);
    }
    out.flush();
    if (!out) { registrarFallo(destino); return false; }
    return true;
}
