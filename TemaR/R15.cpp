/*@ <authors>
 *
 * MARP39 Alexandra Lenta
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
#include <algorithm>

/*@ <answer>

f(i, j) = maxima puntuacion conseguible al alinear los primeros i caracteres de
          la primera cadena con los primeros j caracteres de la segunda.

f(0, 0) = 0;

f(i, j) = max(si alineamos caracter i de la cadena 1 con un guion + f[i - 1, j], si alineamos
            caracter j de la cadena 2 con un guion + f[i, j - 1], si alineamos los 2 caracteres
            + f[i - 1, j - 1])

 @ </answer> */

// ================================================================
// Escribe el código completo de tu solución aquí debajo
// ================================================================
//@ <answer>


const int MATRIZ_SIZE = 5;

int indice(char c) {
    switch (c) {
        case 'A': return 0;
        case 'C': return 1;
        case 'G': return 2;
        case 'T': return 3;
        default:  return 4; // '-'
    }
}

int resolver(vector<vector<int>> const& matriz, pair<string, string> const& pares) {
    // vector<vector<int>> f(pares.first.size() + 1, vector<int>(pares.second.size() + 1, 0));

    int indiceGuion = indice('-');

    // for (int i = 1; i <= pares.first.size(); i++) {
    //     f[i][0] = f[i - 1][0] + matriz[indice(pares.first[i - 1])][indiceGuion];
    // }
    
    // for (int j = 1; j <= pares.second.size(); j++) {
    //     f[0][j] = f[0][j - 1] + matriz[indiceGuion][indice(pares.second[j - 1])];
    // }
    
    // for (int i = 1; i <= pares.first.size(); i++) {
    //     int indiceI = indice(pares.first[i - 1]);
    //     for (int j = 1; j <= pares.second.size(); j++) {
    //         int indiceJ = indice(pares.second[j - 1]);
    //         f[i][j] = max({
    //             matriz[indiceI][indiceGuion] + f[i - 1][j],
    //             matriz[indiceGuion][indiceJ] + f[i][j - 1],
    //             matriz[indiceI][indiceJ] + f[i - 1][j - 1]
    //         });
    //     }
    // }

    vector<int> anterior(pares.second.size() + 1);
    vector<int> actual(pares.second.size() + 1);

    // fila 0
    for (int j = 1; j <= pares.second.size(); j++) {
        anterior[j] = anterior[j - 1] + matriz[indiceGuion][indice(pares.second[j - 1])];
    }

    for (int i = 1; i <= pares.first.size(); i++) {
        int indiceI = indice(pares.first[i - 1]);
        actual[0] = anterior[0] + matriz[indiceI][indiceGuion];

        for (int j = 1; j <= pares.second.size(); j++) {
            int indiceJ = indice(pares.second[j - 1]);
            actual[j] = max({anterior[j] + matriz[indiceI][indiceGuion], 
                actual[j - 1] + matriz[indiceGuion][indiceJ],
                anterior[j - 1] + matriz[indiceI][indiceJ]
            });
        }
        swap(anterior, actual);

    }

    // return f[pares.first.size()][pares.second.size()];
    return anterior[pares.second.size()];
}


void resuelveCaso()
{
    vector<vector<int>> matriz(MATRIZ_SIZE, vector<int>(MATRIZ_SIZE));

    for (int i = 0; i < MATRIZ_SIZE; i++) {
        for (int j = 0; j < MATRIZ_SIZE; j++) {
            cin >> matriz[i][j];
        }
    }

    int pares;
    cin >> pares;
    vector<pair<string, string>> cadenas(pares);
    for (int i = 0; i < pares; i++) {
        cin >> cadenas[i].first;
        cin >> cadenas[i].second;
    }

    for (int i = 0; i < pares; i++) 
        cout << resolver(matriz, cadenas[i]) << '\n';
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