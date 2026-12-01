/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include "Matriz.h"
using namespace std;

/*@ <answer>

f(i, j) = max beneficio conseguible considerando las posiciones de i a n, con j siendo el ultimo donde pongo 
i -> posiciones libres de la i a la n
f(i, j) = pos de i a n, j es el ultimo q he puesto

f(i, j) = f(i + 1, j) si pi < pj + S
          max(f(i + 1, j), f(i + 1, i) + bi)

f(i) = max(f(i + 1), ben[i] + f(j))
recorrer de n a 0
mover j

f[i] = maximo beneficio conseguible usando los locales 0 -> i - 1

dos decisiones: poner f[i], o no ponerlo. si no lo ponemos, el beneficio es f[i + 1], si ponemos, el beneficio es beneficio[i] + beneficio[j], donde pos[j] >= pos[i] + S

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

int resolver(vector<int> const& posiciones, vector<int> const& beneficios, int S, vector<int>& sol) {
   int n = posiciones.size();
   vector<int> f(n + 1, 0);
   vector<int> sig(n, 0);

   int j = n;
   
   for (int i = n - 1; i >= 0; i--) {
      while (j > i + 1 && posiciones[j - 1] >= posiciones[i] + S) {
         j--;
      }

      sig[i] = j;

      f[i] = max(f[i + 1], beneficios[i] + f[j]);
   }

   sol = vector<int>();

   int i = 0;
   while (i < n) {
      // significa que no lo hemos cogido
      if (f[i] == f[i + 1]) {
         i++;
      }
      else {
         sol.push_back(posiciones[i]);
         i = sig[i];
      }
   }

   return f[0];
}

void resuelveCaso()
{
   int N, S;
   cin >> N >> S;

   vector<int> posiciones(N), beneficios(N);

   int a;
   for (int i = 0; i < N; i++) {
      cin >> a;
      posiciones[i] = a;
   }
   
   for (int i = 0; i < N; i++) {
      cin >> a;
      beneficios[i] = a;
   }

   vector<int> sol;

   cout << resolver(posiciones, beneficios, S, sol) << ": ";
   for (auto& i : sol) {
      cout << i << ' ';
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
