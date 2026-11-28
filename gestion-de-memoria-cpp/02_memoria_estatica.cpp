#include <iostream>

using namespace std;

void observarMemoria() {

    // contadorLocal es una variable local automatica.
    // Se crea e inicializa cada vez que se ejecuta
    // esta parte de la funcion.
    // Su tiempo de vida termina al salir de la funcion.
    int contadorLocal = 0;

    // contadorEstatico tambien es local a esta funcion,
    // pero tiene duracion de almacenamiento estatica.
    // Se inicializa una sola vez y conserva su valor
    // entre las diferentes llamadas a la funcion.
    static int contadorEstatico = 0;

    cout << "Antes de incrementar:" << endl;
    cout << "contadorLocal = " << contadorLocal << endl;
    cout << "contadorEstatico = " << contadorEstatico << endl;

    // Incrementamos las dos variables.
    contadorLocal++;
    contadorEstatico++;

    cout << "Despues de incrementar:" << endl;
    cout << "contadorLocal = " << contadorLocal << endl;
    cout << "contadorEstatico = " << contadorEstatico << endl;

    // Al terminar la funcion:
    // - contadorLocal deja de existir.
    // - contadorEstatico conserva su valor.
}

int main() {

    cout << "PRIMERA LLAMADA" << endl;
    observarMemoria();

    cout << "\nSEGUNDA LLAMADA" << endl;
    observarMemoria();

    cout << "\nTERCERA LLAMADA" << endl;
    observarMemoria();

    return 0;
}
