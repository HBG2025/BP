#include <iostream>

using namespace std;

// int*& significa: referencia a un puntero a int.
// La referencia permite modificar el puntero original
// declarado en main(), no solo una copia de su direccion.
void liberarArreglo(int*& datos) {

    // Si el puntero ya es nulo, no hay arreglo que liberar.
    if (datos == nullptr) {
        cout << "No hay memoria dinamica por liberar." << endl;
        return;
    }

    // El arreglo se creo mediante new[].
    // Por eso utilizamos delete[] y no delete.
    delete[] datos;

    // Como datos es una referencia al puntero de main(),
    // esta asignacion tambien cambia el puntero original.
    datos = nullptr;

    cout << "Arreglo liberado y puntero asignado a nullptr."
         << endl;
}

int main() {

    const int cantidad = 3;

    // Se crea un arreglo dinamico de tres enteros.
    int* valores = new int[cantidad]{5, 10, 15};

    cout << "ANTES DE LIBERAR" << endl;

    for (int i = 0; i < cantidad; i++) {
        cout << "valores[" << i << "] = "
             << valores[i] << endl;
    }

    // Enviamos el puntero por referencia.
    // La funcion libera el arreglo y modifica valores.
    liberarArreglo(valores);

    cout << "\nDESPUES DE LIBERAR" << endl;

    if (valores == nullptr) {
        cout << "El puntero valores es nullptr." << endl;
    }

    // Una nueva llamada no intenta liberar dos veces
    // el arreglo, pues la funcion detecta nullptr.
    liberarArreglo(valores);

    return 0;
}
