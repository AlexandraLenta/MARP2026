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

f(i, j) = cant. maxima conseguible con j gramos de masa, considerando los tipos hasta i

i -> tipos de chorizos
j -> la masa que nos queda
k -> masa de chorizo de tipo i que nos queda

f(0, 0) = 0 
f(0, j) = 0 -> con ningun tipo de chorizo no conseguimos dinero
f(i, 0) = 0 -> sin masa no conseguimos dinero

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

struct Bollo {
    int chorizosPosibles;
    int masaNecesaria;
    int beneficio;
};

int resolver(vector<Bollo> const& bollos, int M) {
    int n = bollos.size();

    vector<int> f(M + 1, 0);
    for (int i = 0; i < n; i++) {
        int j = M;

        while (j > 0) {
            int k = 0;
            int maxBollos = min(bollos[i].chorizosPosibles, j / bollos[i].masaNecesaria);
            while (k <= maxBollos) {
                int nuevo = f[j - k * bollos[i].masaNecesaria] + k * bollos[i].beneficio;
                if (nuevo > f[j]) {
                    f[j] = nuevo;
                }
                k++;
            }
            j--;
        }
    }

    return f[M];
}

void resuelveCaso()
{
    int N, M;
    cin >> N >> M;

    int g1, g2, m, p;
    vector<Bollo> bollos(N);
    for (int i = 0; i < N; i++) {
        cin >> g1 >> g2 >> m >> p;
        bollos[i] = {g1/g2, m, p};
    }

    cout << resolver(bollos, M) << '\n';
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
