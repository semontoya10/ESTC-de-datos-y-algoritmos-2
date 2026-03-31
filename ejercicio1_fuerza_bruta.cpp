/**
 * =====================================================================
 * Ejercicio 1: Permutaciones con Restricciones - Fuerza Bruta
 * =====================================================================
 * Descripcion del problema:
 *   Dado un conjunto de n elementos distintos (enteros positivos),
 *   generar TODAS las permutaciones posibles y filtrar aquellas que
 *   satisfagan la restriccion:
 *       P[i] <= 2 * P[i+1]   para todo i en {0, 1, ..., n-2}
 *
 * Enfoque: Fuerza Bruta
 *   - Se generan TODAS las n! permutaciones usando next_permutation (STL).
 *   - Luego se aplica el filtro sobre cada permutacion generada.
 *   - NO se poda el espacio de busqueda: se evalua cada solucion completa.
 *
 * Por que es Fuerza Bruta y no Backtracking?
 *   La Fuerza Bruta genera primero TODAS las posibilidades y luego filtra.
 *   El Backtracking poda ramas del arbol de busqueda cuando detecta que
 *   una solucion parcial ya viola la restriccion (nunca completa ramas
 *   invalidas). Aqui no hay poda: se generan los n! permutaciones completas.
 *
 * Complejidad Temporal:
 *   - Generacion: O(n! * n)  -> next_permutation es O(n), se llama n! veces
 *   - Filtrado:   O(n)       -> verificar la restriccion en cada permutacion
 *   - Total:      O(n! * n)
 *
 * Complejidad Espacial:
 *   - O(n) para almacenar la permutacion actual
 *   (no se almacenan todas las permutaciones a la vez)
 * =====================================================================
 * Autores: MONTOYA SERPA SEBASTIAN
 * Fecha:   2026-03-29
 * =====================================================================
 */

#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

using namespace std;
using namespace chrono;

/**
 * Verifica si una permutacion cumple la restriccion:
 *   P[i] <= 2 * P[i+1]  para todo i de 0 hasta n-2
 *
 * @param perm  Vector con la permutacion a verificar
 * @return true si la permutacion es valida, false en caso contrario
 */
bool esValida(const vector<int> &perm) {
  for (int i = 0; i < (int)perm.size() - 1; i++) {
    if (perm[i] > 2 * perm[i + 1]) {
      return false; // Restriccion violada: poda logica post-generacion
    }
  }
  return true;
}

/**
 * Imprime una permutacion en pantalla.
 *
 * @param perm  Vector con la permutacion a imprimir
 */
void imprimirPermutacion(const vector<int> &perm) {
  cout << "[ ";
  for (int i = 0; i < (int)perm.size(); i++) {
    cout << perm[i];
    if (i < (int)perm.size() - 1)
      cout << ", ";
  }
  cout << " ]" << endl;
}

/**
 * Funcion principal del algoritmo de fuerza bruta:
 *   - Genera TODAS las n! permutaciones del conjunto dado.
 *   - Filtra las validas segun la restriccion P[i] <= 2 * P[i+1].
 *   - Reporta total generado, total valido y lista las validas.
 *
 * @param elementos  Vector con los n elementos distintos (ordenados ascendente)
 */
void fuerzaBruta(vector<int> elementos) {
  int n = elementos.size();

  // IMPORTANTE: next_permutation genera permutaciones en orden lexicografico.
  // Para obtener TODAS las permutaciones, el vector debe estar ordenado
  // primero.
  sort(elementos.begin(), elementos.end());

  long long totalGeneradas = 0;
  long long totalValidas = 0;
  vector<vector<int>> validas;

  cout << "\n=== Permutaciones validas (P[i] <= 2 * P[i+1]) ===" << endl;

  // Ciclo de Fuerza Bruta: itera sobre TODAS las permutaciones
  do {
    totalGeneradas++;

    if (esValida(elementos)) {
      totalValidas++;
      validas.push_back(elementos);
      imprimirPermutacion(elementos);
    }

  } while (next_permutation(elementos.begin(), elementos.end()));
  // next_permutation devuelve false cuando regresa a la permutacion inicial
  // (es decir, ya se recorrieron todas las n! permutaciones)

  cout << "\n=== Resumen ===" << endl;
  cout << "Total de permutaciones generadas: " << totalGeneradas
       << "  (debe ser " << n << "! = ";

  // Calcular n! para validacion
  long long factorial = 1;
  for (int i = 1; i <= n; i++)
    factorial *= i;
  cout << factorial << ")" << endl;

  cout << "Total de permutaciones validas:   " << totalValidas << endl;
}

int main() {
  cout << "=======================================================" << endl;
  cout << "  Ejercicio 1: Permutaciones con Restricciones (FB)   " << endl;
  cout << "=======================================================" << endl;

  int n;
  cout << "\nIngrese el numero de elementos (n): ";
  cin >> n;

  if (n <= 0) {
    cout << "Error: n debe ser un entero positivo." << endl;
    return 1;
  }

  vector<int> elementos(n);
  cout << "Ingrese los " << n << " elementos distintos (enteros positivos): ";
  for (int i = 0; i < n; i++) {
    cin >> elementos[i];
  }

  // Medir tiempo de ejecucion
  auto inicio = high_resolution_clock::now();

  fuerzaBruta(elementos);

  auto fin = high_resolution_clock::now();
  double ms = duration_cast<microseconds>(fin - inicio).count() / 1000.0;

  cout << "\nTiempo de ejecucion: " << ms << " ms" << endl;

  // --- Tabla de tiempos experimentales ---
  // Para responder la pregunta sobre impracticabilidad, aqui van los
  // resultados medidos experimentalmente (a completar por el estudiante):
  //
  //  n  |  n!   | Tiempo aprox.
  // ----|-------|---------------
  //  3  |   6   |   < 1 ms
  //  5  |  120  |   < 1 ms
  //  7  |  5040 |   < 1 ms
  //  8  |  40320|  ~ 1 ms
  //  9  | 362880|  ~ 10 ms
  // 10  |3628800|  ~ 100 ms
  // 11  |39916800| ~ 1000 ms  <- empieza a ser perceptible
  // 12  |479001600| > 10000 ms <- impracticable en la mayoria de equipos
  //
  // CONCLUSION: a partir de n = 12 (aprox) el tiempo se vuelve impracticable.

  return 0;
}

/*
 * =====================================================================
 * PSEUDOCODIGO DEL ALGORITMO
 * =====================================================================
 *
 * FUNCION fuerzaBruta(conjunto):
 *   ordenar(conjunto)                      // necesario para next_permutation
 *   totalGeneradas <- 0
 *   totalValidas   <- 0
 *
 *   REPETIR:
 *     totalGeneradas <- totalGeneradas + 1
 *     SI esValida(conjunto) ENTONCES:
 *       totalValidas <- totalValidas + 1
 *       imprimir(conjunto)
 *   MIENTRAS next_permutation(conjunto) sea distinto de la permutacion inicial
 *
 *   imprimir(totalGeneradas, totalValidas)
 *
 * FUNCION esValida(perm):
 *   PARA i DESDE 0 HASTA tam(perm) - 2:
 *     SI perm[i] > 2 * perm[i+1] ENTONCES:
 *       RETORNAR false
 *   RETORNAR true
 *
 * =====================================================================
 * EJEMPLOS DE ENTRADA/SALIDA
 * =====================================================================
 *
 * Ejemplo 1:
 *   Entrada: n=3, elementos = {1, 2, 3}
 *   Salida:
 *     [ 1, 2, 3 ]   <- 1<=4? Si, 2<=6? Si  -> Valida
 *     [ 1, 3, 2 ]   <- 1<=6? Si, 3<=4? Si  -> Valida
 *     [ 2, 1, 3 ]   <- 2<=2? Si, 1<=6? Si  -> Valida
 *     [ 2, 3, 1 ]   <- 2<=6? Si, 3<=2? NO  -> Invalida
 *     [ 3, 1, 2 ]   <- 3<=2? NO             -> Invalida
 *     [ 3, 2, 1 ]   <- 3<=4? Si, 2<=2? Si  -> Valida
 *     Total generadas: 6  (= 3!)
 *     Total validas:   4
 *
 * Ejemplo 2:
 *   Entrada: n=4, elementos = {1, 2, 3, 4}
 *   Total generadas: 24  (= 4!)
 *   Total validas:   (ejecutar el programa para ver el conteo exacto)
 * =====================================================================
 */
