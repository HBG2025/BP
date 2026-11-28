#include <iostream>

using namespace std;

int main() {

    cout << "MOMENTO 1: Antes del bloque" << endl;

    // La variable numero todavia no ha sido declarada.
    cout << "La variable numero aun no existe." << endl;

    // Estas llaves {} crean un bloque anidado dentro de main().
    // Las variables declaradas aqui son locales a este bloque.
    {
        // numero es local a estas llaves {}.
        // Su tiempo de vida comienza con esta declaracion.
        int numero = 25;

        cout << "\nMOMENTO 2: Dentro del bloque" << endl;

        // La variable existe y podemos consultar su
        // valor y su direccion de memoria.
        cout << "Valor de numero: " << numero << endl;
        cout << "Direccion de numero: " << &numero << endl;

        numero = 50;

        cout << "Nuevo valor de numero: "
             << numero << endl;

        // Al cerrar estas llaves {}, termina el
        // tiempo de vida de la variable local numero.
    }

    cout << "\nMOMENTO 3: Fuera del bloque" << endl;

    cout << "Salimos de las llaves donde se declaro numero."
         << endl;

    // EXPERIMENTO:
    // 1. Ejecuta inicialmente el programa.
    // 2. Descomenta la siguiente instruccion.
    // 3. Intenta compilar nuevamente.
    //
    // El compilador debe generar un error porque
    // numero fue declarada dentro del bloque anterior
    // y su identificador no existe en este ambito.

    // cout << "Valor de numero: " << numero << endl;

    return 0;
}
