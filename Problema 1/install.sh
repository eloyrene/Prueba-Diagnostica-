#!/bin/bash
# ============================================================
# install.sh  -  Problema 1: (x+1)^n con Triangulo de Pascal
# Instala dependencias, compila C y verifica Python 3
# Lenguajes: C y Python 3
# ============================================================

set -e  # detener si cualquier comando falla

echo "============================================"
echo "  Instalacion y compilacion - Problema 1   "
echo "  Lenguajes: C y Python 3                  "
echo "============================================"
echo ""

# ── Verificar / instalar GCC ──
if ! command -v gcc &>/dev/null; then
    echo "[INFO] GCC no encontrado. Instalando..."
    sudo apt-get update -qq && sudo apt-get install -y gcc
    echo "[OK] GCC instalado: $(gcc --version | head -1)"
else
    echo "[OK] GCC: $(gcc --version | head -1)"
fi

# ── Verificar / instalar Python 3 ──
if ! command -v python3 &>/dev/null; then
    echo "[INFO] Python 3 no encontrado. Instalando..."
    sudo apt-get update -qq && sudo apt-get install -y python3
    echo "[OK] Python instalado: $(python3 --version)"
else
    echo "[OK] Python: $(python3 --version)"
fi

echo ""
echo "── Compilando C ──────────────────────────"
gcc -O2 -o problema1_c problema1.c -lm
echo "[OK] Compilado: problema1_c"

echo ""
echo "── Verificando Python ────────────────────"
python3 -c "import math, time, sys; print('[OK] Modulos requeridos disponibles')"

echo ""
echo "── Ejecutando C (n=5, x=2 de prueba) ────"
printf "5\n2\n" | ./problema1_c

echo ""
echo "── Ejecutando Python (n=5, x=2 de prueba) "
printf "5\n2\n" | python3 problema1.py

echo ""
echo "============================================"
echo "  Archivos generados:"
echo "  - resultado_c.txt      (salida del C)"
echo "  - resultado_python.txt (salida de Python)"
echo "============================================"
