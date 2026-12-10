#include "interfaz/Interfaz.hpp"
#include "taller/OperacionesTaller.hpp"

int main() {
    if (!OperacionesTaller::inicializarArchivos()) {
        Interfaz::errorInicializacion();
        return 1;
    }
    Interfaz interfaz;
    return interfaz.ejecutar();
}

