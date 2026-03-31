/**
 * =====================================================================
 * Ejercicio 2: Coloracion de Grafos con k Colores (Backtracking)
 * =====================================================================
 * Descripcion del problema:
 *   Dado un grafo no dirigido G = (V, E) con n vertices y m aristas,
 *   y un entero k (numero de colores disponibles), determinar si existe
 *   una asignacion de colores a los vertices tal que ningun par de
 *   vertices adyacentes comparta el mismo color (k-coloracion valida).
 *
 *   - Los vertices se numeran de 0 a n-1.
 *   - Los colores se numeran de 1 a k.
 *   - La representacion del grafo es una matriz de adyacencia.
 *
 * Actividades cubiertas:
 *   1. Algoritmo de Backtracking (asigna colores con poda).
 *   2. Imprimir la PRIMERA coloracion valida encontrada.
 *   3. Contar e imprimir el TOTAL de k-coloraciones validas distintas.
 *   4. Fuerza Bruta (prueba las k^n combinaciones) y verificar conteo.
 *   5. Comparar tiempos de ejecucion en al menos 2 grafos distintos.
 *   6. Analizar complejidad temporal/espacial y efectividad de la poda.
 *
 * Complejidad Temporal:
 *   - Backtracking: O(k^n) peor caso, mejor en la practica por la poda.
 *   - Fuerza Bruta: O(k^n * m) exactamente (prueba todas las asignaciones).
 *
 * Complejidad Espacial:
 *   - O(n^2) para la matriz de adyacencia.
 *   - O(n)   para el arreglo de colores (pila de recursion profundidad n).
 *
 * =====================================================================
 * Autores: MONTOYA SERPA SEBASTIAN
 * Fecha:   2026-03-30
 * =====================================================================
 */

#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>

using namespace std;
using namespace chrono;

// =====================================================================
// Estructura del Grafo (matriz de adyacencia)
// =====================================================================
struct Grafo {
    int n;                        // numero de vertices
    vector<vector<int>> adj;      // matriz de adyacencia n x n

    Grafo(int n) : n(n), adj(n, vector<int>(n, 0)) {}

    void agregarArista(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }
};

// =====================================================================
// Variables globales para conteo
// =====================================================================
long long nodosExplorados_BT = 0;
long long coloracionesValidas_BT = 0;
bool primeraEncontrada_BT = false;
vector<int> primeraColoracion_BT;

// =====================================================================
// Funcion auxiliar: verifica si el color 'c' es valido para el vertice v
// =====================================================================
/**
 * Comprueba si asignar el color c al vertice v es consistente con la
 * asignacion actual (ningun vecino de v tiene ya el color c).
 *
 * @param g       Grafo
 * @param color   Arreglo de colores asignados hasta ahora
 * @param v       Vertice a colorear
 * @param c       Color que se intenta asignar
 * @return true si es valido, false si hay conflicto
 */
bool esColorValido(const Grafo& g, const vector<int>& color, int v, int c) {
    for (int u = 0; u < g.n; u++) {
        // Si u es vecino de v y ya tiene el color c -> conflicto
        if (g.adj[v][u] == 1 && color[u] == c) {
            return false;
        }
    }
    return true;
}

// =====================================================================
// BACKTRACKING: coloracion con poda
// =====================================================================
/**
 * Algoritmo de Backtracking para k-coloracion de grafos.
 *
 * Estrategia:
 *   - Asignar colores a los vertices uno a uno (vertice 0, 1, ..., n-1).
 *   - Para cada vertice, probar colores del 1 al k.
 *   - PODA: si el color c genera conflicto con algun vecino ya coloreado,
 *     NO se explora esa rama (se descarta inmediatamente).
 *   - Si se llega a asignar color al ultimo vertice -> coloracion valida.
 *
 * @param g          Grafo
 * @param color      Arreglo de colores (color[v] = 0 significa sin colorear)
 * @param vertice    Vertice actual a colorear
 * @param k          Numero de colores disponibles
 * @param contarTodas Si true, cuenta todas las soluciones; si false para en la primera
 */
void backtracking(const Grafo& g,
                  vector<int>& color,
                  int vertice,
                  int k,
                  bool contarTodas)
{
    nodosExplorados_BT++;

    // CASO BASE: todos los vertices han sido coloreados
    if (vertice == g.n) {
        coloracionesValidas_BT++;
        // Guardar la primera solucion encontrada
        if (!primeraEncontrada_BT) {
            primeraEncontrada_BT = true;
            primeraColoracion_BT = color;
        }
        return;
    }

    // Probar cada color del 1 al k para el vertice actual
    for (int c = 1; c <= k; c++) {
        // PODA: solo explorar si el color c no genera conflicto
        if (esColorValido(g, color, vertice, c)) {
            color[vertice] = c;          // Asignar color
            backtracking(g, color, vertice + 1, k, contarTodas);
            color[vertice] = 0;          // Deshacer (backtrack)

            // Si solo queremos la primera solucion, parar en cuanto se encuentre
            if (!contarTodas && primeraEncontrada_BT) {
                return;
            }
        }
        // Si el color genera conflicto -> PODA: no se llama recursion
    }
}

/**
 * Funcion principal del algoritmo de Backtracking.
 * Inicializa variables y lanza la recursion.
 */
void resolverBacktracking(const Grafo& g, int k, bool contarTodas) {
    nodosExplorados_BT = 0;
    coloracionesValidas_BT = 0;
    primeraEncontrada_BT = false;
    primeraColoracion_BT.clear();

    vector<int> color(g.n, 0);  // 0 = sin colorear
    backtracking(g, color, 0, k, contarTodas);
}

// =====================================================================
// FUERZA BRUTA: prueba todas las k^n asignaciones posibles
// =====================================================================
long long coloracionesValidas_FB = 0;
long long combinacionesProbadas_FB = 0;
bool primeraEncontrada_FB = false;
vector<int> primeraColoracion_FB;

/**
 * Verifica si la asignacion completa de colores es una k-coloracion valida.
 * (ningun par de vertices adyacentes tiene el mismo color)
 */
bool esColoracionValida(const Grafo& g, const vector<int>& color) {
    for (int u = 0; u < g.n; u++) {
        for (int v = u + 1; v < g.n; v++) {
            if (g.adj[u][v] == 1 && color[u] == color[v]) {
                return false;  // Conflicto: dos vecinos con el mismo color
            }
        }
    }
    return true;
}

/**
 * Algoritmo de Fuerza Bruta para k-coloracion.
 * Genera y evalua TODAS las k^n asignaciones posibles de colores.
 * NO hay poda: se evalua cada asignacion completa.
 */
void fuerzaBruta(const Grafo& g, int k) {
    coloracionesValidas_FB = 0;
    combinacionesProbadas_FB = 0;
    primeraEncontrada_FB = false;
    primeraColoracion_FB.clear();

    long long total = 1;
    for (int i = 0; i < g.n; i++) total *= k;  // k^n combinaciones

    // Recorrer todas las k^n combinaciones
    for (long long mask = 0; mask < total; mask++) {
        combinacionesProbadas_FB++;

        // Decodificar la mascara en un arreglo de colores (base k)
        vector<int> color(g.n);
        long long temp = mask;
        for (int v = 0; v < g.n; v++) {
            color[v] = (temp % k) + 1;  // colores del 1 al k
            temp /= k;
        }

        // Verificar si es valida (sin poda: siempre se verifica completa)
        if (esColoracionValida(g, color)) {
            coloracionesValidas_FB++;
            if (!primeraEncontrada_FB) {
                primeraEncontrada_FB = true;
                primeraColoracion_FB = color;
            }
        }
    }
}

// =====================================================================
// Funciones de impresion
// =====================================================================

void imprimirColoracion(const vector<int>& color) {
    for (int v = 0; v < (int)color.size(); v++) {
        cout << "  color[" << v << "] = " << color[v] << endl;
    }
}

void imprimirGrafo(const Grafo& g) {
    cout << "  Vertices: " << g.n << endl;
    cout << "  Aristas: ";
    bool primero = true;
    for (int u = 0; u < g.n; u++) {
        for (int v = u + 1; v < g.n; v++) {
            if (g.adj[u][v]) {
                if (!primero) cout << ", ";
                cout << "(" << u << "-" << v << ")";
                primero = false;
            }
        }
    }
    cout << endl;
}

// =====================================================================
// Funcion de comparacion: ejecuta BT y FB en un grafo y muestra tabla
// =====================================================================
void compararEnfoques(const Grafo& g, int k, const string& nombreGrafo) {
    cout << "\n=======================================================" << endl;
    cout << "  GRAFO: " << nombreGrafo << "  |  k = " << k << " colores" << endl;
    cout << "=======================================================" << endl;
    imprimirGrafo(g);

    // --- Backtracking ---
    cout << "\n--- BACKTRACKING ---" << endl;
    auto ini_bt = high_resolution_clock::now();
    resolverBacktracking(g, k, true);  // contar TODAS las soluciones
    auto fin_bt = high_resolution_clock::now();
    double ms_bt = duration_cast<microseconds>(fin_bt - ini_bt).count() / 1000.0;

    if (primeraEncontrada_BT) {
        cout << "Primera coloracion valida encontrada:" << endl;
        imprimirColoracion(primeraColoracion_BT);
    } else {
        cout << "No existe ninguna " << k << "-coloracion valida." << endl;
    }
    cout << "Total de coloraciones validas (BT): " << coloracionesValidas_BT << endl;
    cout << "Nodos explorados (BT):              " << nodosExplorados_BT << endl;
    cout << "Tiempo BT:                          " << fixed << setprecision(4) << ms_bt << " ms" << endl;

    // --- Fuerza Bruta ---
    cout << "\n--- FUERZA BRUTA ---" << endl;
    auto ini_fb = high_resolution_clock::now();
    fuerzaBruta(g, k);
    auto fin_fb = high_resolution_clock::now();
    double ms_fb = duration_cast<microseconds>(fin_fb - ini_fb).count() / 1000.0;

    if (primeraEncontrada_FB) {
        cout << "Primera coloracion valida encontrada:" << endl;
        imprimirColoracion(primeraColoracion_FB);
    } else {
        cout << "No existe ninguna " << k << "-coloracion valida." << endl;
    }
    cout << "Total de coloraciones validas (FB): " << coloracionesValidas_FB << endl;
    cout << "Combinaciones probadas (FB):        " << combinacionesProbadas_FB
         << "  (= " << k << "^" << g.n << ")" << endl;
    cout << "Tiempo FB:                          " << fixed << setprecision(4) << ms_fb << " ms" << endl;

    // --- Verificacion ---
    if (coloracionesValidas_BT == coloracionesValidas_FB) {
        cout << "\n[OK] Ambos enfoques concuerdan: " << coloracionesValidas_BT
             << " coloraciones validas." << endl;
    } else {
        cout << "\n[ERROR] Los conteos NO coinciden! BT=" << coloracionesValidas_BT
             << " FB=" << coloracionesValidas_FB << endl;
    }

    // --- Tabla comparativa ---
    cout << "\n  Tabla resumen:" << endl;
    cout << "  +----------------+----------+-------------------+----------+" << endl;
    cout << "  | Enfoque        | Conteo   | Nodos/Comb. eval. | Tiempo   |" << endl;
    cout << "  +----------------+----------+-------------------+----------+" << endl;
    cout << "  | Backtracking   | " << setw(8) << coloracionesValidas_BT
         << " | " << setw(17) << nodosExplorados_BT
         << " | " << setw(6) << fixed << setprecision(3) << ms_bt << " ms |" << endl;
    cout << "  | Fuerza Bruta   | " << setw(8) << coloracionesValidas_FB
         << " | " << setw(17) << combinacionesProbadas_FB
         << " | " << setw(6) << fixed << setprecision(3) << ms_fb << " ms |" << endl;
    cout << "  +----------------+----------+-------------------+----------+" << endl;
    double poda = 100.0 * (1.0 - (double)nodosExplorados_BT / (double)combinacionesProbadas_FB);
    cout << "  Reduccion por poda BT vs FB: " << fixed << setprecision(1)
         << poda << "% menos nodos evaluados." << endl;
}

// =====================================================================
// main: ejemplos predefinidos + entrada interactiva
// =====================================================================
int main() {
    cout << "=======================================================" << endl;
    cout << "  Ejercicio 2: Coloracion de Grafos con k Colores      " << endl;
    cout << "  (Backtracking vs Fuerza Bruta)                       " << endl;
    cout << "=======================================================" << endl;

    // GRAFO 1: Ciclo de 4 vertices (C4)
    //   0 - 1
    //   |   |
    //   3 - 2
    {
        Grafo g1(4);
        g1.agregarArista(0, 1);
        g1.agregarArista(1, 2);
        g1.agregarArista(2, 3);
        g1.agregarArista(3, 0);

        compararEnfoques(g1, 2, "Ciclo C4 (4 vertices)   k=2");
        compararEnfoques(g1, 3, "Ciclo C4 (4 vertices)   k=3");
    }

    // GRAFO 2: Grafo completo K4 (todos conectados entre si)
    {
        Grafo g2(4);
        g2.agregarArista(0, 1);
        g2.agregarArista(0, 2);
        g2.agregarArista(0, 3);
        g2.agregarArista(1, 2);
        g2.agregarArista(1, 3);
        g2.agregarArista(2, 3);

        compararEnfoques(g2, 3, "Grafo Completo K4       k=3");
        compararEnfoques(g2, 4, "Grafo Completo K4       k=4");
    }

    // Modo interactivo
    cout << "\n\n=======================================================" << endl;
    cout << "  MODO INTERACTIVO                                     " << endl;
    cout << "=======================================================" << endl;

    int n, m, k;
    cout << "\nIngrese el numero de vertices (n): ";
    cin >> n;
    if (n <= 0 || n > 20) {
        cout << "Error: n debe estar entre 1 y 20." << endl;
        return 1;
    }

    cout << "Ingrese el numero de aristas (m): ";
    cin >> m;

    Grafo gUser(n);
    cout << "Ingrese las " << m << " aristas (par u v, vertices de 0 a " << n-1 << "):" << endl;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Error: vertices invalidos." << endl;
            return 1;
        }
        gUser.agregarArista(u, v);
    }

    cout << "Ingrese el numero de colores k: ";
    cin >> k;
    if (k <= 0) {
        cout << "Error: k debe ser un entero positivo." << endl;
        return 1;
    }

    compararEnfoques(gUser, k, "Grafo personalizado");

    return 0;
}
