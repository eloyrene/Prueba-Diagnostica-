# Problema 1 — Polinomio (x+1)ⁿ con Triángulo de Pascal

## Descripción

Dado un entero no negativo `n`:

- **a)** Genera los coeficientes del polinomio `(x+1)ⁿ` usando el **Triángulo de Pascal** con **memoria dinámica**.
- **b)** Evalúa `f(x) = (x+1)ⁿ` paso a paso para un `x` dado, mostrando cada término del polinomio.
- Mide el **tiempo de ejecución** para `n=100` en ambos lenguajes y guarda resultados en `.txt`.

---

## Cómo compilar y ejecutar

### Opción rápida (script automático)

```bash
chmod +x install.sh
./install.sh
```

### Manual — C

```bash
# Compilar (Linux/Mac)
gcc -O2 -o problema1_c problema1.c -lm

# Compilar (Windows MinGW/Dev-C++)
gcc -O2 -o problema1_c.exe problema1.c -lm

# Ejecutar
./problema1_c
```

### Manual — Python 3

```bash
# No requiere instalación de librerías externas
# Solo necesita Python 3 instalado

python3 problema1.py   # Linux / Mac
python  problema1.py   # Windows
```

---

## Ejemplo de uso

```
Ingrese el grado n: 4
Ingrese el valor de x: 2

Triangulo de Pascal (n=0..4):
  (n= 0):      1
  (n= 1):      1     1
  (n= 2):      1     2     1
  (n= 3):      1     3     3     1
  (n= 4):      1     4     6     4     1

f(x) = (x+1)^4 = x^4 + 4x^3 + 6x^2 + 4x + 1

Evaluacion paso a paso para x = 2:
  1 * x^4  =  16
  4 * x^3  =  32
  6 * x^2  =  24
  4 * x    =   8
  1        =   1
─────────────────
  Resultado f(2) = 81     ← verifica: (2+1)^4 = 3^4 = 81 ✓
```

---

## Archivos de salida

| Archivo                | Contenido                                           |
|------------------------|-----------------------------------------------------|
| `resultado_c.txt`      | Triángulo, polinomio, evaluación + tiempo de C      |
| `resultado_python.txt` | Triángulo, polinomio, evaluación + tiempo de Python |

---

## Conceptos clave

### Triángulo de Pascal con memoria dinámica

En **C** se usa `malloc` / `calloc` para alojar cada fila individualmente:

```c
filas[i] = (long long*) calloc(i + 1, sizeof(long long));
// ... uso ...
free(filas[i]);  // liberación manual obligatoria
```

En **Python** cada fila es una lista nueva creada en el heap:

```python
fila = [0] * (i + 1)    # lista dinámica en el heap
triangulo.append(fila)   # Python gestiona la memoria automáticamente
```

La regla de construcción es la misma en ambos:

```
C[i][j] = C[i-1][j-1] + C[i-1][j]     (elementos interiores)
C[i][0] = C[i][i] = 1                  (bordes siempre 1)
```

### Evaluación del polinomio

Los coeficientes de la fila `n` son `C₀, C₁, ..., Cₙ`. El polinomio se evalúa como:

```
f(x) = C₀·xⁿ + C₁·xⁿ⁻¹ + ... + Cₙ₋₁·x + Cₙ
```

### Medición de tiempo

| Lenguaje | Función usada                                | Precisión    |
|----------|----------------------------------------------|--------------|
| C        | `QueryPerformanceCounter` (Windows)          | Nanosegundos |
| C        | `clock_gettime(CLOCK_MONOTONIC)` (Linux/Mac) | Nanosegundos |
| Python   | `time.perf_counter()`                        | Nanosegundos |

---

## Requisitos del sistema

| Herramienta | Versión mínima | Instalación                    |
|-------------|----------------|--------------------------------|
| GCC         | 9+             | `sudo apt install gcc`         |
| Python      | 3.6+           | `sudo apt install python3`     |

> Python no requiere librerías externas. Usa únicamente módulos estándar: `math`, `time`, `sys`.
