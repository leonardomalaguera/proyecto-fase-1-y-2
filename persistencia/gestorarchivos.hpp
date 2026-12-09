#ifndef PERSISTENCIA_GESTORARCHIVOS_HPP
#define PERSISTENCIA_GESTORARCHIVOS_HPP
#include <istream>
#include "persistencia/archivoheader.hpp"
#include "utilidades/resultado.hpp"


struct ArchivoHeader;

// Codigo de estado de la capa de persistencia
enum EstadoArchivo {
    ARCH_OK = 0,
    ARCH_NO_ABRE,           // el archivo no se pudo abrir
    ARCH_ID_INEXISTENTE,    // el ID no corresponde a ningun registro del archivo
    ARCH_YA_ELIMINADO,      // el registro ya estaba marcado como eliminado
    ARCH_ERROR_IO           // fallo de lectura o escritura
};

void registrarFalloArchivo(const char* ruta);
const char* ultimoArchivoConError();
long long posicionRegistro(std::size_t tamRegistro, int indice);
long long totalRegistrosEnStream(std::istream& f, std::size_t tamRegistro);
int totalRegistrosEnArchivo(const char* ruta, std::size_t tamRegistro);
bool leerHeader(const char* ruta, ArchivoHeader& h);
bool escribirHeader(const char* ruta, const ArchivoHeader& h);
bool inicializarArchivo(const char* ruta);
bool crearCarpeta(const char* ruta);
bool existeArchivo(const char* ruta);
bool copiarArchivo(const char* origen, const char* destino);


// Traduce un EstadoArchivo de persistencia a un Resultado de negocio
Resultado mapear(EstadoArchivo e, Resultado paraInexistente);


#endif // PERSISTENCIA_GESTORARCHIVOS_HPP