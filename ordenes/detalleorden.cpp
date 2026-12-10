#include "ordenes/DetalleOrden.hpp"

#include <cstring>

DetalleOrden::DetalleOrden() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }

DetalleOrden::DetalleOrden(int idRepuesto_, int cantidad_, float precio_) : DetalleOrden() {
    idRepuesto = idRepuesto_;
    setCantidad(cantidad_);
    if (precio_ > 0) precioUnitario = precio_;
}

int DetalleOrden::getIdRepuesto() const { return idRepuesto; }
int DetalleOrden::getCantidad() const { return cantidad; }
float DetalleOrden::getPrecioUnitario() const { return precioUnitario; }
float DetalleOrden::subtotal() const { return cantidad * precioUnitario; }

bool DetalleOrden::setCantidad(int v) {
    if (v <= 0) return false;
    cantidad = v;
    return true;
}

bool DetalleOrden::sumarCantidad(int adicional) {
    if (adicional <= 0) return false;
    cantidad += adicional;
    return true;
}

bool DetalleOrden::estaCompleto() const { return idRepuesto > 0 && cantidad > 0 && precioUnitario > 0; }

std::size_t DetalleOrden::tamanio() { return sizeof(DetalleOrden); }
