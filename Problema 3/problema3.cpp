/*
 * Problema 3 
 * Carga un programa en C en memoria dinamica, detecta palabras
 * reservadas y las traduce a su equivalente en espanol.
 *
 * Compilar Windows (MinGW/Dev-C++): g++ -O2 -o problema3 problema3.cpp
 * Compilar Linux/Mac:               g++ -O2 -o problema3 problema3.cpp
 * Ejecutar sin argumento: ./problema3            (usa codigo_prueba.c)
 * Ejecutar con archivo  : ./problema3 archivo.c
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cctype>
#include <cstring>
#include <cstdlib>
#include <iomanip>

using namespace std;

/* -----------------------------------------------------------
   ESTRUCTURA: Ocurrencia de una palabra reservada
   ----------------------------------------------------------- */
struct Ocurrencia {
    string palabra;      /* palabra reservada encontrada  */
    string traduccion;   /* su equivalente en espanol     */
    int    linea;        /* numero de linea en el archivo */
    int    columna;      /* posicion en la linea          */
};

/* -----------------------------------------------------------
   DICCIONARIO: Palabras reservadas de C -> Espanol
   32 palabras reservadas del estandar C99/C11
   ----------------------------------------------------------- */
map<string, string> crearDiccionario() {
    map<string, string> dic;

    /* Tipos de datos */
    dic["int"]      = "entero";
    dic["float"]    = "flotante";
    dic["double"]   = "doble";
    dic["char"]     = "caracter";
    dic["void"]     = "vacio";
    dic["short"]    = "corto";
    dic["long"]     = "largo";
    dic["unsigned"] = "sin_signo";
    dic["signed"]   = "con_signo";

    /* Control de flujo */
    dic["if"]       = "si";
    dic["else"]     = "sino";
    dic["switch"]   = "segun";
    dic["case"]     = "caso";
    dic["default"]  = "defecto";
    dic["break"]    = "romper";
    dic["continue"] = "continuar";
    dic["return"]   = "retornar";
    dic["goto"]     = "ir_a";

    /* Bucles */
    dic["for"]      = "para";
    dic["while"]    = "mientras";
    dic["do"]       = "hacer";

    /* Modificadores de almacenamiento */
    dic["auto"]     = "automatico";
    dic["static"]   = "estatico";
    dic["extern"]   = "externo";
    dic["register"] = "registro";
    dic["volatile"] = "volatil";
    dic["const"]    = "constante";

    /* Estructuras y tipos */
    dic["struct"]   = "estructura";
    dic["union"]    = "union_tipo";
    dic["enum"]     = "enumeracion";
    dic["typedef"]  = "definir_tipo";

    /* Operadores de tipo */
    dic["sizeof"]   = "tamano_de";

    return dic;
}

/* -----------------------------------------------------------
   CARGAR ARCHIVO EN MEMORIA DINAMICA
   Lee todo el contenido y lo guarda en un char*
   El llamador debe liberar con delete[]
   ----------------------------------------------------------- */
char* cargarArchivo(const string &ruta, long &tamano) {
    ifstream archivo(ruta, ios::binary | ios::ate);
    if (!archivo.is_open()) {
        cerr << "[ERROR] No se pudo abrir: " << ruta << "\n";
        return NULL;
    }

    tamano = (long)archivo.tellg();
    archivo.seekg(0, ios::beg);

    /* Reservar memoria dinamica para todo el contenido */
    char *buffer = new char[tamano + 1];
    archivo.read(buffer, tamano);
    buffer[tamano] = '\0';
    archivo.close();

    return buffer;
}

/* -----------------------------------------------------------
   VERIFICAR SI UN CARACTER ES PARTE DE UN IDENTIFICADOR
   ----------------------------------------------------------- */
bool esParteIdentificador(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

/* -----------------------------------------------------------
   ANALIZAR CODIGO: detectar palabras reservadas con posicion
   Ignora contenido en comentarios // y / * * /
   Ignora contenido en cadenas "" y caracteres ''
   ----------------------------------------------------------- */
vector<Ocurrencia> analizarCodigo(const char *codigo,
                                   const map<string, string> &dic) {
    vector<Ocurrencia> ocurrencias;
    int i      = 0;
    int linea  = 1;
    int colIni = 0;

    while (codigo[i] != '\0') {

        /* Saltar comentario de linea // */
        if (codigo[i] == '/' && codigo[i+1] == '/') {
            while (codigo[i] != '\0' && codigo[i] != '\n') i++;
            continue;
        }

        /* Saltar comentario de bloque */
        if (codigo[i] == '/' && codigo[i+1] == '*') {
            i += 2;
            while (codigo[i] != '\0') {
                if (codigo[i] == '\n') { linea++; colIni = i + 1; }
                if (codigo[i] == '*' && codigo[i+1] == '/') { i += 2; break; }
                i++;
            }
            continue;
        }

        /* Saltar cadenas de texto entre comillas dobles */
        if (codigo[i] == '"') {
            i++;
            while (codigo[i] != '\0' && codigo[i] != '"') {
                if (codigo[i] == '\\') i++;
                if (codigo[i] == '\n') { linea++; colIni = i + 1; }
                i++;
            }
            if (codigo[i] == '"') i++;
            continue;
        }

        /* Saltar caracteres literales entre comillas simples */
        if (codigo[i] == '\'') {
            i++;
            while (codigo[i] != '\0' && codigo[i] != '\'') {
                if (codigo[i] == '\\') i++;
                i++;
            }
            if (codigo[i] == '\'') i++;
            continue;
        }

        /* Contar saltos de linea */
        if (codigo[i] == '\n') {
            linea++;
            colIni = i + 1;
            i++;
            continue;
        }

        /* Detectar identificador o palabra reservada */
        if (isalpha((unsigned char)codigo[i]) || codigo[i] == '_') {
            int inicio = i;
            while (codigo[i] != '\0' && esParteIdentificador(codigo[i])) {
                i++;
            }
            string token(codigo + inicio, i - inicio);

            map<string,string>::const_iterator it = dic.find(token);
            if (it != dic.end()) {
                Ocurrencia oc;
                oc.palabra    = token;
                oc.traduccion = it->second;
                oc.linea      = linea;
                oc.columna    = inicio - colIni + 1;
                ocurrencias.push_back(oc);
            }
            continue;
        }

        i++;
    }

    return ocurrencias;
}

/* -----------------------------------------------------------
   TRADUCIR CODIGO: reemplaza palabras reservadas por espanol
   ----------------------------------------------------------- */
string traducirCodigo(const char *codigo,
                       const map<string, string> &dic) {
    string resultado;
    int i = 0;

    while (codigo[i] != '\0') {

        /* Conservar comentarios de linea sin traducir */
        if (codigo[i] == '/' && codigo[i+1] == '/') {
            while (codigo[i] != '\0' && codigo[i] != '\n')
                resultado += codigo[i++];
            continue;
        }

        /* Conservar comentarios de bloque sin traducir */
        if (codigo[i] == '/' && codigo[i+1] == '*') {
            resultado += codigo[i++];
            resultado += codigo[i++];
            while (codigo[i] != '\0') {
                if (codigo[i] == '*' && codigo[i+1] == '/') {
                    resultado += codigo[i++];
                    resultado += codigo[i++];
                    break;
                }
                resultado += codigo[i++];
            }
            continue;
        }

        /* Conservar cadenas de texto sin traducir */
        if (codigo[i] == '"') {
            resultado += codigo[i++];
            while (codigo[i] != '\0' && codigo[i] != '"') {
                if (codigo[i] == '\\') resultado += codigo[i++];
                resultado += codigo[i++];
            }
            if (codigo[i] == '"') resultado += codigo[i++];
            continue;
        }

        /* Conservar caracteres literales sin traducir */
        if (codigo[i] == '\'') {
            resultado += codigo[i++];
            while (codigo[i] != '\0' && codigo[i] != '\'') {
                if (codigo[i] == '\\') resultado += codigo[i++];
                resultado += codigo[i++];
            }
            if (codigo[i] == '\'') resultado += codigo[i++];
            continue;
        }

        /* Detectar y traducir identificadores */
        if (isalpha((unsigned char)codigo[i]) || codigo[i] == '_') {
            int inicio = i;
            while (codigo[i] != '\0' && esParteIdentificador(codigo[i])) i++;
            string token(codigo + inicio, i - inicio);

            map<string,string>::const_iterator it = dic.find(token);
            resultado += (it != dic.end()) ? it->second : token;
            continue;
        }

        resultado += codigo[i++];
    }

    return resultado;
}

/* -----------------------------------------------------------
   MOSTRAR REPORTE DE OCURRENCIAS
   ----------------------------------------------------------- */
void mostrarReporte(const vector<Ocurrencia> &ocurrencias,
                    const map<string, string> &dic,
                    const string &nombreArchivo,
                    ostream &out) {

    out << "\nArchivo analizado: " << nombreArchivo << "\n";
    out << string(62, '=') << "\n";

    if (ocurrencias.empty()) {
        out << "  No se encontraron palabras reservadas.\n";
        return;
    }

    out << left
        << setw(14) << "Palabra"
        << setw(18) << "Traduccion"
        << setw(8)  << "Linea"
        << "Columna" << "\n";
    out << string(62, '-') << "\n";

    for (size_t j = 0; j < ocurrencias.size(); j++) {
        out << left
            << setw(14) << ocurrencias[j].palabra
            << setw(18) << ocurrencias[j].traduccion
            << setw(8)  << ocurrencias[j].linea
            << ocurrencias[j].columna << "\n";
    }

    /* Resumen de frecuencias */
    map<string, int> frecuencia;
    for (size_t j = 0; j < ocurrencias.size(); j++)
        frecuencia[ocurrencias[j].palabra]++;

    out << string(62, '=') << "\n";
    out << "\nFrecuencia de palabras reservadas encontradas:\n";
    out << string(40, '-') << "\n";

    for (map<string,int>::const_iterator it = frecuencia.begin();
         it != frecuencia.end(); ++it) {
        map<string,string>::const_iterator dt = dic.find(it->first);
        string trad = (dt != dic.end()) ? dt->second : "?";
        out << "  " << left << setw(14) << it->first
            << "-> " << setw(16) << trad
            << "(" << it->second << " vez/veces)\n";
    }
    out << "\nTotal de ocurrencias: " << ocurrencias.size() << "\n";
}

/* -----------------------------------------------------------
   CREAR ARCHIVO DE PRUEBA EN C
   ----------------------------------------------------------- */
void crearArchivoPrueba(const string &ruta) {
    ofstream f(ruta);
    f << "/*\n";
    f << " * Programa de prueba en C\n";
    f << " * para el Problema 3 - UNEG 2025-II\n";
    f << " */\n";
    f << "#include <stdio.h>\n";
    f << "#include <stdlib.h>\n\n";
    f << "/* Calcula el factorial de n de forma recursiva */\n";
    f << "int factorial(int n) {\n";
    f << "    if (n <= 0) return 1;\n";
    f << "    return n * factorial(n - 1);\n";
    f << "}\n\n";
    f << "/* Verifica si un numero es primo */\n";
    f << "int esPrimo(int n) {\n";
    f << "    if (n < 2) return 0;\n";
    f << "    for (int i = 2; i * i <= n; i++) {\n";
    f << "        if (n % i == 0) return 0;\n";
    f << "    }\n";
    f << "    return 1;\n";
    f << "}\n\n";
    f << "int main(void) {\n";
    f << "    int numero;\n";
    f << "    float resultado;\n\n";
    f << "    printf(\"Ingrese un numero: \");\n";
    f << "    scanf(\"%d\", &numero);\n\n";
    f << "    /* Calcular factorial */\n";
    f << "    long fact = factorial(numero);\n";
    f << "    printf(\"Factorial de %d = %ld\\n\", numero, fact);\n\n";
    f << "    /* Verificar si es primo */\n";
    f << "    if (esPrimo(numero)) {\n";
    f << "        printf(\"%d ES primo\\n\", numero);\n";
    f << "    } else {\n";
    f << "        printf(\"%d NO es primo\\n\", numero);\n";
    f << "    }\n\n";
    f << "    /* Tabla de factoriales */\n";
    f << "    for (int i = 0; i <= numero; i++) {\n";
    f << "        printf(\"  %d! = %ld\\n\", i, factorial(i));\n";
    f << "    }\n\n";
    f << "    /* Clasificacion del numero */\n";
    f << "    switch (numero % 3) {\n";
    f << "        case 0:\n";
    f << "            printf(\"Divisible entre 3\\n\");\n";
    f << "            break;\n";
    f << "        case 1:\n";
    f << "            printf(\"Residuo 1\\n\");\n";
    f << "            break;\n";
    f << "        default:\n";
    f << "            printf(\"Residuo 2\\n\");\n";
    f << "            break;\n";
    f << "    }\n\n";
    f << "    /* Suma con while */\n";
    f << "    int suma = 0;\n";
    f << "    int i = 1;\n";
    f << "    while (i <= numero) {\n";
    f << "        suma += i;\n";
    f << "        i++;\n";
    f << "    }\n\n";
    f << "    /* do-while y modificadores */\n";
    f << "    const int LIMITE = 100;\n";
    f << "    typedef unsigned int uint;\n";
    f << "    static int contador = 0;\n\n";
    f << "    do {\n";
    f << "        contador++;\n";
    f << "    } while (contador < 3);\n\n";
    f << "    return 0;\n";
    f << "}\n";
    f.close();
}

/* -----------------------------------------------------------
   MOSTRAR DICCIONARIO COMPLETO
   ----------------------------------------------------------- */
void mostrarDiccionario(const map<string, string> &dic) {
    cout << "\n";
    cout << string(62, '=') << "\n";
    cout << "  DICCIONARIO: Palabras Reservadas de C -> Espanol\n";
    cout << string(62, '=') << "\n";

    cout << left << setw(5)  << "N"
                 << setw(16) << "Palabra C"
                 << "Traduccion Espanol\n";
    cout << string(62, '-') << "\n";

    int n = 1;
    for (map<string,string>::const_iterator it = dic.begin();
         it != dic.end(); ++it, ++n) {
        cout << left << setw(5)  << n
                     << setw(16) << it->first
                     << it->second << "\n";
    }
    cout << string(62, '-') << "\n";
    cout << "Total: " << dic.size() << " palabras reservadas.\n";
    cout << string(62, '=') << "\n";
}

/* -----------------------------------------------------------
   MOSTRAR PALABRAS TRADUCIDAS Y SU FRECUENCIA
   ----------------------------------------------------------- */
void mostrarResumenTraduccion(const vector<Ocurrencia> &ocurrencias,
                               const map<string, string> &dic,
                               const string &nombreArchivo) {
    if (ocurrencias.empty()) {
        cout << "\n[!] No hay resultados. Cargue un archivo primero (opcion 1).\n";
        return;
    }

    cout << "\n";
    cout << string(62, '=') << "\n";
    cout << "  PALABRAS RESERVADAS ENCONTRADAS\n";
    cout << "  Archivo: " << nombreArchivo << "\n";
    cout << string(62, '=') << "\n";

    /* Tabla detallada por ocurrencia */
    cout << left << setw(14) << "Palabra"
                 << setw(18) << "Traduccion"
                 << setw(8)  << "Linea"
                 << "Columna\n";
    cout << string(62, '-') << "\n";

    for (size_t j = 0; j < ocurrencias.size(); j++) {
        cout << left << setw(14) << ocurrencias[j].palabra
                     << setw(18) << ocurrencias[j].traduccion
                     << setw(8)  << ocurrencias[j].linea
                     << ocurrencias[j].columna << "\n";
    }

    /* Tabla de frecuencias */
    map<string, int> frecuencia;
    for (size_t j = 0; j < ocurrencias.size(); j++)
        frecuencia[ocurrencias[j].palabra]++;

    cout << "\n";
    cout << string(62, '=') << "\n";
    cout << "  FRECUENCIA DE CADA PALABRA RESERVADA\n";
    cout << string(62, '=') << "\n";
    cout << left << setw(16) << "Palabra C"
                 << setw(18) << "Traduccion"
                 << "Cantidad\n";
    cout << string(62, '-') << "\n";

    for (map<string,int>::const_iterator it = frecuencia.begin();
         it != frecuencia.end(); ++it) {
        map<string,string>::const_iterator dt = dic.find(it->first);
        string trad = (dt != dic.end()) ? dt->second : "?";
        cout << left << setw(16) << it->first
                     << setw(18) << trad
                     << it->second << "\n";
    }

    cout << string(62, '-') << "\n";
    cout << "Palabras distintas encontradas : " << frecuencia.size() << "\n";
    cout << "Total de ocurrencias           : " << ocurrencias.size() << "\n";
    cout << string(62, '=') << "\n";
}

/* -----------------------------------------------------------
   CARGAR Y TRADUCIR ARCHIVO (opcion 1 del menu)
   ----------------------------------------------------------- */
void opcionCargarArchivo(map<string, string> &dic,
                          char* &codigoOriginal,
                          vector<Ocurrencia> &ocurrencias,
                          string &codigoTraducido,
                          string &archivoActual) {

    /* Liberar memoria previa si existe */
    if (codigoOriginal != NULL) {
        delete[] codigoOriginal;
        codigoOriginal = NULL;
        ocurrencias.clear();
        codigoTraducido.clear();
    }

    cout << "\n  Opciones:\n";
    cout << "  [1] Escribir la ruta del archivo .c\n";
    cout << "  [2] Usar el archivo de prueba generado automaticamente\n";
    cout << "  Seleccione: ";

    int sub;
    cin >> sub;
    cin.ignore();

    if (sub == 2) {
        archivoActual = "codigo_prueba.c";
        cout << "\n  Generando archivo de prueba '" << archivoActual << "'...\n";
        crearArchivoPrueba(archivoActual);
    } else {
        cout << "  Ingrese la ruta del archivo .c: ";
        getline(cin, archivoActual);
        if (archivoActual.empty()) {
            cout << "  [!] Ruta vacia. Operacion cancelada.\n";
            return;
        }
    }

    /* Cargar en memoria dinamica */
    long tamano = 0;
    codigoOriginal = cargarArchivo(archivoActual, tamano);
    if (!codigoOriginal) {
        archivoActual.clear();
        return;
    }

    cout << "\n  [OK] Archivo cargado en memoria dinamica\n";
    cout << "       Tamanio: " << tamano << " bytes\n";

    /* Analizar y traducir */
    ocurrencias     = analizarCodigo(codigoOriginal, dic);
    codigoTraducido = traducirCodigo(codigoOriginal, dic);

    cout << "  [OK] Analisis completado: "
         << ocurrencias.size() << " ocurrencias encontradas.\n";
    cout << "  [OK] Traduccion generada.\n";

    /* Guardar resultados en TXT automaticamente */
    ofstream salida("resultado_traductor.txt");
    if (salida.is_open()) {
        salida << "=================================================\n";
        salida << "  Problema 3 - Traductor de Palabras Reservadas \n";
        salida << "=================================================\n\n";
        salida << "CODIGO ORIGINAL:\n" << string(62,'=') << "\n";
        salida << codigoOriginal << "\n\n";
        salida << "REPORTE DE PALABRAS RESERVADAS:\n";
        mostrarReporte(ocurrencias, dic, archivoActual, salida);
        salida << "\n" << string(62,'=') << "\n";
        salida << "CODIGO TRADUCIDO AL ESPANOL:\n" << string(62,'=') << "\n";
        salida << codigoTraducido << "\n";
        salida.close();
        cout << "  [OK] Resultado guardado en: resultado_traductor.txt\n";
    }
}

/* -----------------------------------------------------------
   IMPRIMIR ENCABEZADO DEL MENU
   ----------------------------------------------------------- */
void imprimirMenu(const string &archivoActual) {
    cout << "\n";
    cout << string(62, '*') << "\n";
    cout << "*   PROBLEMA 3 - Traductor de Palabras Reservadas C       *\n";
    cout << string(62, '*') << "\n";

    if (archivoActual.empty())
        cout << "  Archivo cargado: [ninguno]\n";
    else
        cout << "  Archivo cargado: " << archivoActual << "\n";

    cout << string(62, '-') << "\n";
    cout << "  [1] Cargar archivo .c para traducir\n";
    cout << "  [2] Ver palabras traducidas y su frecuencia\n";
    cout << "  [3] Ver diccionario completo C -> Espanol\n";
    cout << "  [4] Salir\n";
    cout << string(62, '-') << "\n";
    cout << "  Seleccione una opcion: ";
}

/* -----------------------------------------------------------
   MAIN CON MENU
   ----------------------------------------------------------- */
int main() {

    map<string, string> dic   = crearDiccionario();
    char   *codigoOriginal    = NULL;
    vector<Ocurrencia> ocurrencias;
    string  codigoTraducido;
    string  archivoActual;
    int     opcion            = 0;

    do {
        imprimirMenu(archivoActual);
        cin >> opcion;
        cin.ignore();

        switch (opcion) {

            case 1:
                opcionCargarArchivo(dic, codigoOriginal,
                                    ocurrencias, codigoTraducido,
                                    archivoActual);
                break;

            case 2:
                mostrarResumenTraduccion(ocurrencias, dic, archivoActual);
                break;

            case 3:
                mostrarDiccionario(dic);
                break;

            case 4:
                cout << "\n  Liberando memoria y cerrando...\n";
                if (codigoOriginal != NULL) {
                    delete[] codigoOriginal;
                    codigoOriginal = NULL;
                }
                cout << "  Hasta luego.\n\n";
                break;

            default:
                cout << "\n  [!] Opcion invalida. Intente de nuevo.\n";
                break;
        }

        if (opcion != 4) {
            cout << "\n  Presione ENTER para continuar...";
            cin.ignore();
        }

    } while (opcion != 4);

    return 0;
}