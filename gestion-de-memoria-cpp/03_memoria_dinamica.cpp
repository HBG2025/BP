#include <iostream>

using namespace std;

int main() {

    // p es una variable local de tipo puntero.
    // Se declara fuera del bloque anidado para
    // poder utilizarla antes y despues de este.
    //
    // nullptr representa un puntero nulo, es decir,
    // un puntero que no apunta a ningun objeto.
    // No reserva memoria dinamica.
    int* p = nullptr;

    cout << "MOMENTO 1: Antes del bloque" << endl;

    // Todavia no hemos reservado memoria dinamica.
    cout << "Valor del puntero p: " << p << endl;

    // Comienza un bloque anidado dentro de main().
    {
        cout << "\nMOMENTO 2: Dentro del bloque" << endl;

        // new reserva memoria dinamicamente para un int.
        // Inicializa el entero con el valor 25 y
        // devuelve su direccion de memoria.
        p = new int(25);

        // p almacena la direccion de la memoria reservada.
        // *p permite acceder al valor almacenado alli.
        cout << "Direccion almacenada en p: " << p << endl;
        cout << "Valor almacenado: " << *p << endl;

        // Modificamos el entero reservado dinamicamente.
        *p = 50;

        cout << "Nuevo valor: " << *p << endl;

        // Al salir de estas llaves {}, la memoria
        // reservada mediante new NO se libera.
    }

    cout << "\nMOMENTO 3: Fuera del bloque" << endl;

    // Aunque salimos del bloque anterior, el entero
    // creado mediante new continua existiendo.
    // Podemos acceder a el utilizando el puntero p.
    cout << "Direccion almacenada en p: " << p << endl;
    cout << "Valor almacenado: " << *p << endl;

    cout << "\nMOMENTO 4: Liberacion de memoria" << endl;

    // delete termina el tiempo de vida del entero
    // creado con new y libera su almacenamiento.
    delete p;

    // Despues de delete, p conserva una direccion
    // que ya no debe utilizarse para acceder al entero.
    //
    // Asignamos nullptr para indicar que p es un
    // puntero nulo y ya no apunta a ningun objeto.
    // Esto evita utilizar accidentalmente la direccion
    // de la memoria que acabamos de liberar.
    p = nullptr;

    cout << "La memoria dinamica fue liberada." << endl;

    // Verificamos que p es un puntero nulo y, por tanto,
    // no apunta al entero que habiamos creado.
    if (p == nullptr) {
        cout << "El puntero p ahora es nullptr." << endl;
    }

    return 0;
}
