#!/bin/sh
# Casos de uso propios del Proyecto 3: 1 (compatibilidad con los .bin del P2) y 3 (setters que protegen el objeto).
# Los casos 2, 4, 5 y 6 se documentan en correr_regresion.sh, cu4_*.txt, cu5_*.txt y cu6_*.txt.
# Uso:  make && sh pruebas/correr_pruebas_p3.sh      (desde la carpeta del proyecto)
cd "$(dirname "$0")/.." || exit 1
if [ -f ./proyecto.exe ]; then PROG=./proyecto.exe; else PROG=./proyecto; fi
cp -r datos .datos_p2 || exit 1
sumas() { md5sum datos/*.bin 2>/dev/null || md5 -r datos/*.bin; }

echo "CU1: compatibilidad con los .bin del Proyecto 2"
sumas > pruebas/.antes.txt
$PROG < pruebas/entrada_p3_cu1.txt > pruebas/salida_p3_cu1.txt 2>&1
sumas > pruebas/.despues.txt
if diff pruebas/.antes.txt pruebas/.despues.txt > /dev/null; then echo "  los .bin quedaron byte a byte iguales (solo se leyeron)"; else echo "  ATENCION: los .bin cambiaron"; fi

echo "CU3: setters que protegen el objeto"
sumas > pruebas/.antes.txt
$PROG < pruebas/entrada_p3_cu3.txt > pruebas/salida_p3_cu3.txt 2>&1
sumas > pruebas/.despues.txt
if diff pruebas/.antes.txt pruebas/.despues.txt > /dev/null; then echo "  vehiculos.bin y repuestos.bin sin cambios: no se escribio nada en disco"; else echo "  ATENCION: los .bin cambiaron"; fi

echo "CU3 (a nivel de clases): prueba_setters.cpp"
OBJS=$(ls */*.o | grep -v interfaz/)
g++ -std=c++17 -Wall -Wextra -I. pruebas/prueba_setters.cpp $OBJS -o pruebas/.prueba_setters && ./pruebas/.prueba_setters > pruebas/salida_p3_cu3_setters.txt
sumas > pruebas/.despues.txt
diff pruebas/.antes.txt pruebas/.despues.txt > /dev/null && echo "  .bin sin cambios tras la prueba de clases"

rm -rf datos; cp -r .datos_p2 datos; rm -rf .datos_p2 pruebas/.antes.txt pruebas/.despues.txt pruebas/.prueba_setters
echo "Listo. datos/ restaurada."
