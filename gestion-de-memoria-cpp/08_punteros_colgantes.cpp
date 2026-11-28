#include <iostream>

using namespace std;

int main() {

    // nullptr indica que p no apunta a ningun objeto.
    int* p = nullptr;

    cout << "MOMENTO 1: Antes del bloque" << endl;

    {
        // numero es una variable local automatica.
        // Su vida termina al salir de estas llaves {}.
        int numero = 42;

        // Mientras numero vive, p puede apuntar a ella.
        p = &numero;

        cout << "\nMOMENTO 2: Dentro del bloque" << endl;
        cout << "Valor de numero: " << numero << endl;
        cout << "Valor consultado con *p: " << *p << endl;

        // Al finalizar el bloque, numero deja de existir.
    }

    cout << "\nMOMENTO 3: Fuera del bloque" << endl;
    cout << "La variable numero ya no existe." << endl;

    // Desreferenciar p en este punto seria incorrecto:
    // el objeto numero ya termino su tiempo de vida.
    // No ejecutamos ninguna lectura a traves de p.
    cout << "No se intenta acceder al objeto terminado."
         << endl;

    // Reemplazamos la direccion colgante por nullptr.
    p = nullptr;

    if (p == nullptr) {
        cout << "El puntero p se establecio en nullptr."
             << endl;
    }

    return 0;
}
