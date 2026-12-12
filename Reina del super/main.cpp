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

 Modelamos cada caja con su número identificador (id, de 1 a N) y el instante
 en el que quedará libre (libre_en, inicialmente 0). Insertamos las N cajas en
 una cola de prioridad de mínimos ordenada por menor libre_en y, en caso de
 empate, por menor id.

 Para cada uno de los C clientes, extraemos la caja más prioritaria, le
 sumamos el tiempo que tarda el cliente y la reinsertamos en la cola. Al
 terminar con los C clientes, la caja que ocupará Ismael es la que esté en la
 cima de la cola (pq.top().id).

 Coste en tiempo: inicializar e insertar las N cajas cuesta O(N log N), y
 atender a cada uno de los C clientes realiza una extracción y una reinserción
 en O(log N). Por tanto, el coste temporal por caso es O((N + C) log N),
 donde N es el número de cajas y C el número de clientes.

 Coste en espacio adicional: O(N) para almacenar las N cajas en el montículo.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Caja {
    int id;
    long long int libre_en;

    bool operator<(Caja const& otra) const {
        if (libre_en != otra.libre_en)
            return libre_en < otra.libre_en;
        return id < otra.id;
    }
};

bool resuelveCaso() {

    // leer los datos de la entrada
    int N, C;
    cin >> N >> C;

    if (N == 0 && C == 0)
        return false;

    PriorityQueue<Caja> pq;
    for (int i = 1; i <= N; ++i) {
        pq.push({ i, 0 });
    }

    for (int i = 0; i < C; ++i) {
        long long int duracion;
        cin >> duracion;

        Caja caja = pq.top();
        pq.pop();
        caja.libre_en += duracion;
        pq.push(caja);
    }

    cout << pq.top().id << '\n';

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
