#include "repuestos/Repuesto.hpp"

#include <cstring>
#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

Repuesto::Repuesto() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }

Repuesto::Repuesto(const char* codigo_, const char* nombre_, const char* marca_, float precio_, int stock_, int minimo_) : Repuesto() {
    fijarCodigo(codigo_);
    setNombre(nombre_);
    setMarca(marca_);
    setPrecio(precio_);
    setStock(stock_);
    setStockMinimo(minimo_);
}

int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::estaEliminado() const { return eliminado; }
std::time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
std::time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Repuesto::fijarCodigo(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof codigo)) return false;
    Formatos::copiar(codigo, v, sizeof codigo);
    Formatos::aMayusculas(codigo);
    return true;
}

bool Repuesto::setNombre(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof nombre)) return false;
    Formatos::copiar(nombre, v, sizeof nombre);
    return true;
}

bool Repuesto::setMarca(const char* v) {
    if (!Validaciones::noVacio(v) || !Validaciones::cabeEnBuffer(v, sizeof marca)) return false;
    Formatos::copiar(marca, v, sizeof marca);
    return true;
}

bool Repuesto::setPrecio(float v) {
    if (!Validaciones::mayorQue(v, 0.0f)) return false;
    precio = v;
    return true;
}

bool Repuesto::setStock(int v) {
    if (!Validaciones::mayorOIgual(v, 0)) return false;
    stock = v;
    return true;
}

bool Repuesto::setStockMinimo(int v) {
    if (!Validaciones::mayorOIgual(v, 0)) return false;
    stockMinimo = v;
    return true;
}

bool Repuesto::agregarStock(int cantidad) {
    if (cantidad <= 0) return false;
    stock += cantidad;
    return true;
}

bool Repuesto::descontarStock(int cantidad) {
    if (cantidad <= 0 || cantidad > stock) return false;
    stock -= cantidad;
    return true;
}

bool Repuesto::estaBajoStock() const { return stock <= stockMinimo; }

bool Repuesto::estaCompleto() const {
    return Validaciones::noVacio(codigo) && Validaciones::noVacio(nombre) && Validaciones::noVacio(marca) &&
           Validaciones::mayorQue(precio, 0.0f) && Validaciones::mayorOIgual(stock, 0) &&
           Validaciones::mayorOIgual(stockMinimo, 0);
}

std::size_t Repuesto::tamanio() { return sizeof(Repuesto); }

void Repuesto::asignarIdentidad(int idNuevo, std::time_t ahora) {
    id = idNuevo;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}
void Repuesto::actualizarModificacion(std::time_t ahora) { fechaUltimaModificacion = ahora; }
void Repuesto::marcarComoEliminado() { eliminado = true; }
