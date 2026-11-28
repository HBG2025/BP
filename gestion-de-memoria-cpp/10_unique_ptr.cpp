#include <iostream>
#include <memory>

using namespace std;

int main() {

    cout << "MOMENTO 1: Antes del bloque" << endl;

    {
        cout << "\nMOMENTO 2: Dentro del bloque"
             << endl;

        // make_unique crea un entero dinamico con valor 25.
        // unique_ptr es el propietario exclusivo del entero.
        // Su destructor liberara el recurso automaticamente.
        unique_ptr<int> numero = make_unique<int>(25);

        // El operador * permite consultar el entero.
        cout << "Valor inicial del entero: "
             << *numero << endl;

        // get() devuelve la direccion almacenada,
        // pero NO transfiere la propiedad del recurso.
        cout << "Direccion del entero: "
             << numero.get() << endl;

        // Modificamos el valor del objeto dinamico.
        *numero = 50;

        cout << "Valor modificado: "
             << *numero << endl;

        // Al terminar las llaves, numero deja de existir.
        // Su destructor libera el entero automaticamente:
        // no necesitamos escribir delete.
    }

    cout << "\nMOMENTO 3: Fuera del bloque" << endl;
    cout << "Al terminar el bloque, unique_ptr "
         << "libero el entero." << endl;

    return 0;
}
