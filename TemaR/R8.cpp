
/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <queue>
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

int resolver(vector<pair<int, int>> const& horas) {
    int amigos = 0;
    priority_queue<int, vector<int>, greater<int>> pq_fin;
    pq_fin.push(horas[0].second);
    
    for (int i = 1; i < horas.size(); i++) {
        // si la siguiente actividad empieza antes de que termine la mas temprana
        if (horas[i].first < pq_fin.top()) {
            pq_fin.push(horas[i].second);
            
            amigos = max(amigos, (int)pq_fin.size() - 1);
        }
        else {
            pq_fin.pop();
            pq_fin.push(horas[i].second);
        }
    }

    return amigos;
}

bool resuelveCaso()
{
    int N;
    cin >> N;

    if (N == 0)
        return false;

    int a, b;
    vector<pair<int, int>> horas(N);
    for (int i = 0; i < N; i++) {
        cin >> a >> b;
        horas[i] = {a, b};
    }

    sort(horas.begin(), horas.end());

    cout << resolver(horas) << '\n';

    return true;
}

//@ </answer>
//  Lo que se escriba debajo de esta línea ya no forma parte de la solución.

int main()
{
    // entrada/salida rápida
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ajustes para que cin extraiga directamente de un fichero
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

    while (resuelveCaso())
        ;

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    cin.rdbuf(cinbuf);
#endif
    return 0;
}
