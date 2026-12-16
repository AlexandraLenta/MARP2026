
/*@ <authors>
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

/*@ <answer>

f(i) = maximo beneficio considerando los puntos de descanso de 0 a i

dos elecciones: 
    - no construir en i : f(i) = f(i - 1);
    - construir en i : f(i) = ben[i] + f(el ultimo donde podriamos haber puesto)

 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

int resolver(vector<int> const& puntos, vector<int> const& beneficios, int K, vector<int>& sol) {
    int n = puntos.size();
    vector<int> f(n + 1, 0);
    vector<bool> marcado(n + 1, false);

    int j = 0;

    for (int i = 1; i < n + 1; i++) {
        while (j < i && puntos[j] <= puntos[i - 1] - K) {
            j++;
        }

        f[i] = max(f[i - 1], beneficios[i - 1] + f[j]);
    }

    sol = vector<int>();

    int i = n;
    while (i > 0) {
        // no hemos construido
        if (f[i] == f[i - 1]) {
            i--;
        }
        else {
            sol.push_back(puntos[i - 1]);
            int j = i - 1;
            while (j > 0 && puntos[j - 1] > puntos[i - 1] - K) j--;
            i = j;
        }
    }

    reverse(sol.begin(), sol.end());

    return f[n];
}

bool resuelveCaso() {

    // leer los datos de la entrada
    int N, K;
    cin >> N >> K;

    if (!std::cin)  // fin de la entrada
        return false;

    int a;

    vector<int> puntos(N);
    for (int i = 0; i < N; i++) {
        cin >> a;
        puntos[i] = a;
    }

    vector<int> beneficiosPorArea(N);

    for (int i = 0; i < N; i++) {
        cin >> a;
        beneficiosPorArea[i] = a;
    }
    
    vector<int> sol;
    cout << resolver(puntos, beneficiosPorArea, K, sol) << '\n';

    for (int i = 0; i < sol.size(); i++) {
        cout << sol[i] << ' ';
    }

    cout << '\n';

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
