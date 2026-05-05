#!/bin/bash
# ============================================================
# install.sh  -  Problema 2: Validador de Notacion FEN
# Instala dependencias, compila y ejecuta el programa
# Lenguaje: C++
# ============================================================

set -e

echo "============================================"
echo "  Instalacion y compilacion - Problema 2   "
echo "  Validador de Notacion FEN (C++)           "
echo "============================================"
echo ""

# ── Verificar / instalar G++ ──
if ! command -v g++ &>/dev/null; then
    echo "[INFO] G++ no encontrado. Instalando..."
    sudo apt-get update -qq && sudo apt-get install -y g++
    echo "[OK] G++ instalado: $(g++ --version | head -1)"
else
    echo "[OK] G++: $(g++ --version | head -1)"
fi

echo ""
echo "── Compilando C++ ────────────────────────"
g++ -O2 -o problema2 problema2.cpp
echo "[OK] Compilado: problema2  (o problema2.exe en Windows)"

echo ""
echo "── Ejecutando casos de prueba ────────────"
echo "salir" | ./problema2

echo ""
echo "============================================"
echo "  Archivo generado:"
echo "  - resultado_fen.txt"
echo "============================================"
