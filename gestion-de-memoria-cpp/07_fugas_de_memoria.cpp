#include <iostream>

using namespace std;

// Esta funcion permite salir por dos caminos diferentes.
// En ambos casos debe liberar la memoria reservada con new.
void procesar(int valor, bool salirAntes) {

    // Se reserva un entero en memoria dinamica.
    int* dato = new int(valor);

    cout << "Valor inicial: " << *dato << endl;

    if (salirAntes) {

        cout << "La funcion terminara anticipadamente."
             << endl;

        // Si regresaramos sin ejecutar delete,
        // perderiamos la unica direccion del objeto:
        // se produciria una fuga de memoria.
        delete dato;
        dato = nullptr;

        cout << "Memoria liberada antes de return."
             << endl;

        return;
    }

    // Este camino se ejecuta si no hay salida anticipada.
    *dato += 10;

    cout << "Valor modificado: " << *dato << endl;

    // Tambien debemos liberar en este camino.
    delete dato;
    dato = nullptr;

    cout << "Memoria liberada al finalizar." << endl;
}

int main() {

    cout << "CASO 1: Salida anticipada" << endl;
    procesar(20, true);

    cout << "\nCASO 2: Ejecucion completa" << endl;
    procesar(30, false);

    return 0;
}
