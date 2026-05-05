# Problema 2 — Validador de Notación FEN

## Descripción

Dado una cadena `C`, el programa valida si está escrita en **notación FEN** (Forsyth-Edwards Notation), que es el estándar para describir posiciones en ajedrez.

La cadena se carga en **memoria dinámica** (`new`/`delete` en C++) antes de ser analizada.

---

## ¿Qué es la notación FEN?

Una cadena FEN describe el estado completo de una partida de ajedrez en una sola línea con **6 campos separados por espacios**:

```
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
  [Campo 1]                                  [2][3 ][4][5][6]
```

| # | Campo | Ejemplo | Descripción |
|---|-------|---------|-------------|
| 1 | Tablero | `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR` | 8 filas separadas por `/` |
| 2 | Turno | `w` o `b` | Blancas (`w`) o Negras (`b`) |
| 3 | Enroque | `KQkq` | Disponibilidad de enroque |
| 4 | Captura al paso | `e3` o `-` | Casilla de captura al paso |
| 5 | Medios movimientos | `0` | Movimientos desde último peón o captura |
| 6 | Número de jugada | `1` | Turno completo actual |

---

## Reglas de validación implementadas

### Campo 1 — Tablero
- Exactamente **8 filas** separadas por `/`
- Cada fila suma exactamente **8 columnas**
- Piezas válidas: `r n b q k p` (negras) y `R N B Q K P` (blancas)
- Números `1`–`8` representan casillas vacías consecutivas
- Exactamente **1 rey blanco `K`** y **1 rey negro `k`**

### Campo 2 — Turno
- Solo `w` (blancas) o `b` (negras)

### Campo 3 — Enroque
- `-` o combinación de `K`, `Q`, `k`, `q` sin repetición

### Campo 4 — Captura al paso
- `-` o casilla válida: letra `a`–`h` + fila `3` o `6`

### Campo 5 — Medios movimientos
- Entero `>= 0`

### Campo 6 — Número de jugada
- Entero `>= 1`

---

## Estructura del repositorio

```
Problema2/
├── problema2.cpp     ← Solución en C++
├── install.sh        ← Script de instalación y compilación
└── README.md         ← Este archivo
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
g++ -O2 -o problema2 problema2.cpp

# Compilar (Windows MinGW/Dev-C++)
g++ -O2 -o problema2.exe problema2.cpp

# Ejecutar
./problema2
```

---

## Ejemplo de uso

```
FEN> rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1

  RESULTADO: [VALIDA] La cadena es una notacion FEN correcta.

FEN> rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1

  RESULTADO: [INVALIDA] La cadena NO es una notacion FEN valida.
  Campo fallido : Campo 2 (Turno)
  Razon         : Turno invalido 'x'. Solo se permite 'w' o 'b'
```

---

## Casos de prueba incluidos

| Cadena FEN | Esperado |
|---|---|
| `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1` | ✅ Válida |
| `r1bqkb1r/pppp1ppp/2n2n2/4p3/2B1P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 4 4` | ✅ Válida |
| `8/8/8/8/8/8/8/4K2k w - - 0 1` | ✅ Válida |
| Solo 7 filas en el tablero | ❌ Inválida |
| Fila que suma 9 columnas | ❌ Inválida |
| Turno con valor `x` | ❌ Inválida |
| Enroque con `K` repetida | ❌ Inválida |
| Captura al paso en fila 5 | ❌ Inválida |
| Medios movimientos negativos | ❌ Inválida |
| Número de jugada `0` | ❌ Inválida |

---

## Conceptos clave del código

### Memoria dinámica en C++

La cadena FEN se carga en memoria dinámica con `new` y se libera con `delete[]`:

```cpp
char *fenDinamico = new char[fen.size() + 1];
strcpy(fenDinamico, fen.c_str());
// ... procesamiento ...
delete[] fenDinamico;   // liberación obligatoria
```

### Estructura de resultado

```cpp
struct ResultadoValidacion {
    bool   valido;    // true si el FEN es correcto
    string campo;     // nombre del campo que falló
    string mensaje;   // descripción del error
};
```

---

## Requisitos del sistema

| Herramienta | Versión mínima | Instalación              |
|-------------|----------------|--------------------------|
| G++         | 9+             | `sudo apt install g++`   |

> No requiere librerías externas. Usa únicamente la librería estándar de C++ (STL).
