/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
using namespace std;

/*@ <answer>

La solucion es la tupla (x1, ..., xn), donde xi es el indice de camino que va a limpiar el carro i

La idea es maximizar la calidad total.

Cota superior: maximo conseguible desde el carro que estamos mirando. Cogemos el maximo para cada
carro, sin contar la restriccion de si ya ha sido limpiado el camino o no, si cabe o no el carro
en dicho camino.

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

struct Nodo
{
   int k;       // nr del carro que estamos mirando
   int calidad; // calidad acumulada
   int calidad_estimada;
   vector<bool> caminosCogidos;
   bool operator<(Nodo const &otro) const
   {
      return otro.calidad_estimada > calidad_estimada;
   }
};

void resolver(vector<int> const &anchuraCarros, vector<int> const &anchuraCaminos, vector<vector<int>> const &calidades, vector<int> const &maxDesde, int &mejor_calidad)
{
   int n = anchuraCarros.size();
   int m = anchuraCaminos.size();

   if (n == 0)
   {
      mejor_calidad = 0;
      return;
   }

   Nodo Y; // raiz
   Y.k = -1;
   Y.calidad = 0;
   Y.calidad_estimada = maxDesde[0];
   Y.caminosCogidos = vector<bool>(m, false);

   priority_queue<Nodo> cola;
   cola.push(Y);

   mejor_calidad = -1;

   while (!cola.empty() && cola.top().calidad_estimada > mejor_calidad)
   {
      Y = cola.top();
      cola.pop();

      Nodo X(Y);

      ++X.k;

      // construir hijos -- cada camino
      for (int i = 0; i < m; i++)
      {
         // si no hemos limpiado ya este camino y el carro cabe
         if (!Y.caminosCogidos[i] && anchuraCarros[X.k] <= anchuraCaminos[i])
         {
            Nodo Z(X);

            Z.caminosCogidos[i] = true;

            Z.calidad = Y.calidad + calidades[Z.k][i];
            Z.calidad_estimada = Z.calidad + maxDesde[Z.k + 1];

            if (Z.calidad_estimada > mejor_calidad)
            {
               if (Z.k == n - 1)
               {
                  mejor_calidad = Z.calidad;
               }
               else
               {
                  cola.push(Z);
               }
            }
         }
      }

      // hijo que no limpia nada
      Nodo Z(X);
      Z.calidad = Y.calidad;
      Z.calidad_estimada = Z.calidad + maxDesde[Z.k + 1];
      if (Z.calidad_estimada > mejor_calidad)
      {
         if (Z.k == n - 1)
            mejor_calidad = Z.calidad;
         else
            cola.push(Z);
      }
   }
}

void resuelveCaso()
{
   int n, m;
   cin >> n >> m;

   vector<int> anchuraCarros(n, 0);
   int a;
   for (int i = 0; i < n; i++)
   {
      cin >> a;
      anchuraCarros[i] = a;
   }

   vector<int> anchuraCaminos(m, 0);
   for (int i = 0; i < m; i++)
   {
      cin >> a;
      anchuraCaminos[i] = a;
   }

   vector<vector<int>> calidades(n, vector<int>(m));
   vector<int> maxCalidadPorCarro(n, 0);

   for (int i = 0; i < n; i++)
   {
      for (int j = 0; j < m; j++)
      {
         cin >> a;
         calidades[i][j] = a;
         // si el carro cabe y la calidad es mayor
         if (anchuraCarros[i] <= anchuraCaminos[j] && a > maxCalidadPorCarro[i])
            maxCalidadPorCarro[i] = a;
      }
   }

   vector<int> maximaCalidadDesde(n + 1, 0);

   for (int i = n - 1; i >= 0; i--)
   {
      maximaCalidadDesde[i] = maximaCalidadDesde[i + 1] + maxCalidadPorCarro[i];
   }

   int max;

   resolver(anchuraCarros, anchuraCaminos, calidades, maximaCalidadDesde, max);

   cout << max << '\n';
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
