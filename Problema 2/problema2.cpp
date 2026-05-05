/*
 * Problema 2 
 * Validador de notacion FEN (Forsyth-Edwards Notation)
 *
 * Compilar Windows (MinGW/Dev-C++): g++ -O2 -o problema2 problema2.cpp
 * Compilar Linux/Mac:               g++ -O2 -o problema2 problema2.cpp
 * Ejecutar: ./problema2  (Linux/Mac)  |  problema2.exe  (Windows)
 */

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <set>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>

using namespace std;

/* ═══════════════════════════════════════════════════════════
   ESTRUCTURA DE RESULTADO
   Guarda si la validacion paso y el mensaje de error
   ═══════════════════════════════════════════════════════════ */
struct ResultadoValidacion {
    bool valido;
    string campo;     /* nombre del campo que fallo */
    string mensaje;   /* descripcion del error      */

    ResultadoValidacion(bool v, const string &c = "", const string &m = "")
        : valido(v), campo(c), mensaje(m) {}
};

/* ═══════════════════════════════════════════════════════════
   UTILIDADES
   ═══════════════════════════════════════════════════════════ */

/* Divide una cadena por un delimitador y retorna vector de tokens */
vector<string> dividir(const string &s, char delim) {
    vector<string> tokens;
    stringstream ss(s);
    string token;
    while (getline(ss, token, delim)) {
        tokens.push_back(token);
    }
    return tokens;
}

/* Verifica si una cadena es un entero no negativo */
bool esEnteroNoNegativo(const string &s, int minVal = 0) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return atoi(s.c_str()) >= minVal;
}

/* ═══════════════════════════════════════════════════════════
   CAMPO 1: VALIDACION DEL TABLERO
   - Exactamente 8 filas separadas por '/'
   - Cada fila suma exactamente 8 columnas
   - Piezas validas: r n b q k p R N B Q K P
   - Exactamente 1 rey blanco K y 1 rey negro k
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarTablero(const string &tablero) {
    vector<string> filas = dividir(tablero, '/');

    /* Verificar 8 filas */
    if (filas.size() != 8) {
        return ResultadoValidacion(false, "Campo 1 (Tablero)",
            "Se esperaban 8 filas separadas por '/' pero se encontraron "
            + to_string(filas.size()));
    }

    string piezasValidas = "rnbqkpRNBQKP";
    int contadorK = 0;   /* rey blanco */
    int contadork = 0;   /* rey negro  */

    for (int i = 0; i < 8; i++) {
        int suma = 0;
        for (char c : filas[i]) {
            if (isdigit(c)) {
                int n = c - '0';
                if (n < 1 || n > 8) {
                    return ResultadoValidacion(false, "Campo 1 (Tablero)",
                        "Numero invalido '" + string(1, c) +
                        "' en fila " + to_string(i + 1) +
                        ". Solo se permiten digitos del 1 al 8");
                }
                suma += n;
            } else if (piezasValidas.find(c) != string::npos) {
                suma += 1;
                if (c == 'K') contadorK++;
                if (c == 'k') contadork++;
            } else {
                return ResultadoValidacion(false, "Campo 1 (Tablero)",
                    "Caracter invalido '" + string(1, c) +
                    "' en fila " + to_string(i + 1));
            }
        }
        /* Cada fila debe sumar exactamente 8 */
        if (suma != 8) {
            return ResultadoValidacion(false, "Campo 1 (Tablero)",
                "La fila " + to_string(i + 1) + " suma " +
                to_string(suma) + " columnas en lugar de 8");
        }
    }

    /* Verificar exactamente 1 rey de cada color */
    if (contadorK != 1) {
        return ResultadoValidacion(false, "Campo 1 (Tablero)",
            "Se encontraron " + to_string(contadorK) +
            " reyes blancos (K). Debe haber exactamente 1");
    }
    if (contadork != 1) {
        return ResultadoValidacion(false, "Campo 1 (Tablero)",
            "Se encontraron " + to_string(contadork) +
            " reyes negros (k). Debe haber exactamente 1");
    }

    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   CAMPO 2: TURNO ACTIVO
   - Solo 'w' (blancas) o 'b' (negras)
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarTurno(const string &turno) {
    if (turno != "w" && turno != "b") {
        return ResultadoValidacion(false, "Campo 2 (Turno)",
            "Turno invalido '" + turno +
            "'. Solo se permite 'w' (blancas) o 'b' (negras)");
    }
    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   CAMPO 3: DISPONIBILIDAD DE ENROQUE
   - '-' si ninguno puede enrocar
   - Combinacion de K, Q, k, q sin repeticion
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarEnroque(const string &enroque) {
    if (enroque == "-") return ResultadoValidacion(true);

    string validos = "KQkq";
    set<char> vistos;

    for (char c : enroque) {
        if (validos.find(c) == string::npos) {
            return ResultadoValidacion(false, "Campo 3 (Enroque)",
                "Caracter invalido '" + string(1, c) +
                "'. Solo se permiten K, Q, k, q o '-'");
        }
        if (vistos.count(c)) {
            return ResultadoValidacion(false, "Campo 3 (Enroque)",
                "Caracter '" + string(1, c) + "' repetido en el campo de enroque");
        }
        vistos.insert(c);
    }
    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   CAMPO 4: CAPTURA AL PASO (EN PASSANT)
   - '-' si no hay captura al paso disponible
   - Casilla valida: letra a-h + numero 3 o 6
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarEnPassant(const string &ep) {
    if (ep == "-") return ResultadoValidacion(true);

    if (ep.size() != 2) {
        return ResultadoValidacion(false, "Campo 4 (Captura al paso)",
            "La casilla '" + ep + "' no tiene el formato correcto (ej: e3 o e6)");
    }

    char col = ep[0];
    char fil = ep[1];

    if (col < 'a' || col > 'h') {
        return ResultadoValidacion(false, "Campo 4 (Captura al paso)",
            "Columna invalida '" + string(1, col) +
            "'. Debe ser una letra entre 'a' y 'h'");
    }
    if (fil != '3' && fil != '6') {
        return ResultadoValidacion(false, "Campo 4 (Captura al paso)",
            "Fila invalida '" + string(1, fil) +
            "'. Solo puede ser '3' (blancas) o '6' (negras)");
    }

    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   CAMPO 5: CONTADOR DE MEDIOS MOVIMIENTOS (HALFMOVE CLOCK)
   - Entero >= 0
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarMediosMov(const string &hm) {
    if (!esEnteroNoNegativo(hm, 0)) {
        return ResultadoValidacion(false, "Campo 5 (Medios movimientos)",
            "'" + hm + "' no es un entero valido. Debe ser un numero >= 0");
    }
    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   CAMPO 6: NUMERO DE JUGADA COMPLETA (FULLMOVE NUMBER)
   - Entero >= 1
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarNumJugada(const string &fm) {
    if (!esEnteroNoNegativo(fm, 1)) {
        return ResultadoValidacion(false, "Campo 6 (Numero de jugada)",
            "'" + fm + "' no es un entero valido. Debe ser un numero >= 1");
    }
    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   VALIDADOR PRINCIPAL FEN
   Orquesta la validacion de los 6 campos
   La cadena se carga en memoria dinamica con new/delete
   ═══════════════════════════════════════════════════════════ */
ResultadoValidacion validarFEN(const string &fen) {

    /* ── Cargar la cadena en memoria dinamica ── */
    char *fenDinamico = new char[fen.size() + 1];
    strcpy(fenDinamico, fen.c_str());
    string fenCopia(fenDinamico);
    delete[] fenDinamico;   /* liberar memoria dinamica */

    /* ── Separar los 6 campos por espacio ── */
    vector<string> campos = dividir(fenCopia, ' ');

    if (campos.size() != 6) {
        return ResultadoValidacion(false, "Estructura FEN",
            "Se esperaban 6 campos separados por espacio pero se encontraron "
            + to_string(campos.size()));
    }

    /* ── Validar cada campo en orden ── */
    ResultadoValidacion r(true);

    r = validarTablero(campos[0]);   if (!r.valido) return r;
    r = validarTurno(campos[1]);     if (!r.valido) return r;
    r = validarEnroque(campos[2]);   if (!r.valido) return r;
    r = validarEnPassant(campos[3]); if (!r.valido) return r;
    r = validarMediosMov(campos[4]); if (!r.valido) return r;
    r = validarNumJugada(campos[5]); if (!r.valido) return r;

    return ResultadoValidacion(true);
}

/* ═══════════════════════════════════════════════════════════
   MOSTRAR RESULTADO EN PANTALLA Y ARCHIVO
   ═══════════════════════════════════════════════════════════ */
void mostrarResultado(const string &fen, const ResultadoValidacion &res,
                      ostream &out) {
    out << "\n";
    out << "Cadena FEN analizada:\n";
    out << "  \"" << fen << "\"\n\n";

    if (res.valido) {
        out << "  RESULTADO: [VALIDA] La cadena es una notacion FEN correcta.\n";
    } else {
        out << "  RESULTADO: [INVALIDA] La cadena NO es una notacion FEN valida.\n";
        out << "  Campo fallido : " << res.campo   << "\n";
        out << "  Razon         : " << res.mensaje << "\n";
    }
    out << string(66, '-') << "\n";
}

/* ═══════════════════════════════════════════════════════════
   CASOS DE PRUEBA PREDEFINIDOS
   ═══════════════════════════════════════════════════════════ */
vector<pair<string, string>> casosDePrueba() {
    return {
        /* cadena FEN ,  descripcion */
        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
         "Posicion inicial estandar"},

        {"r1bqkb1r/pppp1ppp/2n2n2/4p3/2B1P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 4 4",
         "Apertura italiana"},

        {"8/8/8/8/8/8/8/4K2k w - - 0 1",
         "Rey contra Rey (final)"},

        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
         "Valida - posicion inicial"},

        /* ── Casos invalidos ── */
        {"rnbqkbnr/pppppppp/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
         "Invalida - solo 7 filas"},

        {"rnbqkbnr/ppppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
         "Invalida - fila 2 suma 9"},

        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1",
         "Invalida - turno 'x'"},

        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KKkq - 0 1",
         "Invalida - enroque con K repetida"},

        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq e5 0 1",
         "Invalida - captura al paso en fila 5"},

        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - -1 1",
         "Invalida - medios movimientos negativos"},

        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 0",
         "Invalida - numero de jugada 0"},
    };
}

/* ═══════════════════════════════════════════════════════════
   MAIN
   ═══════════════════════════════════════════════════════════ */
int main() {
    cout << "=================================================\n";
    cout << "  Problema 2: Validador de Notacion FEN [C++]   \n";
    cout << "=================================================\n";

    /* ── Abrir archivo de resultados ── */
    ofstream archivo("resultado_fen.txt");
    if (!archivo.is_open()) {
        cerr << "[ERROR] No se pudo crear resultado_fen.txt\n";
    } else {
        archivo << "=================================================\n";
        archivo << "  Validador FEN - UNEG Lenguajes y Compiladores  \n";
        archivo << "=================================================\n";
    }

    /* ══════════════════════════════════
       MODO 1: Ejecutar casos de prueba
       ══════════════════════════════════ */
    cout << "\n--- CASOS DE PRUEBA PREDEFINIDOS ---\n";
    if (archivo.is_open())
        archivo << "\n--- CASOS DE PRUEBA PREDEFINIDOS ---\n";

    auto casos = casosDePrueba();
    int validas = 0, invalidas = 0;

    for (auto &par : casos) {
        const string &fen  = par.first;
        const string &desc = par.second;

        cout << "\n[" << desc << "]\n";
        if (archivo.is_open()) archivo << "\n[" << desc << "]\n";

        ResultadoValidacion res = validarFEN(fen);
        mostrarResultado(fen, res, cout);
        if (archivo.is_open()) mostrarResultado(fen, res, archivo);

        if (res.valido) validas++; else invalidas++;
    }

    cout << "\nResumen: " << validas << " validas, "
         << invalidas << " invalidas de "
         << casos.size() << " casos.\n";

    /* ══════════════════════════════════
       MODO 2: Validacion interactiva
       ══════════════════════════════════ */
    cout << "\n=================================================\n";
    cout << "  Ingresa tu propia cadena FEN para validar     \n";
    cout << "  (escribe 'salir' para terminar)               \n";
    cout << "=================================================\n";

    if (archivo.is_open()) {
        archivo << "\n--- VALIDACIONES INTERACTIVAS ---\n";
    }

    string linea;
    while (true) {
        cout << "\nFEN> ";
        getline(cin, linea);

        if (linea == "salir" || linea == "exit" || linea == "q") break;
        if (linea.empty()) continue;

        ResultadoValidacion res = validarFEN(linea);
        mostrarResultado(linea, res, cout);
        if (archivo.is_open()) mostrarResultado(linea, res, archivo);
    }

    if (archivo.is_open()) {
        archivo.close();
        cout << "\nResultados guardados en: resultado_fen.txt\n";
    }

    cout << "Fin del programa.\n";
    return 0;
}
