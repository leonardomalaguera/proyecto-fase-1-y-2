#include "ordenes/OrdenServicio.hpp"

#include <cstring>

#include "utilidades/Formatos.hpp"
#include "utilidades/Validaciones.hpp"

OrdenServicio::OrdenServicio() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }

OrdenServicio::OrdenServicio(int idVeh, int idMec, int km, const char* falla, const char* fechaAper) : OrdenServicio() {
    idVehiculo = idVeh;
    idMecanico = idMec;
    if (km >= 0) kilometrajeIngreso = km;
    if (Validaciones::noVacio(falla) && Validaciones::cabeEnBuffer(falla, sizeof descripcionFalla))
        Formatos::copiar(descripcionFalla, falla, sizeof descripcionFalla);
    if (Validaciones::fechaValida(fechaAper)) Formatos::copiar(fechaApertura, fechaAper, sizeof fechaApertura);
    Formatos::copiar(estado, "ABIERTA", sizeof estado);
}

int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumDetalles() const { return numDetalles; }
bool OrdenServicio::estaEliminado() const { return eliminado; }
std::time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
std::time_t OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

DetalleOrden OrdenServicio::getDetalle(int indice) const {
    if (indice < 0 || indice >= numDetalles || indice >= MAX_DETALLES) return DetalleOrden();
    return detalles[indice];
}

bool OrdenServicio::estaAbierta() const { return std::strcmp(estado, "ABIERTA") == 0; }
bool OrdenServicio::estaCerrada() const { return std::strcmp(estado, "CERRADA") == 0; }
bool OrdenServicio::estaAnulada() const { return std::strcmp(estado, "ANULADA") == 0; }

// ---------------- reglas de las lineas ----------------
int OrdenServicio::buscarLinea(int idRepuesto) const {
    for (int i = 0; i < numDetalles && i < MAX_DETALLES; i++)
        if (detalles[i].getIdRepuesto() == idRepuesto) return i;
    return -1;
}

ResultadoOrden OrdenServicio::agregarLinea(int idRepuesto, int cantidad, float precioVigente) {
    if (!estaAbierta()) return ResultadoOrden::ESTADO_INVALIDO;
    if (cantidad <= 0 || idRepuesto <= 0 || precioVigente <= 0) return ResultadoOrden::DATO_INVALIDO;
    int idx = buscarLinea(idRepuesto);
    if (idx >= 0) {                                        // acumula; conserva el precio historico de la linea
        detalles[idx].sumarCantidad(cantidad);
        return ResultadoOrden::OK;
    }
    if (numDetalles >= MAX_DETALLES) return ResultadoOrden::LIMITE_LINEAS;
    detalles[numDetalles] = DetalleOrden(idRepuesto, cantidad, precioVigente);   // precio historico congelado
    numDetalles++;
    return ResultadoOrden::OK;
}

ResultadoOrden OrdenServicio::quitarLinea(int idRepuesto, int& cantidadDevuelta) {
    if (!estaAbierta()) return ResultadoOrden::ESTADO_INVALIDO;
    int idx = buscarLinea(idRepuesto);
    if (idx < 0) return ResultadoOrden::LINEA_NO_EXISTE;
    cantidadDevuelta = detalles[idx].getCantidad();
    for (int i = idx; i < numDetalles - 1; i++) detalles[i] = detalles[i + 1];   // compacta
    numDetalles--;
    detalles[numDetalles] = DetalleOrden();                // limpia la ranura que quedo libre
    return ResultadoOrden::OK;
}

float OrdenServicio::calcularSubtotalRepuestos() const {
    float t = 0;
    for (int i = 0; i < numDetalles && i < MAX_DETALLES; i++) t += detalles[i].getCantidad() * detalles[i].getPrecioUnitario();
    return t;
}

float OrdenServicio::calcularTotal() const { return manoObra + calcularSubtotalRepuestos(); }

// ---------------- transiciones de estado ----------------
ResultadoOrden OrdenServicio::cerrar(float mano, const char* fechaCierre_) {
    if (!estaAbierta()) return ResultadoOrden::ESTADO_INVALIDO;
    if (!Validaciones::mayorOIgual(mano, 0.0f) || !Validaciones::fechaValida(fechaCierre_)) return ResultadoOrden::DATO_INVALIDO;
    if (numDetalles == 0 && mano <= 0) return ResultadoOrden::ORDEN_VACIA;
    manoObra = mano;
    Formatos::copiar(estado, "CERRADA", sizeof estado);
    Formatos::copiar(fechaCierre, fechaCierre_, sizeof fechaCierre);
    return ResultadoOrden::OK;
}

ResultadoOrden OrdenServicio::anular() {
    if (!estaAbierta() && !estaCerrada()) return ResultadoOrden::ESTADO_INVALIDO;
    Formatos::copiar(estado, "ANULADA", sizeof estado);
    return ResultadoOrden::OK;
}

bool OrdenServicio::estaCompleto() const {
    if (id < 0 || idVehiculo <= 0 || idMecanico <= 0) return false;
    if (!Validaciones::fechaValida(fechaApertura) || !Validaciones::noVacio(descripcionFalla)) return false;
    if (kilometrajeIngreso < 0 || numDetalles < 0 || numDetalles > MAX_DETALLES) return false;
    return estaAbierta() || estaCerrada() || estaAnulada();
}

std::size_t OrdenServicio::tamanio() { return sizeof(OrdenServicio); }

void OrdenServicio::asignarIdentidad(int idNuevo, std::time_t ahora) {
    id = idNuevo;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}
void OrdenServicio::actualizarModificacion(std::time_t ahora) { fechaUltimaModificacion = ahora; }
void OrdenServicio::marcarComoEliminado() { eliminado = true; }
