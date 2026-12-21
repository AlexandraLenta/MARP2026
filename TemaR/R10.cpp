
/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

/*@ <answer>

La idea es sumar siempre los dos menores numeros, hasta tener solo 1.

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

long long resolver(vector<int> const& seguidores) {
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    long long sum = 0;

    for (auto i : seguidores) {
        pq.push(i);
    }

    long long a, b, s;

    while (pq.size() > 1) {
        a = pq.top(); pq.pop();
        b = pq.top(); pq.pop();
        s = a + b;
        sum += s;
        pq.push(s);
    }

    return sum;
}

bool resuelveCaso()
{
    int N;
    cin >> N;

    if (N == 0)
        return false;

    int a;
    vector<int> seguidores(N);

    for (int i = 0; i < N; i++) {
        cin >> a;
        seguidores[i] = a;
    }
    
    cout << resolver(seguidores) << '\n';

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
