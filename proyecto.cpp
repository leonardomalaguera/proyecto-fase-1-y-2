
#include "taller/taller.hpp"
#include "persistencia/gestorarchivos.hpp"
#include "persistencia/persistenciaentidades.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>
#include "interfaz/interfaz.hpp"


using namespace std;

int main() {
    if (!inicializarArchivosSistema()) {
        cout << "ERROR: No se pudo preparar el archivo '" << ultimoArchivoConError() << "'. El programa no puede continuar.\n";
        return 1;
    }
    Taller taller;
    memset(&taller, 0, sizeof taller);
    if (!existeArchivoTaller()) {
        if (!pedirDatosTaller(taller)) {
            cout << "No se pudo crear taller.bin (" << ultimoArchivoConError() << "). El programa no puede continuar.\n";
            return 1;
        }
    } else if (!leerTaller(taller)) {
        cout << "ERROR: No se pudo leer el archivo '" << ultimoArchivoConError() << "'. El programa no puede continuar.\n";
        return 1;
    }
    menuPrincipal(taller);
    return 0;
}

