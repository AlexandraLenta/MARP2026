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


 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

// O((B + K) log B), donde B es el numero de baterias y K es el numero de vueltas del while
// para una bateria de duracion d, admite como mucho d/Z cargas, asi que K no supera
// la suma d/Z de B + R baterias.
vector<pair<int, int>> resolver(vector<pair<int, int>> const& baterias, vector<pair<int, int>> const& bateriasRep, int Z, int T) {
    // first: tiempo, second: id
    priority_queue<pair<int, int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    vector<pair<int, int>> copyBat = baterias;

    for (pair<int, int> a : baterias) { // O(B * logB)
        pq.push(a);
    }

    pair<int, int> bat = {0, 0};
    int repId = 0;

    while (!pq.empty() && pq.top().first <= T) { // O(max(B, T))
        bat = pq.top(); pq.pop(); // O(log(B))

        int newTime = copyBat[bat.second - 1].first - Z;
        copyBat[bat.second - 1].first = newTime;

        if (newTime <= 0) {
            if (repId < bateriasRep.size()) {
                pq.push({bateriasRep[repId].first + bat.first, bateriasRep[repId].second});
                copyBat.push_back(bateriasRep[repId]);
                repId++;
            }
        }
        else {
            pq.push({bat.first + newTime, bat.second}); // O(log B)
        }
    }

    vector<pair<int, int>> sol;

    while (!pq.empty()) { // O(log B)
        bat = pq.top(); pq.pop();

        sol.push_back(bat);
    }

    return sol;
}

bool resuelveCaso()
{
    int B;
    cin >> B;

    if (!std::cin) // fin de la entrada
        return false;

    int a;
    vector<pair<int, int>> baterias(B);
    for (int i = 1; i <= B; i++) {
        cin >> a;
        baterias[i - 1] = {a, i};
    }

    int R;
    cin >> R;

    vector<pair<int, int>> bateriasRep(R);
    for (int i = 1; i <= R; i++) {
        cin >> a;
        bateriasRep[i - 1] = {a, B + i};
    }

    int Z, T;
    cin >> Z >> T;

    vector<pair<int, int>> sol = resolver(baterias, bateriasRep, Z, T);

    if (sol.empty()) {
        cout << "ABANDONEN INMEDIATAMENTE LA BASE\n";
    }
    else {
        if (sol.size() < B) {
            cout << "FALLO EN EL SISTEMA\n";
            
        }
        else {
            cout << "CORRECTO\n";
        }

        for (pair<int, int> s : sol) {
            cout << s.second << ' ' << s.first << '\n';
        }
    }

    cout << "---\n";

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
