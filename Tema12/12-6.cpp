
/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
#include "Matriz.h"
#include <limits>

/*@ <answer>

f[i][j] = tiempo minimo que lleva concatenar los documentos di ... dj

f[i][j] = min for k, i <= k <= j - 1 (f[i][k] + f[k + 1][j]) 
            + (suma del intervalo i ... j)

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>

int resolver(vector<int> const &docs, vector<int> const& sumaPrimeros)
{
    int n = docs.size();

    Matriz<int> f(n + 1, n + 1, 0);
    
    for (int d = 1; d <= n - 1; d++)
    {
        for (int i = 1; i <= n - d; i++)
        {
            int j = i + d;
            f[i][j] = numeric_limits<int>::max();

            for (int k = i; k <= j - 1; k++) {
                int temp = f[i][k] + f[k + 1][j];
                if (temp < f[i][j]) {
                    f[i][j] = temp;
                }
            }

            f[i][j] += sumaPrimeros[j] - sumaPrimeros[i - 1];
        }
    }

    return f[1][n];
}

bool resuelveCaso()
{

    int n;
    cin >> n;

    if (n == 0)
        return false;

    int a;
    vector<int> docs(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a;
        docs[i] = a;
    }

    vector<int> sumaPrimeros(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        sumaPrimeros[i] = sumaPrimeros[i - 1] + docs[i - 1];
    }

    cout << resolver(docs, sumaPrimeros) << '\n';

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
