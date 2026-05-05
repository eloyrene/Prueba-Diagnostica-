"""
Problema 1 
Polinomio (x+1)^n usando Triangulo de Pascal con memoria dinamica
(en Python la memoria dinamica se maneja con listas de listas en el heap)

"""

import time
import math


# ─────────────────────────────────────────────
# Construye el triangulo de Pascal hasta fila n
# Cada fila es una lista independiente (memoria
# dinamica gestionada por el heap de Python)
# Retorna lista de listas: triangulo[i][j]
# ─────────────────────────────────────────────
def construir_pascal(n):
    triangulo = []                          # lista de referencias dinamicas

    for i in range(n + 1):
        fila = [0] * (i + 1)               # nueva lista de tamanio i+1
        fila[0] = 1
        fila[i] = 1
        for j in range(1, i):
            fila[j] = triangulo[i-1][j-1] + triangulo[i-1][j]
        triangulo.append(fila)

    return triangulo


# ─────────────────────────────────────────────
# Parte a) Construye la cadena del polinomio
# Ej: f(x) = (x+1)^4 = x^4 + 4x^3 + 6x^2 + 4x + 1
# ─────────────────────────────────────────────
def polinomio_str(coefs, n):
    partes = []
    for i, c in enumerate(coefs):
        exp = n - i
        if c == 0:
            continue
        if exp == 0:
            partes.append(str(c))
        elif exp == 1:
            partes.append("x" if c == 1 else f"{c}x")
        else:
            partes.append(f"x^{exp}" if c == 1 else f"{c}x^{exp}")

    expresion = " + ".join(partes) if partes else "0"
    return f"f(x) = (x+1)^{n} = {expresion}"


# ─────────────────────────────────────────────
# Parte b) Evalua f(x) paso a paso
# Muestra cada termino y la suma total
# ─────────────────────────────────────────────
def evaluar_paso_a_paso(coefs, n, x, dest):
    dest.write(f"\nEvaluacion paso a paso para x = {x}:\n")
    dest.write(f"{'Termino':<32}  {'x^exp':<15}  {'Valor del termino'}\n")
    dest.write(f"{'─'*32}  {'─'*15}  {'─'*17}\n")

    total = 0.0
    for i, c in enumerate(coefs):
        exp   = n - i
        xpow  = x ** exp
        valor = c * xpow
        total += valor

        if exp == 0:
            termino = str(c)
        elif exp == 1:
            termino = f"{c} * x"
        else:
            termino = f"{c} * x^{exp}"

        dest.write(f"  {termino:<30}  x^{exp:<13}  {valor:.6g}\n")

    dest.write("─" * 66 + "\n")
    dest.write(f"Resultado f({x}) = {total:.6g}\n\n")
    return total


# ─────────────────────────────────────────────
# Muestra el triangulo de Pascal completo
# ─────────────────────────────────────────────
def mostrar_triangulo(triangulo, n, dest):
    dest.write(f"\nTriangulo de Pascal (n=0..{n}):\n")
    for i, fila in enumerate(triangulo):
        nums = "".join(f"{v:>7}" for v in fila)
        dest.write(f"  (n={i:>2}): {nums}\n")
    dest.write("\n")


# ─────────────────────────────────────────────
# Benchmark: construye pascal para n=100
# Mide tiempo con time.perf_counter()
# (mayor precision disponible en Python)
# ─────────────────────────────────────────────
def benchmark_n100():
    inicio = time.perf_counter()

    triangulo = construir_pascal(100)
    # forzar uso para evitar optimizacion
    _ = triangulo[100][50]

    fin = time.perf_counter()
    return (fin - inicio) * 1000.0   # milisegundos


# ═══════════════════════════════════════════
def main():
    print("=== Problema 1: Polinomio (x+1)^n [Python] ===\n")

    # ── Entrada del usuario ──
    try:
        n = int(input("Ingrese el grado n (entero no negativo): "))
        if n < 0:
            raise ValueError("n debe ser no negativo")
        x = float(input("Ingrese el valor de x para evaluar f(x): "))
    except ValueError as e:
        print(f"Entrada invalida: {e}")
        return

    # ── Construir triangulo (listas dinamicas en heap) ──
    triangulo = construir_pascal(n)
    coefs     = triangulo[n]

    # ── Salida en consola (usando sys.stdout como dest) ──
    import sys
    mostrar_triangulo(triangulo, n, sys.stdout)
    print(polinomio_str(coefs, n))
    evaluar_paso_a_paso(coefs, n, x, sys.stdout)

    # ── Benchmark n=100 ──
    print("Ejecutando benchmark para n=100...")
    tiempo_py = benchmark_n100()
    print(f"Tiempo Python (n=100): {tiempo_py:.6f} ms\n")

    # ── Guardar resultado en archivo TXT ──
    nombre_archivo = "resultado_python.txt"
    try:
        with open(nombre_archivo, "w", encoding="utf-8") as f:
            f.write("=== RESULTADO PROBLEMA 1 - LENGUAJE PYTHON ===\n\n")
            mostrar_triangulo(triangulo, n, f)
            f.write(polinomio_str(coefs, n) + "\n")
            evaluar_paso_a_paso(coefs, n, x, f)
            f.write("=== BENCHMARK n=100 ===\n")
            f.write(f"Tiempo de ejecucion (Python): {tiempo_py:.6f} ms\n")
            f.write("Nota: comparar con resultado_c.txt para ver diferencias.\n")
        print(f"Resultados guardados en: {nombre_archivo}")
    except IOError as e:
        print(f"Error al guardar archivo: {e}")


if __name__ == "__main__":
    main()
