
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

struct Registro {
    int id;
    int periodo;
    long long int siguiente;

    bool operator<(Registro const& otro) const {
        if (siguiente != otro.siguiente)
            return siguiente < otro.siguiente;
        return id < otro.id;
    }
};

bool resuelveCaso() {

    // leer los datos de la entrada
    int N; cin >> N;

    if (N == 0)
        return false;

    PriorityQueue<Registro> pq;

    for (int i = 0; i < N; ++i) {
        int id, periodo;
        cin >> id >> periodo;
        pq.push({ id, periodo, periodo });
    }
    
    int K;
    cin >> K;

    for (int i = 0; i < K; ++i) {
        Registro actual = pq.top();
        pq.pop();

        cout << actual.id << '\n';

        actual.siguiente += actual.periodo;
        pq.push(actual);
    }

    cout << "---\n";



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
