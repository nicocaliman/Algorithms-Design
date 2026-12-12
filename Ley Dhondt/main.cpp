/*@ <answer>
 *
 * Nombre y Apellidos:
 *
 *@ </answer> */

#include <iostream>
#include <fstream>
#include <vector>
#include <functional>

using namespace std;

#include "PriorityQueue.h" // propios o los de las estructuras de datos de clase

/*@ <answer>

 Modelamos cada candidatura con su índice de entrada (idx), su número de votos
 (votos) y los escaños asignados hasta el momento (escanos, inicialmente 0).
 Insertamos las C candidaturas en una cola de prioridad de máximos ordenada
 según la regla D'Hondt: mayor coeficiente votos / (1 + escanos), evaluado
 mediante multiplicación cruzada para evitar errores de coma flotante; en caso
 de empate, mayor número de votos; y si también empatan a votos, menor índice.

 En cada uno de los N escaños a repartir, extraemos la candidatura más
 prioritaria, le asignamos un escaño (actualizando tanto su registro en la
 cola como el vector de resultado) y la volvemos a insertar en la cola. Al
 terminar, mostramos los escaños finales de cada candidatura en su orden
 original.

 Coste en tiempo: insertar las C candidaturas cuesta O(C log C) y cada uno de
 los N escaños realiza una extracción y una reinserción en O(log C). Por
 tanto, el coste temporal por caso es O((C + N) log C), donde C es el número
 de candidaturas y N el número de escaños.

 Coste en espacio adicional: O(C) para el montículo de la cola de prioridad y
 el vector de escaños asignados.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Candidatura {
    int idx;
    long long int votos;
    long long int escanos;

    bool operator>(Candidatura const& otra) const {
        long long int prodA = votos * (1 + otra.escanos);
        long long int prodB = otra.votos * (1 + escanos);
        if (prodA != prodB)
            return prodA > prodB;
        if (votos != otra.votos)
            return votos > otra.votos;
        return idx < otra.idx;
    }
};

bool resuelveCaso() {

    // leer los datos de la entrada
    int C, N;
    cin >> C >> N;

    if (C == 0 && N == 0)
        return false;

    PriorityQueue<Candidatura, greater<Candidatura>> pq;
    for (int i = 0; i < C; ++i) {
        long long int v;
        cin >> v;
        pq.push({ i, v, 0 });
    }

    vector<long long int> resultado(C, 0);

    for (int e = 0; e < N; ++e) {
        Candidatura ganadora = pq.top();
        pq.pop();

        ganadora.escanos += 1;
        resultado[ganadora.idx] += 1;

        pq.push(ganadora);
    }

    for (int i = 0; i < C; ++i) {
        if (i > 0) cout << ' ';
        cout << resultado[i];
    }
    cout << '\n';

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
