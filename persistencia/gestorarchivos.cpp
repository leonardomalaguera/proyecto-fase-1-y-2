#include <istream>
#include "persistencia/archivoheader.hpp"
#include "utilidades/resultado.hpp"
#include "persistencia/gestorarchivos.hpp"
#include <fstream>
#include <filesystem>
#include <cstring>

static char gArchivoConError[160] = "";

void registrarFalloArchivo(const char* ruta) {
    strncpy(gArchivoConError, ruta, sizeof gArchivoConError - 1);
    gArchivoConError[sizeof gArchivoConError - 1] = '\0';
}

const char* ultimoArchivoConError() { return gArchivoConError; }

// posicion en bytes del registro con indice fisico i: sizeof(header) + i * sizeof(Estructura)
long long posicionRegistro(size_t tamRegistro, int indice) {
    return (long long)sizeof(ArchivoHeader) + (long long)indice * (long long)tamRegistro;
}

// cantidad de registros que realmente caben en el archivo, calculada con su tamano en bytes
long long totalRegistrosEnStream(std::istream& f, size_t tamRegistro) {
    f.seekg(0, std::ios::end);
    long long tam = (long long)f.tellg();
    if (tam < (long long)sizeof(ArchivoHeader)) return 0;
    return (tam - (long long)sizeof(ArchivoHeader)) / (long long)tamRegistro;
}

// -1 si el archivo no se puede abrir
int totalRegistrosEnArchivo(const char* ruta, size_t tamRegistro) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(ruta); return -1; }
    return (int)totalRegistrosEnStream(f, tamRegistro);
}

// Operaciones sobre el header (cualquier archivo de entidades) 

bool leerHeader(const char* ruta, ArchivoHeader& h) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(ruta); return false; }
    f.seekg(0, std::ios::beg);
    f.read(reinterpret_cast<char*>(&h), sizeof h);
    if (!f) { registrarFalloArchivo(ruta); return false; }
    return true;
}

// Sobrescribe unicamente el header (posicion 0); no toca los registros
bool escribirHeader(const char* ruta, const ArchivoHeader& h) {
    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFalloArchivo(ruta); return false; }
    f.seekp(0, std::ios::beg);
    f.write(reinterpret_cast<const char*>(&h), sizeof h);
    f.flush();
    if (!f) { registrarFalloArchivo(ruta); return false; }
    return true;
}


bool inicializarArchivo(const char* ruta) {
    {
        std::ifstream existente(ruta, std::ios::binary);
        if (existente.is_open()) {
            ArchivoHeader h;
            existente.read(reinterpret_cast<char*>(&h), sizeof h);
            if (!existente) { registrarFalloArchivo(ruta); return false; }
            return true;
        }
    }
}
    bool crearCarpeta(const char* ruta) {
    std::error_code ec;
    std::filesystem::create_directories(ruta, ec);
    if (ec || !std::filesystem::is_directory(ruta, ec)) { registrarFalloArchivo(ruta); return false; }
    return true;
}

bool existeArchivo(const char* ruta) {
    std::ifstream f(ruta, std::ios::binary);
    return f.is_open();
}

// Copia byte a byte un archivo binario
bool copiarArchivo(const char* origen, const char* destino) {
    std::ifstream in(origen, std::ios::binary);
    if (!in.is_open()) { registrarFalloArchivo(origen); return false; }
    std::ofstream out(destino, std::ios::binary);
    if (!out.is_open()) { registrarFalloArchivo(destino); return false; }
    char buffer[4096];
    while (in) {
        in.read(buffer, sizeof buffer);
        std::streamsize leidos = in.gcount();
        if (leidos > 0) out.write(buffer, leidos);
    }
    out.flush();
    if (!out) { registrarFalloArchivo(destino); return false; }
    return true;
}

Resultado mapear(EstadoArchivo e, Resultado paraInexistente) {
    switch (e) {
        case ARCH_OK: return RES_OK;
        case ARCH_ID_INEXISTENTE: return paraInexistente;
        default: return RES_ERROR_ARCHIVO;
    }
}