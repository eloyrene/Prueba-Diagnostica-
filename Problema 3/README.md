# Problema 3 — Traductor de Palabras Reservadas de C al Español


## Descripción

El programa carga un archivo con código fuente escrito en **lenguaje C** en **memoria dinámica** (`new`/`delete`), recorre su contenido carácter a carácter, detecta todas las **palabras reservadas del lenguaje C** y las traduce a su **equivalente en español**.

---

## Estructura del repositorio

```
Problema3/
├── problema3.cpp          <- Solución en C++
├── install.sh             <- Script de instalación y compilación
└── README.md              <- Este archivo
```

---

## Cómo compilar y ejecutar

### Opción rápida (script automático)

```bash
chmod +x install.sh
./install.sh
```

### Manual — C++

```bash
# Compilar (Linux/Mac)
g++ -O2 -o problema3 problema3.cpp

# Compilar (Windows MinGW/Dev-C++)
g++ -O2 -o problema3.exe problema3.cpp

# Ejecutar con archivo propio
./problema3 mi_programa.c

# Ejecutar sin argumento (genera codigo_prueba.c automaticamente)
./problema3
```

---

## Ejemplo de salida

```
[OK] Archivo cargado en memoria dinamica
     Tamanio: 1561 bytes

CODIGO ORIGINAL:
int factorial(int n) {
    if (n <= 0) return 1;
    ...

REPORTE DE PALABRAS RESERVADAS:
Palabra        Traduccion        Linea   Columna
--------------------------------------------------------------
int            entero            9       1
if             si                10      5
return         retornar          10      17
for            para              17      5
...
Total de ocurrencias: 43

CODIGO TRADUCIDO AL ESPANOL:
entero factorial(entero n) {
    si (n <= 0) retornar 1;
    ...
```

---

## Diccionario de traducción (32 palabras reservadas)

| Categoría | C | Español |
|---|---|---|
| **Tipos** | `int` | `entero` |
| | `float` | `flotante` |
| | `double` | `doble` |
| | `char` | `caracter` |
| | `void` | `vacio` |
| | `short` | `corto` |
| | `long` | `largo` |
| | `unsigned` | `sin_signo` |
| | `signed` | `con_signo` |
| **Control** | `if` | `si` |
| | `else` | `sino` |
| | `switch` | `segun` |
| | `case` | `caso` |
| | `default` | `defecto` |
| | `break` | `romper` |
| | `continue` | `continuar` |
| | `return` | `retornar` |
| | `goto` | `ir_a` |
| **Bucles** | `for` | `para` |
| | `while` | `mientras` |
| | `do` | `hacer` |
| **Modificadores** | `auto` | `automatico` |
| | `static` | `estatico` |
| | `extern` | `externo` |
| | `register` | `registro` |
| | `volatile` | `volatil` |
| | `const` | `constante` |
| **Estructuras** | `struct` | `estructura` |
| | `union` | `union_tipo` |
| | `enum` | `enumeracion` |
| | `typedef` | `definir_tipo` |
| **Operadores** | `sizeof` | `tamano_de` |

---

## Conceptos clave del código

### Memoria dinámica en C++

El archivo completo se carga en un bloque de memoria dinámica con `new` y se libera con `delete[]`:

```cpp
char *buffer = new char[tamano + 1];
archivo.read(buffer, tamano);
buffer[tamano] = '\0';
// ... procesamiento ...
delete[] buffer;   // liberacion obligatoria
```

### Analizador léxico manual

El programa recorre el buffer carácter a carácter con un índice entero, aplicando estas reglas en orden:

1. Si encuentra `//` → salta hasta fin de línea
2. Si encuentra `/*` → salta hasta `*/`
3. Si encuentra `"` → salta la cadena completa
4. Si encuentra `'` → salta el carácter literal
5. Si encuentra una letra o `_` → extrae el token y busca en el diccionario

Esto garantiza que las palabras reservadas dentro de comentarios o cadenas **no se detecten ni traduzcan**.

---

## Archivos de salida

| Archivo | Contenido |
|---|---|
| `codigo_prueba.c` | Programa C de ejemplo generado automáticamente |
| `resultado_traductor.txt` | Código original + reporte + código traducido |

---

## Requisitos del sistema

| Herramienta | Versión mínima | Instalación |
|---|---|---|
| G++ | 9+ | `sudo apt install g++` |

> No requiere librerías externas. Usa únicamente la STL de C++.
