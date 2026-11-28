#include <iostream>

using namespace std;

int main() {

    // Reservamos UN entero en memoria dinamica.
    int* original = new int(75);

    // copia recibe la misma direccion que original.
    // NO se reserva otro entero ni se copia su valor.
    int* copia = original;

    cout << "ANTES DE LIBERAR" << endl;
    cout << "Valor mediante original: "
         << *original << endl;
    cout << "Valor mediante copia: "
         << *copia << endl;
    cout << "Ambos punteros consultan el mismo objeto."
         << endl;

    // Se libera el entero al que apuntaban ambos.
    delete original;

    // Asignar nullptr a original no modifica copia.
    original = nullptr;

    cout << "\nDESPUES DE LIBERAR" << endl;
    cout << "El entero dinamico ya no existe." << endl;

    if (original == nullptr) {
        cout << "original es nullptr." << endl;
    }

    // copia conserva una direccion colgante.
    // NO se debe hacer *copia ni delete copia.
    // Ambas acciones intentarian utilizar el objeto
    // cuyo tiempo de vida ya termino.
    cout << "La copia no debe utilizarse para acceder "
         << "al entero." << endl;

    // Neutralizamos la copia sin desreferenciarla.
    copia = nullptr;

    cout << "Ambos punteros se dejaron en nullptr."
         << endl;

    return 0;
}
