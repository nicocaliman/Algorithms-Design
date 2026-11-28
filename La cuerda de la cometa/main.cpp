
/*@ <answer>
 *
 * Nombre y Apellidos: Nicolae Gabriel Caliman
 *
 *@ </answer> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*@ <answer>

¿Qué pide el ejercicio?: Dados N cordeles (cada uno con su longitud l_i y su
coste c_i) y una longitud objetivo L, hay que determinar si es posible formar
una cuerda de longitud exacta L uniendo un subconjunto de esos cordeles (sin
repetir cordeles ni cortarlos). En caso afirmativo, se pide el número total
de formas distintas de conseguirlo, el mínimo número de cordeles necesarios
y el mínimo coste posible. Es una variante del problema de la mochila 0/1:
los cordeles son los objetos y la longitud L es la capacidad exacta.

Definición de las funciones recursivas (con 0 <= i <= N y 0 <= j <= L):
- formas(i, j) = número de formas distintas de formar una cuerda de longitud
  exacta j utilizando un subconjunto de los cordeles 1..i.
- cordeles(i, j) = mínimo número de cordeles de entre 1..i necesarios para
  formar una cuerda de longitud exacta j (+Inf si no es posible).
- coste(i, j) = mínimo coste para formar una cuerda de longitud exacta j
  utilizando un subconjunto de los cordeles 1..i (+Inf si no es posible).

Llamada inicial: formas(N, L), cordeles(N, L) y coste(N, L), considerando
los N cordeles y la longitud objetivo L.

Ecuaciones de la recurrencia:
- Casos base (i = 0, sin cordeles):
  formas(0, 0) = 1;   formas(0, j) = 0 para 1 <= j <= L
  cordeles(0, 0) = 0; cordeles(0, j) = +Inf para 1 <= j <= L
  coste(0, 0) = 0;    coste(0, j) = +Inf para 1 <= j <= L

- Casos recursivos (1 <= i <= N, 0 <= j <= L):
  Si l_i > j (el cordel i no cabe):
    formas(i, j) = formas(i - 1, j)
    cordeles(i, j) = cordeles(i - 1, j)
    coste(i, j) = coste(i - 1, j)
  Si l_i <= j (decidimos no usar el cordel i o usarlo una vez):
    formas(i, j) = formas(i - 1, j) + formas(i - 1, j - l_i)
    cordeles(i, j) = min(cordeles(i - 1, j), cordeles(i - 1, j - l_i) + 1)
    coste(i, j) = min(coste(i - 1, j), coste(i - 1, j - l_i) + c_i)

Forma de la matriz y variante utilizada: Cada tabla conceptual tiene N + 1
filas (cordeles) y L + 1 columnas (longitudes). Usamos programación dinámica
ascendente. Como cada fila i solo depende de la fila anterior i - 1 (en las
columnas j y j - l_i) y el problema no pide reconstruir los cordeles elegidos,
reducimos el espacio a tres vectores unidimensionales de tamaño L + 1
recorriendo las columnas de derecha a izquierda (desde j = L hasta l_i) para
no sobrescribir los valores de la fila anterior antes de utilizarlos. Si al
terminar cordeles[L] == +Inf, la longitud L no es alcanzable y se imprime NO.

Coste en tiempo: O(N * L), ya que se recorren N cordeles y para cada uno se
actualizan a lo sumo L + 1 posiciones en tiempo constante O(1).
Coste en espacio adicional: O(L), gracias a la reducción de las tres tablas
bidimensionales a tres vectores de tamaño L + 1 (más O(N) para almacenar los
cordeles de entrada).

 @ </answer> */


#include <limits>

class EntInf {
    int num;
public:
    static const int _intInf = 1000000000;

    EntInf(int n = 0) : num(n) {}

    EntInf operator+(EntInf const& b) const {
        if (num == _intInf || b.num == _intInf || num >= (_intInf - b.num))
            return _intInf;
        else return num + b.num;
    }

    bool operator==(EntInf const& b) const {
        return num == b.num;
    }

    bool operator!=(EntInf const& b) const {
        return !(*this == b);
    }

    bool operator<(EntInf const& b) const {
        if (num == _intInf) return false;
        else if (b.num == _intInf) return true;
        else return num < b.num;
    }

    bool operator>(EntInf const& b) const {
        return b < *this;
    }

    void print(std::ostream& out = std::cout) const {
        if (num == _intInf) out << "+Inf";
        else out << num;
    }
};

const EntInf Infinito(EntInf::_intInf);

inline std::ostream& operator<<(std::ostream& out, EntInf const& e) {
    e.print(out);
    return out;
}

#include <vector>
#include <ostream>

template <typename Object>
class Matriz {
public:
    // crea una matriz con fils filas y cols columnas,
    // con todas sus celdas inicializadas al valor e
    Matriz(int fils = 0, int cols = 0, Object e = Object()) : datos(fils, std::vector<Object>(cols, e)) {}

    // operadores para poder utilizar notación M[i][j]
    std::vector<Object> const& operator[](int f) const {
        return datos[f];
    }

    std::vector<Object>& operator[](int f) {
        return datos[f];
    }

    // Métodos que lanzan una excepción si la posición no existe
    Object const& at(int f, int c) const {
        return datos.at(f).at(c);
    }

    Object& at(int f, int c) {
        return datos.at(f).at(c);
    }

    int numfils() const { return datos.size(); }

    int numcols() const { return numfils() > 0 ? datos[0].size() : 0; }

    bool posCorrecta(int f, int c) const {
        return 0 <= f && f < numfils() && 0 <= c && c < numcols();
    }

private:
    std::vector<std::vector<Object>> datos;
};

//Escritura de la Matriz
template <typename Object>
inline std::ostream& operator<<(std::ostream& out, Matriz<Object> const& m) {
    for (int i = 0; i < m.numfils(); ++i) {
        for (int j = 0; j < m.numcols(); ++j) {
            out << m[i][j] << ' ';
        }
        out << '\n';
    }
    return out;
}

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

void resuelveCaso() {

    // leer los datos de la entrada
    int N, L;
    cin >> N >> L;
    
    
    // resolver el caso posiblemente llamando a otras funciones
    vector<pair<int, int>> cordeles(N);

    for (int i = 0; i < N; i++)
    {
        cin >> cordeles[i].first >> cordeles[i].second;
    }
        
    int n = cordeles.size();
    vector<EntInf> cordelesNecesarios(L + 1, Infinito);
    vector<EntInf> coste(L + 1, Infinito);
    vector<long long> formas(L+1,0);
    
    cordelesNecesarios[0] = 0;
    coste[0] = 0;
    formas[0] = 1;
    // calcular la matriz sobre el propio vector
    for (int i = 1; i <= n; ++i) {
        for (int j = L; j >= cordeles[i-1].first; --j) 
        {
            cordelesNecesarios[j] = min(cordelesNecesarios[j], cordelesNecesarios[j - cordeles[i-1].first] + 1);
            formas[j] = formas[j] + formas[j-cordeles[i-1].first];
            coste[j] = min(coste[j], coste[j - cordeles[i - 1].first] + cordeles[i - 1].second);
        }
    }

    if (cordelesNecesarios[L] == Infinito)
    {
        cout << "NO\n";
    }
    else
    {
        cout << "SI " << formas[L] << " " << cordelesNecesarios[L] << " " << coste[L] << '\n';
    }
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}
