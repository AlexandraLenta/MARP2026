
/*@ <authors>
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
using namespace std;

#include "Digrafo.h"

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

vector<int> BFS(Digrafo const& d) {
    Digrafo inv = d.inverso();

    queue<int> noIncomingEdges;
    vector<int> res;
    vector<int> inDegree(d.V(), 0);

    for (int i = 0; i < d.V(); i++) {
        for (int j : d.ady(i))
                inDegree[j]++;
    }

    for (int i = 0; i < d.V(); i++) {
        if (inDegree[i] == 0) {
            noIncomingEdges.push(i);
        }
    }

    if (noIncomingEdges.empty()) {
        return res;
    }

    while (!noIncomingEdges.empty()) {
        int n = noIncomingEdges.front(); noIncomingEdges.pop();

        res.push_back(n);

        for (int m : d.ady(n)) {
            inDegree[m]--;
            if (inDegree[m] == 0) {
                noIncomingEdges.push(m);
            }
        }
    }

    for (int i = 0; i < d.V(); i++) {
        if (inDegree[i] != 0) {
            return vector<int>();
        }
    }

    return res;
}

bool resuelveCaso() {

    // leer los datos de la entrada
    int N, M;
    cin >> N >> M;

    if (N == 0 && M == 0)
        return false;

    Digrafo d(N);
    
    int a, b;
    for (int i = 0; i < M; i++) {
        cin >> a >> b;
        a--;
        b--;
        d.ponArista(a, b);
    }
    vector<int> res = BFS(d);
    if (res.empty()) {
        cout << "NO\n";
    }
    else {
        cout << "SI ";
        for (int i : res) {
            cout << i + 1 << " ";
        }
        cout << '\n';
    }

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
