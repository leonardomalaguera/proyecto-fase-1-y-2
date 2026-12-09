#ifndef REPUESTOS_REPUESTO_HPP
#define REPUESTOS_REPUESTO_HPP

#include <ctime>

struct Repuesto {
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

inline bool estaBajoStock(const Repuesto* r) { return r->stock <= r->stockMinimo; }

#endif // REPUESTOS_REPUESTO_HPP