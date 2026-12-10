#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include <cstddef>
#include <ctime>
#include <fstream>
#include <type_traits>

#include "persistencia/ArchivoHeader.hpp"

// Respuesta de las operaciones de archivo.
enum EstadoArchivo {
    ARCH_OK = 0,
    ARCH_NO_ABRE,           // el archivo no se pudo abrir
    ARCH_ID_INEXISTENTE,    // el ID no corresponde a ningun registro del archivo
    ARCH_YA_ELIMINADO,      // el registro ya estaba marcado como eliminado
    ARCH_ERROR_IO           // fallo de lectura o escritura
};

// Gestor generico de archivos binarios: lee y escribe registros y headers.
// No aplica reglas de negocio ni usa cin/cout. No se instancia: todo es estatico.
//
// INTERFAZ MINIMA que exige a todo tipo T de entidad con header (ver README_V3, seccion 5):
//   publico :  int getId() const;   bool estaEliminado() const;   static std::size_t tamanio();
//   privado (accesible por 'friend class GestorArchivos'):
//              void asignarIdentidad(int id, std::time_t ahora);
//              void actualizarModificacion(std::time_t ahora);
//              void marcarComoEliminado();
// Para taller.bin (un solo registro, sin header) basta:  static tamanio()  y  void inicializarFechas(time_t).
class GestorArchivos {
public:
    GestorArchivos() = delete;

    // ---- header (cualquier archivo de entidades) ----
    static bool inicializarArchivo(const char* ruta);
    static bool leerHeader(const char* ruta, ArchivoHeader& h);
    static bool escribirHeader(const char* ruta, const ArchivoHeader& h);
    static int contarActivos(const char* ruta);              // lee solo el header; -1 si falla

    // ---- ubicacion por calculo ----
    // posicion = sizeof(ArchivoHeader) + indice * tamRegistro  (se implementa una sola vez)
    static long long posicionRegistro(std::size_t tamRegistro, int indice);

    // ---- las cinco operaciones de registro, genericas ----
    template <class T> static int totalRegistros(const char* ruta);        // registros que caben en el archivo; -1 si falla
    template <class T> static EstadoArchivo guardar(const char* ruta, T& x);
    template <class T> static EstadoArchivo leerPorID(const char* ruta, int id, T& out, long long* posicion = nullptr);
    template <class T> static EstadoArchivo sobrescribir(const char* ruta, T& x);
    template <class T> static EstadoArchivo marcarEliminado(const char* ruta, int id);

    // ---- recorrido generico: un registro en memoria a la vez ----
    // 'visitar' recibe (const T&) y retorna true para continuar o false para detener el recorrido.
    template <class T, class Visitante> static EstadoArchivo recorrer(const char* ruta, Visitante visitar);

    // ---- archivo de un unico registro, sin header (taller.bin) ----
    template <class T> static bool leerUnico(const char* ruta, T& out);
    template <class T> static bool guardarUnico(const char* ruta, T& x);

    // ---- utilidades de archivos y carpetas ----
    static bool existeArchivo(const char* ruta);
    static bool crearCarpeta(const char* ruta);
    static bool copiarArchivoBinario(const char* origen, const char* destino);
    static const char* ultimoArchivoConError();               // para que la Interfaz nombre el archivo que fallo

private:
    static void registrarFallo(const char* ruta);
    template <class T> static long long totalEnStream(std::istream& f);
};

// ======================================================================
// Implementacion de los templates. Va en el .hpp porque el compilador necesita
// ver el cuerpo completo para generar el codigo de cada T donde se usa.
// ======================================================================

template <class T>
long long GestorArchivos::totalEnStream(std::istream& f) {
    f.seekg(0, std::ios::end);
    long long tam = static_cast<long long>(f.tellg());
    if (tam < static_cast<long long>(sizeof(ArchivoHeader))) return 0;
    return (tam - static_cast<long long>(sizeof(ArchivoHeader))) / static_cast<long long>(T::tamanio());
}

template <class T>
int GestorArchivos::totalRegistros(const char* ruta) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return -1; }
    return static_cast<int>(totalEnStream<T>(f));
}

// 1) Guardar: ID desde el header, escribe al final y actualiza el header.
template <class T>
EstadoArchivo GestorArchivos::guardar(const char* ruta, T& x) {
    static_assert(std::is_trivially_copyable<T>::value, "T debe poder escribirse byte a byte");
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return ARCH_NO_ABRE;
    x.asignarIdentidad(h.proximoID, std::time(nullptr));
    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return ARCH_NO_ABRE; }
    f.seekp(posicionRegistro(T::tamanio(), h.cantidadRegistros), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), static_cast<std::streamsize>(T::tamanio()));
    f.flush();
    if (!f) { registrarFallo(ruta); return ARCH_ERROR_IO; }
    f.close();
    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    if (!escribirHeader(ruta, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// 2) Leer por ID: indice = id - 1, posicion por calculo, sin recorrer. Entrega activos y eliminados.
template <class T>
EstadoArchivo GestorArchivos::leerPorID(const char* ruta, int id, T& out, long long* posicion) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return ARCH_NO_ABRE; }
    long long total = totalEnStream<T>(f);
    if (id < 1 || id > total) return ARCH_ID_INEXISTENTE;
    long long pos = posicionRegistro(T::tamanio(), id - 1);
    f.seekg(pos, std::ios::beg);
    f.read(reinterpret_cast<char*>(&out), static_cast<std::streamsize>(T::tamanio()));
    if (!f) { registrarFallo(ruta); return ARCH_ERROR_IO; }
    if (posicion) *posicion = pos;
    return ARCH_OK;
}

// 3) Sobrescribir en su posicion original y actualizar fechaUltimaModificacion.
template <class T>
EstadoArchivo GestorArchivos::sobrescribir(const char* ruta, T& x) {
    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return ARCH_NO_ABRE; }
    long long total = totalEnStream<T>(f);
    if (x.getId() < 1 || x.getId() > total) return ARCH_ID_INEXISTENTE;
    x.actualizarModificacion(std::time(nullptr));
    f.seekp(posicionRegistro(T::tamanio(), x.getId() - 1), std::ios::beg);
    f.write(reinterpret_cast<const char*>(&x), static_cast<std::streamsize>(T::tamanio()));
    f.flush();
    if (!f) { registrarFallo(ruta); return ARCH_ERROR_IO; }
    return ARCH_OK;
}

// 4) Borrado logico: eliminado = true y registrosActivos-- en el header.
template <class T>
EstadoArchivo GestorArchivos::marcarEliminado(const char* ruta, int id) {
    T x;
    EstadoArchivo e = leerPorID<T>(ruta, id, x);
    if (e != ARCH_OK) return e;
    if (x.estaEliminado()) return ARCH_YA_ELIMINADO;
    x.marcarComoEliminado();
    e = sobrescribir<T>(ruta, x);
    if (e != ARCH_OK) return e;
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return ARCH_NO_ABRE;
    h.registrosActivos--;
    if (!escribirHeader(ruta, h)) return ARCH_ERROR_IO;
    return ARCH_OK;
}

// Recorrido secuencial generico (un solo registro en memoria a la vez).
template <class T, class Visitante>
EstadoArchivo GestorArchivos::recorrer(const char* ruta, Visitante visitar) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return ARCH_NO_ABRE; }
    long long total = totalEnStream<T>(f);
    f.seekg(posicionRegistro(T::tamanio(), 0), std::ios::beg);
    T x;
    for (long long i = 0; i < total; i++) {
        f.read(reinterpret_cast<char*>(&x), static_cast<std::streamsize>(T::tamanio()));
        if (!f) { registrarFallo(ruta); return ARCH_ERROR_IO; }
        if (!visitar(static_cast<const T&>(x))) break;
    }
    return ARCH_OK;
}

template <class T>
bool GestorArchivos::leerUnico(const char* ruta, T& out) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return false; }
    f.read(reinterpret_cast<char*>(&out), static_cast<std::streamsize>(T::tamanio()));
    if (!f) { registrarFallo(ruta); return false; }
    return true;
}

template <class T>
bool GestorArchivos::guardarUnico(const char* ruta, T& x) {
    x.inicializarFechas(std::time(nullptr));
    std::ofstream f(ruta, std::ios::binary);
    if (!f.is_open()) { registrarFallo(ruta); return false; }
    f.write(reinterpret_cast<const char*>(&x), static_cast<std::streamsize>(T::tamanio()));
    f.flush();
    if (!f) { registrarFallo(ruta); return false; }
    return true;
}

#endif
