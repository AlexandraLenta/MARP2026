/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
using namespace std;
#include <vector>
#include <queue>
#include <limits>

/*@ <answer>

El problema consiste en minimizar el tiempo que tardan los N funcionarios en hacer las N tareas.

tiempo total = sumatorio de 1 a N de Txi,

donde i representa la tarea y xi representa el trabajo que hace el funcionario i.

Representamos la solucion mediante tuplas (x1, ..., xn), donde xi indica el indice del trabajo que hace el funcionario i

Cota inferior: optimista. Si todos pudieran elegir su trabajo con tiempo minimo.

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

struct Nodo
{
    vector<bool> tareasCompletas;
    int k;                  // indice actual
    int tiempo;          // tiempo acumulado
    int tiempo_estimado; // estimación, prioridad
    bool operator<(Nodo const &otro) const
    {
        return otro.tiempo_estimado < tiempo_estimado; // mas prioritario si el tiempo estimado es menor
    }
};

void resolver(vector<vector<int>> const& tareas, vector<int> const& minimos, int& tiempo_mejor) {
    int N = tareas.size();

    Nodo Y; // RAIZ
    Y.k = -1;
    Y.tiempo = 0;
    Y.tiempo_estimado = minimos[0];
    Y.tareasCompletas = vector<bool>(N, false);

    priority_queue<Nodo> cola;
    cola.push(Y);

    tiempo_mejor = numeric_limits<int>::max();

    // si en el mejor caso, mejoramos el tiempo, seguimos. si en el mejor caso de esta rama no mejora nada, no seguimos
    while (!cola.empty() && cola.top().tiempo_estimado < tiempo_mejor) {
        Y = cola.top(); cola.pop();

        Nodo X(Y);

        ++X.k;

        // los hijos son cada tarea
        for (int i = 0; i < N; i++) {
            // si la tarea no ha sido ya hecha por el/los padres
            if (!Y.tareasCompletas[i]) {
                Nodo Z(X);
                Z.tareasCompletas[i] = true; // marcamos la tarea completada

                Z.tiempo = Y.tiempo + tareas[Z.k][i];
                Z.tiempo_estimado = Z.tiempo + minimos[Z.k + 1];

                if (Z.tiempo_estimado < tiempo_mejor) {
                    if (Z.k == N - 1) {
                        tiempo_mejor = Z.tiempo;
                    }
                    else {
                        cola.push(Z);
                    }
                }
            }
        }
    }
}

bool resuelveCaso()
{
    int N;
    cin >> N;
    if (N == 0) {
        return false;
    }
    int a;
    vector<vector<int>> trabajos(N, vector<int>(N));
    vector<int> minimosPorPersona(N, numeric_limits<int>::max());

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> a;
            if (a < minimosPorPersona[i]) {
                minimosPorPersona[i] = a;
            }
            trabajos[i][j] = a;
        }
    }

    vector<int> minimosDesde(N + 1, 0);

    for (int i = N - 1; i >= 0; i--) {
        minimosDesde[i] = minimosDesde[i + 1] + minimosPorPersona[i];
    }

    int tiempo_mejor;

    resolver(trabajos, minimosDesde, tiempo_mejor);

    cout << tiempo_mejor << '\n';

    return true;
}

//@ </answer>
//  Lo que se escriba debajo de esta línea ya no forma parte de la solución.

int main() {
   // entrada/salida rápida
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
   ifstream in("casos.txt");
   if (!in.is_open()) {
      cout << "Error: no se ha podido abrir el archivo de entrada." << endl;
      // sin fichero no hay nada que leer, y cin >> ... dejaría las
      // variables sin tocar, con su valor basura
      return 1;
   }
   auto cinbuf = cin.rdbuf(in.rdbuf());
#endif

   while (resuelveCaso());

   // para dejar todo como estaba al principio
#ifndef DOMJUDGE
   cin.rdbuf(cinbuf);
#endif
   return 0;
}
