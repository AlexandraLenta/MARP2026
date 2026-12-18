/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "GrafoValorado.h"
#include "PriorityQueue.h"
#include "ConjuntosDisjuntos.h"
using namespace std;

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

template <typename Valor>
class ARM {
public:
    // A logA
    ARM(GrafoValorado<Valor> const& g) : coste(0), hay_arbol(true) {
        PriorityQueue<Arista<Valor>> pq(g.aristas()); // A

        ConjuntosDisjuntos cjtos(g.V()); // V

        while (!pq.empty()) {
            auto a = pq.top(); pq.pop(); // A * logA

            int v = a.uno(), w = a.otro(v);

            if (!cjtos.unidos(v, w)) { // A * lg*V
                cjtos.unir(v, w); // (V - 1) * lg*V
                _ARM.push_back(a);
                coste += a.valor();

                if (_ARM.size() == g.V() - 1) break;
            }
        }

        if (cjtos.num_cjtos() > 1) hay_arbol = false;
    }

    Valor costeARM() const {
        return coste;
    }

    bool arbol() {
        return hay_arbol;
    }

    Valor maxARM() {
        if (_ARM.empty()) return 0;
        return _ARM[_ARM.size() - 1].valor();
    }

private:
    std::vector<Arista<Valor>> _ARM;
    Valor coste;
    bool hay_arbol;
};

void resuelveCaso()
{
    int N, M;
    cin >> N >> M;

    int a, b, c;
    GrafoValorado<int> g(N);
    for (int i = 0; i < M; i++) {
        cin >> a >> b >> c;
        g.ponArista({a - 1, b - 1, c});
    }

    ARM<int> sol(g);

    if (sol.arbol()) {
        cout << sol.maxARM() << '\n';
    }
    else {
        cout << "Imposible\n";
    }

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
