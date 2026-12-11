#!/bin/sh
# Caso de Uso 2: regresion contra el Proyecto 2.
# Ejecuta el Proyecto 3 con las MISMAS entradas del Proyecto 2 (entrada_*.txt) sobre los mismos .bin del
# Proyecto 2 y compara con diff contra las salidas del Proyecto 2 (pruebas/p2_salidas/).
# Las fechas y horas (AAAA-MM-DD, HH:MM, carpetas de backup) dependen del reloj del momento en que se ejecuta,
# por eso se normalizan antes de comparar: es la unica transformacion que se aplica.
# Uso (Git Bash / Linux / macOS):  sh pruebas/correr_regresion.sh
cd "$(dirname "$0")/.." || exit 1
if [ -f ./proyecto.exe ]; then PROG=./proyecto.exe; else PROG=./proyecto; fi
[ -d datos_p2 ] || cp -r datos datos_p2        # copia intacta de los .bin del Proyecto 2
mkdir -p pruebas/p3_salidas pruebas/diffs
normalizar() { sed -E 's/[0-9]{4}-[0-9]{2}-[0-9]{2}_[0-9]{2}-[0-9]{2}/FECHA_HORA/g; s/[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}/FECHA_HORA/g; s/[0-9]{4}-[0-9]{2}-[0-9]{2}/FECHA/g' "$1"; }

limpio()  { rm -rf datos; }
sembrar() { rm -rf datos; cp -r datos_p2 datos; }
correr()  { $PROG < "pruebas/entrada_$1.txt" > "pruebas/p3_salidas/salida_$1.txt" 2>&1; }

limpio; correr 1a; correr 1b
limpio; correr 2
sembrar; correr 3a; correr 3b; correr 3c
sembrar; correr 4a; correr 4b
sembrar; correr 5a; correr 5b
sembrar; correr 6
sembrar; rm -rf backup_*; correr 7a; cp backup_*/vehiculos.bin datos/vehiculos.bin; correr 7b; rm -rf backup_*
sembrar; correr 8
rm -rf datos; cp -r datos_p2 datos; rm -rf datos_p2

total=0; iguales=0
: > pruebas/diffs/resultado_diff.txt
for f in pruebas/p2_salidas/salida_*.txt; do
    n=$(basename "$f")
    total=$((total+1))
    normalizar "$f" > /tmp/p2_norm.txt
    normalizar "pruebas/p3_salidas/$n" > /tmp/p3_norm.txt
    if diff -u /tmp/p2_norm.txt /tmp/p3_norm.txt > "pruebas/diffs/diff_$n"; then
        iguales=$((iguales+1)); echo "IDENTICA  $n" | tee -a pruebas/diffs/resultado_diff.txt
        rm -f "pruebas/diffs/diff_$n"
    else
        echo "DIFERENTE $n  (ver pruebas/diffs/diff_$n)" | tee -a pruebas/diffs/resultado_diff.txt
    fi
done
echo "Salidas identicas: $iguales de $total" | tee -a pruebas/diffs/resultado_diff.txt
