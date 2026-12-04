/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include "Matriz.h"
#include <algorithm>
using namespace std;

/*@ <answer>

Queremos maximizar el numero de setas que recoge Ramiro.

f[i][j] = máximo de setas recogidas en un camino desde (1,1) hasta (i,j), con f[i][j] = setas[i][j] + max(f[i-1][j], f[i][j-1]).

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

int resolver(vector<vector<int>> const& setas, string& sol) {
    int N = setas.size();
    int M = setas[0].size();

    Matriz<int> f(N + 1, M + 1, 0);

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            f[i][j] = max(f[i - 1][j], f[i][j - 1]) + setas[i - 1][j - 1];
        }
    }

    sol = "";

    int i = N, j = M;

    // no miramos f[i][j] porque de alli empezamos el camino
    while (i > 1 || j > 1) {
        if (i == 1) {
            sol.push_back('E');
            j--;
        }
        else if (j == 1) {
            sol.push_back('S');
            i--;
        }
        else if (f[i - 1][j] >= f[i][j - 1]) {
            sol.push_back('S');
            i--;
        }
        else {
            sol.push_back('E');
            j--;
        }
    }

    reverse(sol.begin(), sol.end());

    return f[N][M];
}

void resuelveCaso()
{
    int N, M;
    cin >> N >> M;

    int a;
    vector<vector<int>> setas(N, vector<int>(M));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> a;
            setas[i][j] = a;
        }
    }

    string sol;
    cout << resolver(setas, sol) << '\n';
    cout << sol << '\n';
}

//@ </answer>
//  Lo que se escriba debajo de esta línea ya no forma parte de la solución.

int main()
{
   // entrada/salida rápida
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

   // ajustes para que cin extraiga directamente de un fichero (solamente en local)
#ifndef DOMJUDGE
   ifstream in("casos.txt");
   if (!in.is_open())
   {
      cout << "Error: no se ha podido abrir el archivo de entrada." << endl;
      // sin fichero no hay nada que leer, y cin >> ... dejaría las
      // variables sin tocar, con su valor basura
      return 1;
   }
   auto cinbuf = cin.rdbuf(in.rdbuf());
#endif

   int numCasos;
   cin >> numCasos;
   for (int i = 0; i < numCasos; ++i)
      resuelveCaso();

   // para dejar todo como estaba al principio
#ifndef DOMJUDGE
   cin.rdbuf(cinbuf);
#endif
   return 0;
}
