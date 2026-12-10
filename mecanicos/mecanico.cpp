#include "mecanicos/mecanico.hpp"
#include <cstring>

#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Mecanico::Mecanico() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }

Mecanico::Mecanico(const char* nombre_, const char* cedula_, const char* especialidad_, const char* fecha_) : Mecanico() {
    setNombre(nombre_);
    fijarCedula(cedula_);
    setEspecialidad(especialidad_);
    setFechaIngreso(fecha_);
}

int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::estaEliminado() const { return eliminado; }
std::time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
std::time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Mecanico::setNombre(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof nombre)) return false;
    Formatos::copiar(nombre, v, sizeof nombre);
    return true;
}

bool Mecanico::fijarCedula(const char* v) {
    if (!Validaciones::cedulaValida(v) || !Validaciones::cabeEnBuffer(v, sizeof cedula)) return false;
    Formatos::copiar(cedula, v, sizeof cedula);
    Formatos::aMayusculas(cedula);
    return true;
}

bool Mecanico::setEspecialidad(const char* v) {
    if (!Validaciones::cabeEnBuffer(v, sizeof especialidad)) return false;
    char tmp[sizeof especialidad];
    Formatos::copiar(tmp, v, sizeof tmp);
    Formatos::aMayusculas(tmp);
    if (!Validaciones::especialidadValida(tmp)) return false;
    Formatos::copiar(especialidad, tmp, sizeof especialidad);
    return true;
}

bool Mecanico::setFechaIngreso(const char* v) {
    if (!Validaciones::fechaValida(v)) return false;
    Formatos::copiar(fechaIngreso, v, sizeof fechaIngreso);
    return true;
}

bool Mecanico::estaCompleto() const {
    return Validaciones::noVacio(nombre) && Validaciones::cedulaValida(cedula) &&
           Validaciones::especialidadValida(especialidad) && Validaciones::fechaValida(fechaIngreso);
}

std::size_t Mecanico::tamanio() { return sizeof(Mecanico); }

void Mecanico::asignarIdentidad(int idNuevo, std::time_t ahora) {
    id = idNuevo;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}
void Mecanico::actualizarModificacion(std::time_t ahora) { fechaUltimaModificacion = ahora; }
void Mecanico::marcarComoEliminado() { eliminado = true; }
