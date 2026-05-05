/*
 * Problema 1 
 * Polinomio (x+1)^n usando Triangulo de Pascal con memoria dinamica
 *

 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

/* ─────────────────────────────────────────────
   Medicion de tiempo portable: Windows y Linux
   Devuelve tiempo en milisegundos (double)
   ───────────────────────────────────────────── */
#ifdef _WIN32
  #include <windows.h>
  double obtener_tiempo_ms(void) {
      LARGE_INTEGER freq, cnt;
      QueryPerformanceFrequency(&freq);
      QueryPerformanceCounter(&cnt);
      return (double)cnt.QuadPart / (double)freq.QuadPart * 1000.0;
  }
#else
  /* Linux / macOS */
  double obtener_tiempo_ms(void) {
      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
  }
#endif

/* ─────────────────────────────────────────────
   Estructura para el triangulo de Pascal
   Cada fila es un arreglo dinamico de long long
   ───────────────────────────────────────────── */
typedef struct {
    long long **filas;  /* puntero a cada fila               */
    int n;              /* grado maximo almacenado            */
} Pascal;

/* Construye el triangulo hasta la fila n usando memoria dinamica */
Pascal* construir_pascal(int n) {
    Pascal *p = (Pascal*) malloc(sizeof(Pascal));
    if (!p) { fprintf(stderr, "Error: malloc Pascal\n"); exit(1); }

    p->n = n;
    /* Reservar n+1 punteros de fila */
    p->filas = (long long**) malloc((n + 1) * sizeof(long long*));
    if (!p->filas) { fprintf(stderr, "Error: malloc filas\n"); exit(1); }

    for (int i = 0; i <= n; i++) {
        /* Fila i tiene i+1 elementos */
        p->filas[i] = (long long*) calloc(i + 1, sizeof(long long));
        if (!p->filas[i]) { fprintf(stderr, "Error: calloc fila %d\n", i); exit(1); }

        p->filas[i][0] = 1;           /* primer elemento siempre 1 */
        p->filas[i][i] = 1;           /* ultimo  elemento siempre 1 */

        /* Elementos intermedios: suma de la fila anterior */
        for (int j = 1; j < i; j++) {
            p->filas[i][j] = p->filas[i-1][j-1] + p->filas[i-1][j];
        }
    }
    return p;
}

/* Libera toda la memoria del triangulo */
void liberar_pascal(Pascal *p) {
    for (int i = 0; i <= p->n; i++) {
        free(p->filas[i]);
    }
    free(p->filas);
    free(p);
}

/* ─────────────────────────────────────────────
   Muestra el polinomio como cadena de texto
   Ej: x^4 + 4x^3 + 6x^2 + 4x + 1
   ───────────────────────────────────────────── */
void mostrar_polinomio(long long *coefs, int n, FILE *dest) {
    fprintf(dest, "f(x) = (x+1)^%d = ", n);
    int primero = 1;
    for (int i = 0; i <= n; i++) {
        int exp = n - i;
        long long c = coefs[i];
        if (c == 0) continue;

        if (!primero) fprintf(dest, " + ");
        primero = 0;

        if (exp == 0) {
            fprintf(dest, "%lld", c);
        } else if (exp == 1) {
            if (c == 1) fprintf(dest, "x");
            else        fprintf(dest, "%lldx", c);
        } else {
            if (c == 1) fprintf(dest, "x^%d", exp);
            else        fprintf(dest, "%lldx^%d", c, exp);
        }
    }
    fprintf(dest, "\n");
}

/* ─────────────────────────────────────────────
   Parte b): Evalua f(x) paso a paso
   Muestra cada termino y la suma final
   ───────────────────────────────────────────── */
double evaluar_paso_a_paso(long long *coefs, int n, double x, FILE *dest) {
    fprintf(dest, "\nEvaluacion paso a paso para x = %.4g:\n", x);
    fprintf(dest, "%-30s  %-15s  %s\n", "Termino", "x^exp", "Valor del termino");
    fprintf(dest, "%-30s  %-15s  %s\n",
            "------------------------------", "---------------", "-----------------");

    double total = 0.0;
    for (int i = 0; i <= n; i++) {
        int    exp   = n - i;
        double xpow  = pow(x, exp);
        double valor = (double)coefs[i] * xpow;
        total += valor;

        char termino[64];
        if (exp == 0)      snprintf(termino, sizeof(termino), "%lld", coefs[i]);
        else if (exp == 1) snprintf(termino, sizeof(termino), "%lld * x", coefs[i]);
        else               snprintf(termino, sizeof(termino), "%lld * x^%d", coefs[i], exp);

        fprintf(dest, "%-30s  x^%-13d  %.6g\n", termino, exp, valor);
    }
    fprintf(dest, "%s\n", "--------------------------------------------------------------");
    fprintf(dest, "Resultado f(%.4g) = %.6g\n\n", x, total);
    return total;
}

/* ─────────────────────────────────────────────
   Muestra el triangulo de Pascal hasta fila n
   ───────────────────────────────────────────── */
void mostrar_triangulo(Pascal *p, int n, FILE *dest) {
    fprintf(dest, "\nTriangulo de Pascal (n=0..%d):\n", n);
    for (int i = 0; i <= n; i++) {
        fprintf(dest, "  (n=%2d): ", i);
        for (int j = 0; j <= i; j++) {
            fprintf(dest, "%6lld", p->filas[i][j]);
        }
        fprintf(dest, "\n");
    }
    fprintf(dest, "\n");
}

/* ─────────────────────────────────────────────
   Benchmark: construye pascal para n=100
   Usa obtener_tiempo_ms() portable
   Windows: QueryPerformanceCounter
   Linux/Mac: clock_gettime MONOTONIC
   ───────────────────────────────────────────── */
double benchmark_n100(void) {
    double inicio = obtener_tiempo_ms();

    Pascal *p = construir_pascal(100);
    volatile long long dummy = p->filas[100][50];
    (void)dummy;
    liberar_pascal(p);

    return obtener_tiempo_ms() - inicio;  /* milisegundos */
}

/* ═══════════════════════════════════════════ */
int main(void) {
    /* ── Entrada interactiva ── */
    int    n;
    double x;

    printf("=== Problema 1: Polinomio (x+1)^n ===\n\n");
    printf("Ingrese el grado n (entero no negativo): ");
    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Entrada invalida.\n"); return 1;
    }
    printf("Ingrese el valor de x para evaluar f(x): ");
    if (scanf("%lf", &x) != 1) {
        fprintf(stderr, "Entrada invalida.\n"); return 1;
    }

    /* ── Construir triangulo ── */
    Pascal *p = construir_pascal(n);
    long long *coefs = p->filas[n];   /* fila n = coeficientes de (x+1)^n */

    /* ── Salida en consola ── */
    printf("\n");
    mostrar_triangulo(p, n, stdout);
    mostrar_polinomio(coefs, n, stdout);
    evaluar_paso_a_paso(coefs, n, x, stdout);

    /* ── Benchmark n=100 ── */
    printf("Ejecutando benchmark para n=100...\n");
    double tiempoC = benchmark_n100();
    printf("Tiempo C (n=100): %.6f ms\n\n", tiempoC);

    /* ── Guardar resultado en archivo TXT ── */
    FILE *f = fopen("resultado_c.txt", "w");
    if (!f) { fprintf(stderr, "No se pudo abrir resultado_c.txt\n"); }
    else {
        fprintf(f, "=== RESULTADO PROBLEMA 1 - LENGUAJE C ===\n\n");
        mostrar_triangulo(p, n, f);
        mostrar_polinomio(coefs, n, f);
        evaluar_paso_a_paso(coefs, n, x, f);
        fprintf(f, "=== BENCHMARK n=100 ===\n");
        fprintf(f, "Tiempo de ejecucion (C): %.6f ms\n", tiempoC);
        fprintf(f, "Nota: Python ejecutara el mismo calculo; comparar resultado_python.txt\n");
        fclose(f);
        printf("Resultados guardados en: resultado_c.txt\n");
    }

    liberar_pascal(p);
    return 0;
}
