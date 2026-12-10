#include "vehiculos/vehiculos.hpp"

#include <cstring>

#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Vehiculo::Vehiculo() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }

Vehiculo::Vehiculo(const char* placa_, const char* marca_, const char* modelo_, int anio_, int km_,
                   const char* nombre_, const char* cedula_, const char* telefono_) : Vehiculo() {
    // Los datos invalidos se rechazan (el campo queda vacio o en cero) y estaCompleto() lo refleja.
    fijarPlaca(placa_);
    setMarca(marca_);
    setModelo(modelo_);
    setAnio(anio_);
    setKilometraje(km_);
    setNombrePropietario(nombre_);
    setCedulaPropietario(cedula_);
    setTelefonoPropietario(telefono_);
}

int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::estaEliminado() const { return eliminado; }
std::time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
std::time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Vehiculo::setMarca(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof marca)) return false;
    Formatos::copiar(marca, v, sizeof marca);
    return true;
}

bool Vehiculo::setModelo(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof modelo)) return false;
    Formatos::copiar(modelo, v, sizeof modelo);
    return true;
}

bool Vehiculo::setAnio(int v) {
    if (!Validaciones::enRango(v, ANIO_MIN, ANIO_MAX)) return false;
    anio = v;
    return true;
}

bool Vehiculo::setKilometraje(int v) {
    if (!Validaciones::mayorOIgual(v, 0)) return false;
    kilometraje = v;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof nombrePropietario)) return false;
    Formatos::copiar(nombrePropietario, v, sizeof nombrePropietario);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* v) {
    if (!Validaciones::cedulaValida(v) || !Validaciones::cabeEnBuffer(v, sizeof cedulaPropietario)) return false;
    Formatos::copiar(cedulaPropietario, v, sizeof cedulaPropietario);
    Formatos::aMayusculas(cedulaPropietario);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof telefonoPropietario)) return false;
    Formatos::copiar(telefonoPropietario, v, sizeof telefonoPropietario);
    return true;
}

bool Vehiculo::fijarPlaca(const char* v) {
    if (!Validaciones::placaValida(v) || !Validaciones::cabeEnBuffer(v, sizeof placa)) return false;
    Formatos::copiar(placa, v, sizeof placa);
    Formatos::aMayusculas(placa);
    return true;
}

bool Vehiculo::estaCompleto() const {
    return Validaciones::placaValida(placa) && Validaciones::noVacio(marca) && Validaciones::noVacio(modelo) &&
           Validaciones::enRango(anio, ANIO_MIN, ANIO_MAX) && Validaciones::mayorOIgual(kilometraje, 0) &&
           Validaciones::noVacio(nombrePropietario) && Validaciones::cedulaValida(cedulaPropietario) &&
           Validaciones::noVacio(telefonoPropietario);
}

std::size_t Vehiculo::tamanio() { return sizeof(Vehiculo); }

void Vehiculo::asignarIdentidad(int idNuevo, std::time_t ahora) {
    id = idNuevo;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}
void Vehiculo::actualizarModificacion(std::time_t ahora) { fechaUltimaModificacion = ahora; }
void Vehiculo::marcarComoEliminado() { eliminado = true; }
