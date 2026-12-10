#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

class Taller;

// Arranque del sistema y acceso al registro unico del taller.
class OperacionesTaller {
public:
    OperacionesTaller() = delete;

    static bool inicializarArchivos();     // crea datos/ y los archivos de entidades que falten (con su header)
    static bool existe();                  // existe taller.bin?
    static bool obtener(Taller& out);
    static bool registrar(Taller& datos);  // crea taller.bin (primer arranque)
};

#endif
