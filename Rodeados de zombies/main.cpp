
/*@ <answer>
 *
 * Nombre y Apellidos:
 *
 *@ </answer> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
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

bool resuelveCaso() {

    // leer los datos de la entrada
    int numZombies; cin >> numZombies;

    if (!std::cin)  // fin de la entrada
        return false;

    vector<pair<int, int>> zombies(numZombies);

    //leemos distancias
    for (int i = 0; i < numZombies; i++)
    {
        cin >> zombies[i].first;
    }

    //leemos velocidades
    for (int i = 0; i < numZombies; i++)
    {
        cin >> zombies[i].second;
    }

    vector<int> tiempos(numZombies);

    for (int i = 0; i < numZombies; i++)
    {
        tiempos[i] = (zombies[i].first-1) / zombies[i].second;
    }

    sort(tiempos.begin(), tiempos.end());

    int zombiesMuertos = 0;
    int segundo = 0;

    for (int i = 0; i < numZombies; i++)
    {
        if (segundo <= tiempos[i])
        {
            zombiesMuertos++;
            segundo++;
        }
        else
        {
            break;
        }
    }

    cout << zombiesMuertos << "\n";

    return true;
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (resuelveCaso());

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}
