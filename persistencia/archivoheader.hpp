#ifndef PERSISTENCIA_ARCHIVOHEADER_HPP
#define PERSISTENCIA_ARCHIVOHEADER_HPP

struct ArchivoHeader {
    int cantidadRegistros;   // total historico (incluye eliminados logicamente)
    int proximoID;           // siguiente ID a asignar
    int registrosActivos;    // registros con eliminado == false
    int version;             // version del formato del archivo
};
static_assert(sizeof(ArchivoHeader) == 16, "El header debe medir 16 bytes ");

#endif // PERSISTENCIA_ARCHIVOHEADER_HPP