/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*@ <answer>

f[i] = formas de llegar al pivote i

f[0] = 1;

for (int k = 0; k <= ways; k++) {
    if (i - k < 0) break;
    
    f[i] += f[i - k];
}

@ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

const int MOD = 1000000007;

int resolver(int N, int F) {
    vector<int> ways(N, 0);
    ways[0] = 1;

    for (int i = 1; i < N; i++) {
        for (int j = 1; j <= F + 1; j++) {
            if (i - j < 0) break;
            ways[i] = (ways[i] + ways[i - j]) % MOD;
        }
    }

    return ways[N - 1];
}

void resuelveCaso()
{
    int N, F;
    cin >> N >> F;   

    cout << resolver(N, F) << '\n';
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
