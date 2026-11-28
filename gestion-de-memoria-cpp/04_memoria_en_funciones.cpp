#include <iostream>

using namespace std;

// Esta funcion reserva memoria dinamica para un entero
// y devuelve su direccion a la funcion que la llamo.
int* crearEntero(int valor) {

    // numeroLocal es una variable local automatica.
    // Su tiempo de vida termina cuando finaliza la funcion.
    int numeroLocal = 10;

    // punteroLocal tambien es una variable local automatica.
    // Sin embargo, new crea un entero en memoria dinamica,
    // cuyo tiempo de vida no depende del de punteroLocal.
    int* punteroLocal = new int(valor);

    cout << "DENTRO DE crearEntero()" << endl;

    cout << "Valor de numeroLocal: "
         << numeroLocal << endl;

    cout << "Direccion de numeroLocal: "
         << &numeroLocal << endl;

    // &punteroLocal es la direccion del propio puntero.
    cout << "Direccion del puntero local: "
         << &punteroLocal << endl;

    // punteroLocal contiene la direccion del entero
    // reservado mediante new.
    cout << "Direccion del entero dinamico: "
         << punteroLocal << endl;

    cout << "Valor del entero dinamico: "
         << *punteroLocal << endl;

    // La funcion devuelve una COPIA de la direccion
    // almacenada en punteroLocal.
    //
    // Al terminar la funcion, numeroLocal y punteroLocal
    // dejan de existir, pero el entero creado mediante
    // new sigue existiendo.
    return punteroLocal;
}

int main() {

    cout << "MOMENTO 1: Antes de llamar a la funcion"
         << endl;

    // nullptr indica que punteroMain no apunta
    // inicialmente a ningun objeto.
    int* punteroMain = nullptr;

    cout << "\nMOMENTO 2: Llamada a la funcion"
         << endl;

    // Recibimos la direccion del entero reservado
    // dinamicamente dentro de crearEntero().
    punteroMain = crearEntero(25);

    cout << "\nMOMENTO 3: Despues de terminar la funcion"
         << endl;

    // Aunque las variables locales de crearEntero()
    // ya no existen, el entero dinamico sigue existiendo.
    cout << "Direccion recibida: "
         << punteroMain << endl;

    cout << "Valor almacenado: "
         << *punteroMain << endl;

    // Podemos modificar el entero desde main().
    *punteroMain = 100;

    cout << "Nuevo valor: "
         << *punteroMain << endl;

    cout << "\nMOMENTO 4: Liberacion de memoria"
         << endl;

    // Liberamos el entero reservado con new.
    delete punteroMain;

    // nullptr indica que el puntero ya no apunta
    // a ningun objeto.
    punteroMain = nullptr;

    cout << "Memoria dinamica liberada." << endl;

    return 0;
}
