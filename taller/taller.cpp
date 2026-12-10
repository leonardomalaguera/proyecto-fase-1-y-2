#include "taller/Taller.hpp"

#include <cstring>

#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Taller::Taller() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }

Taller::Taller(const char* nombre_, const char* rif_, const char* direccion_, const char* telefono_) : Taller() {
    setNombre(nombre_);
    setRif(rif_);
    setDireccion(direccion_);
    setTelefono(telefono_);
}

const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
std::time_t Taller::getFechaCreacion() const { return fechaCreacion; }
std::time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Taller::setNombre(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof nombre)) return false;
    Formatos::copiar(nombre, v, sizeof nombre);
    return true;
}
bool Taller::setRif(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof rif)) return false;
    Formatos::copiar(rif, v, sizeof rif);
    return true;
}
bool Taller::setDireccion(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof direccion)) return false;
    Formatos::copiar(direccion, v, sizeof direccion);
    return true;
}
bool Taller::setTelefono(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof telefono)) return false;
    Formatos::copiar(telefono, v, sizeof telefono);
    return true;
}

bool Taller::estaCompleto() const {
    return Validaciones::noVacio(nombre) && Validaciones::noVacio(rif) &&
           Validaciones::noVacio(direccion) && Validaciones::noVacio(telefono);
}

std::size_t Taller::tamanio() { return sizeof(Taller); }

void Taller::inicializarFechas(std::time_t ahora) {
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}
