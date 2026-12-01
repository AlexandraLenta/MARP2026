/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include "Matriz.h"
#include <limits>
using namespace std;

/*@ <answer>

i -> tipos de monedas
j -> lo que nos queda por pagar
k -> monedas de tipo i que nos quedan

if valor[i] <= j && k > 0 -> min(1 + f(i, j - valor[i], k - 1), f(i - 1, j, cantidad[i - 1]))
else if valor[i] > j || k == 0 -> f(i - 1, j, cantidad[i - 1])

casos base:
    f(i, 0, k) -> 0
    f(0, j, k) -> INF

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

f(i, j) -> menor cant. de monedas para pagar j considerando las monedas desde 1 a i, con sus cantidades resp.

f(i, j) = min{k + f(i - 1, j - k * valor[i])}
        0 <= k <= cantidad[i]
        k * valor[i] <= j

f(0, j) = INF
f(i, 0) = 0

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

const int INF = std::numeric_limits<int>::max();

bool resolver(vector<int> const& valores, vector<int> const& cantidades, int P, vector<int>& sol) {
    int n = valores.size();

    Matriz<int> f(n + 1, P + 1, INF);
    f[0][0] = 0;

    int i = 1, j;
    while (i <= n) {
        f[i][0] = 0;
        
        j = 1;
        while (j <= P) {
            int k = 0;
            while (k <= cantidades[i - 1] && k * valores[i - 1] <= j) {
                if (f[i - 1][j - k * valores[i - 1]] >= INF) { // no se pudo pagar la cantidad anterior
                    k++;
                    continue;
                }
                int nuevo = k + f[i - 1][j - k * valores[i - 1]];
                if (nuevo < f[i][j]) {
                    f[i][j] = nuevo;
                }
                k++;
            }
            j++;
        }
        i++;
    }

    sol = vector<int>(n, 0);

    if (f[n][P] == INF) {
        return false;
    }

    j = P;
    for (i = n; i > 0; i--) {
        for (int k = 0; k <= cantidades[i - 1]; k++) {
            if (f[i][j] == k + f[i - 1][j - k * valores[i - 1]]) {
                sol[i - 1] = k;
                j -= k * valores[i - 1];
                break;
            }
        }
    }

    return true;
}

void resuelveCaso()
{
    int N;
    cin >> N;

    vector<int> monedas(N);
    int a;
    for (int i = 0; i < N; i++) {
        cin >> a;
        monedas[i] = a;
    }
    
    vector<int> valores(N);
    for (int i = 0; i < N; i++) {
        cin >> a;
        valores[i] = a;
    }

    int P;
    cin >> P;

    vector<int> sol;
    bool res = resolver(monedas, valores, P, sol);
    if (res) {
        cout << "SI ";
        for (auto& i : sol) {
            cout << i << ' ';
        }
    }
    else {
        cout << "NO";
    }
    cout << '\n';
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
