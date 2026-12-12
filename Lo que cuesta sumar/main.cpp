
/*@ <answer>
 *
 * Nombre y Apellidos:
 *
 *@ </answer> */

#include <iostream>
#include <fstream>

using namespace std;

#include "PriorityQueue.h" // propios o los de las estructuras de datos de clase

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
    int N; cin >> N;

    if (N == 0)
        return false;

    PriorityQueue<long long int> pq;

    for (int i = 0; i < N; ++i) {
        long long int elem;
        cin >> elem;
        pq.push(elem);
    }

    long long int esfuerzoTotal = 0;

    while (pq.size() > 1) {
        long long int a = pq.top();
        pq.pop();
        long long int b = pq.top();
        pq.pop();

        long long int suma = a + b;
        esfuerzoTotal += suma;
        pq.push(suma);
    }

    cout << esfuerzoTotal << '\n';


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
