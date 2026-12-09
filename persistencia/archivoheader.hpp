#ifndef PERSISTENCIA_ARCHIVOHEADER_HPP
#define PERSISTENCIA_ARCHIVOHEADER_HPP

struct ArchivoHeader {
    int cantidadRegistros;   // total historico (incluye eliminados logicamente)
    int proximoID;           // siguiente ID a asignar
    int registrosActivos;    // registros con eliminado == false
    int version;             // version del formato del archivo
};

#endif // PERSISTENCIA_ARCHIVOHEADER_HPP