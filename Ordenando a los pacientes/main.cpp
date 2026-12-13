
/*@ <answer>
 *
 * Nombre y Apellidos:
 *
 *@ </answer> */

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#include "PriorityQueue.h" // propios o los de las estructuras de datos de clase

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 Modelamos cada paciente con su gravedad, su nombre y un contador 'turno' que
 registra el orden de llegada dentro del caso de prueba. Los almacenamos en
 una cola de prioridad de máximos ordenada primero por mayor gravedad y, en
 caso de empate, por menor 'turno' (quien llegó antes lleva más tiempo
 esperando).

 En cada evento 'I', leemos el nombre y la gravedad del paciente e insertamos
 el registro con su turno actual 'i'. En cada evento 'A', extraemos el paciente
 más prioritario de la cola, imprimimos su nombre y lo eliminamos de la espera.
 Al finalizar cada caso, escribimos "---".

 Coste en tiempo: para cada uno de los n eventos, insertar ('push') o extraer
 el máximo ('top' y 'pop') sobre la cola de prioridad cuesta O(log K), donde K
 es el número de pacientes en espera (K <= n). Por tanto, el coste temporal en
 el caso peor es O(n log n), siendo n el número de eventos del caso.

 Coste en espacio adicional: O(n) en el peor caso para almacenar los
 pacientes en el montículo de la cola de prioridad.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Paciente {
    int gravedad;
    string nombre;
    int turno;

    bool operator>(const Paciente& otro) const{
        if (gravedad == otro.gravedad)
        {
            return turno < otro.turno;
        }

        return gravedad > otro.gravedad;
    }
};



bool resuelveCaso() {

    // leer los datos de la entrada
    int n; cin >> n;

    if (n == 0)
        return false;

    PriorityQueue<Paciente, greater<Paciente>> pq;

    for (int i = 0; i < n; i++)
    {
        char tipo; cin >> tipo;

        if (tipo == 'A')
        {
            auto paciente = pq.top().nombre;
            pq.pop();

            cout << paciente << "\n";
        }
        else {
            string nombre;
            int gravedad;

            cin >> nombre >> gravedad;

            pq.push({gravedad, nombre, i});
        }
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
