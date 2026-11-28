#include <iostream>

using namespace std;

int main() {

    int cantidad;

    // El usuario decide cuantos elementos tendra el arreglo
    // durante la ejecucion del programa.
    cout << "Cantidad de elementos (1 a 10): ";
    cin >> cantidad;

    // Verificamos que la cantidad sea valida.
    if (!cin || cantidad < 1 || cantidad > 10) {
        cout << "Cantidad no valida." << endl;
        return 1;
    }

    // datos es una variable local de tipo puntero a int.
    //
    // new[] reserva memoria dinamica para 'cantidad'
    // elementos consecutivos de tipo int.
    //
    // Las llaves {} inicializan todos los elementos en cero.
    //
    // new[] devuelve la direccion del primer elemento,
    // que queda almacenada en el puntero datos.
    int* datos = new int[cantidad]{};

    cout << "\nMOMENTO 1: Memoria reservada" << endl;

    cout << "Direccion del primer elemento: "
         << datos << endl;

    // Recorremos el arreglo para comprobar que todos
    // sus elementos fueron inicializados en cero.
    for (int i = 0; i < cantidad; i++) {

        cout << "datos[" << i << "] = "
             << datos[i] << endl;
    }

    cout << "\nMOMENTO 2: Modificacion del arreglo" << endl;

    // Almacenamos valores en las posiciones del arreglo.
    // datos[i] permite acceder al elemento de indice i.
    //
    // Como estudiamos en punteros:
    // datos[i] es equivalente a *(datos + i).
    for (int i = 0; i < cantidad; i++) {

        datos[i] = (i + 1) * 10;
    }

    // Mostramos las direcciones y los valores almacenados.
    // &datos[i] obtiene la direccion de cada elemento.
    for (int i = 0; i < cantidad; i++) {

        cout << "Direccion de datos[" << i << "]: "
             << &datos[i]
             << " | Valor: " << datos[i] << endl;
    }

    cout << "\nMOMENTO 3: Liberacion de memoria" << endl;

    // Como reservamos un arreglo con new[],
    // debemos liberar su memoria mediante delete[].
    //
    // Esto termina la vida de sus elementos y
    // libera el almacenamiento reservado.
    delete[] datos;

    // Asignamos nullptr porque el arreglo ya no existe.
    // nullptr indica que datos no apunta a ningun objeto.
    datos = nullptr;

    cout << "Memoria del arreglo liberada." << endl;

    return 0;
}
