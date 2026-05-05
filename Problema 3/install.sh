#!/bin/bash
# ============================================================
# install.sh  -  Problema 3: Traductor de Palabras Reservadas
# Instala dependencias, compila y ejecuta el programa
# Lenguaje: C++
# ============================================================

set -e

echo "============================================"
echo "  Instalacion y compilacion - Problema 3   "
echo "  Traductor de Palabras Reservadas (C++)    "
echo "============================================"
echo ""

# -- Verificar / instalar G++ --
if ! command -v g++ &>/dev/null; then
    echo "[INFO] G++ no encontrado. Instalando..."
    sudo apt-get update -qq && sudo apt-get install -y g++
    echo "[OK] G++ instalado: $(g++ --version | head -1)"
else
    echo "[OK] G++: $(g++ --version | head -1)"
fi

echo ""
echo "-- Compilando C++ ---------------------"
g++ -O2 -o problema3 problema3.cpp
echo "[OK] Compilado: problema3  (o problema3.exe en Windows)"

echo ""
echo "-- Ejecutando con archivo de prueba ---"
./problema3

echo ""
echo "============================================"
echo "  Archivos generados:"
echo "  - codigo_prueba.c        (programa C de ejemplo)"
echo "  - resultado_traductor.txt (reporte y traduccion)"
echo ""
echo "  Para analizar tu propio archivo:"
echo "  ./problema3 tu_programa.c"
echo "============================================"
