# Gestión de memoria en C++

Tutorial práctico para estudiantes de programación. Este recorrido continúa el estudio previo de **punteros y referencias**. Se trabajan los conceptos de ámbito, tiempo de vida, duración de almacenamiento, reserva y liberación de memoria dinámica, errores frecuentes y una alternativa moderna para administrar recursos.

**Metodología:** cada ejemplo es un programa C++ independiente con su propio `main()`. Lee los comentarios, compila el archivo, observa la ejecución y prepara las respuestas a las preguntas de comprensión. La revisión se realizará en la fecha indicada por el docente.

## Requisitos

- Visual Studio Code con un compilador de C++ (por ejemplo, G++).
- Compilar con **C++17** para ejecutar todos los programas, incluido el ejemplo 10.
- Conocimientos previos de variables, funciones, arreglos, punteros, referencias y operadores `&` y `*`.

## Cómo compilar y ejecutar

Desde la terminal integrada de VS Code, dentro de esta carpeta:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic 01_memoria_automatica.cpp -o ejemplo
./ejemplo
```

Para otro ejemplo cambia el nombre del archivo `.cpp`. En Windows, el ejecutable suele llamarse `ejemplo.exe` y puedes ejecutarlo como `./ejemplo.exe` o `\.\ejemplo.exe` según la terminal. **No compiles todos los `.cpp` juntos**: cada uno contiene su propia función `main()`.

Las direcciones impresas y la forma de mostrar un puntero nulo dependen del compilador, del sistema y de la ejecución. Los ejemplos ilustran relaciones entre objetos, no direcciones físicas fijas. La memoria automática suele asociarse a la *pila* (*stack*) y la dinámica al *montículo* (*heap*), pero el estándar de C++ no impone esas regiones físicas particulares.

## Ruta de estudio

| N.º | Archivo | Concepto principal |
|---:|---|---|
| 1 | [`01_memoria_automatica.cpp`](./01_memoria_automatica.cpp) | Tiempo de vida y ámbito de una variable local |
| 2 | [`02_memoria_estatica.cpp`](./02_memoria_estatica.cpp) | Variables locales automáticas y estáticas |
| 3 | [`03_memoria_dinamica.cpp`](./03_memoria_dinamica.cpp) | Reserva y liberación de memoria dinámica con `new` y `delete` |
| 4 | [`04_memoria_en_funciones.cpp`](./04_memoria_en_funciones.cpp) | Memoria automática y dinámica dentro de funciones |
| 5 | [`05_arreglo_dinamico.cpp`](./05_arreglo_dinamico.cpp) | Reserva dinámica de arreglos mediante `new[]` |
| 6 | [`06_liberar_arreglo_en_funcion.cpp`](./06_liberar_arreglo_en_funcion.cpp) | Liberar un arreglo desde una función mediante referencia al puntero |
| 7 | [`07_fugas_de_memoria.cpp`](./07_fugas_de_memoria.cpp) | Fugas de memoria y salidas anticipadas |
| 8 | [`08_punteros_colgantes.cpp`](./08_punteros_colgantes.cpp) | Punteros colgantes al finalizar un bloque |
| 9 | [`09_uso_despues_de_liberar.cpp`](./09_uso_despues_de_liberar.cpp) | Uso después de liberar y copias de punteros |
| 10 | [`10_unique_ptr.cpp`](./10_unique_ptr.cpp) | Administración automática con `std::unique_ptr` |

## Reglas importantes

1. `new` se empareja con `delete` y `new[]` con `delete[]`.
2. La vida del puntero **no es necesariamente** la vida del objeto al que apunta.
3. `nullptr` indica que un puntero es nulo, pero **no libera** la memoria previamente reservada.
4. Nunca desreferencies un puntero colgante ni uno nulo; no liberes dos veces el mismo objeto.
5. En código C++ moderno, prefiere objetos con propiedad clara como `std::unique_ptr` y contenedores como `std::vector` cuando corresponda; el uso manual de `new`/`delete` aquí tiene una finalidad didáctica.

---
## Ejemplo 1. Tiempo de vida y ámbito de una variable local

**Archivo:** [`01_memoria_automatica.cpp`](./01_memoria_automatica.cpp)

**Objetivo:** Comprobar que el identificador de una variable local deja de estar disponible fuera de las llaves `{ }` donde se declara.

### Código completo

```cpp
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
```

### Salida orientativa

```text
MOMENTO 1: Antes del bloque
La variable numero aun no existe.

MOMENTO 2: Dentro del bloque
Valor de numero: 25
Direccion de numero: (direccion dependiente de la ejecucion)
Nuevo valor de numero: 50

MOMENTO 3: Fuera del bloque
Salimos de las llaves donde se declaro numero.
```

### Explicación

Las llaves de un bloque anidado delimitan el **ámbito** de `numero`. La variable puede utilizarse dentro de ese bloque, pero no fuera.

El error al descomentar `cout` demuestra una regla de ámbito. Por las reglas de C++, además, sabemos que el tiempo de vida de ese objeto automático termina al salir del bloque. **No significa que los bytes de RAM hayan sido borrados físicamente**.

### Experimento o comprobación

**Prueba de compilación acordada:** ejecuta el programa, descomenta la instrucción final que consulta `numero` y vuelve a compilar. Observa y explica el diagnóstico del compilador.

### Preguntas de comprensión

1. ¿En qué instrucción comienza el tiempo de vida de `numero` y en qué punto termina?
2. ¿Por qué podemos imprimir `&numero` dentro del bloque, pero no fuera?
3. ¿Qué error aparece al descomentar el último `cout` y volver a compilar? Explica la causa.
4. ¿Es correcto afirmar que el programa borra los bytes de RAM al cerrar las llaves? Justifica.

---

## Ejemplo 2. Variables locales automáticas y estáticas

**Archivo:** [`02_memoria_estatica.cpp`](./02_memoria_estatica.cpp)

**Objetivo:** Comparar variables que son locales a una función, pero poseen diferentes duraciones de almacenamiento.

### Código completo

```cpp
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
```

### Salida orientativa

```text
PRIMERA LLAMADA
Antes de incrementar:
contadorLocal = 0
contadorEstatico = 0
Despues de incrementar:
contadorLocal = 1
contadorEstatico = 1

SEGUNDA LLAMADA
Antes de incrementar:
contadorLocal = 0
contadorEstatico = 1
Despues de incrementar:
contadorLocal = 1
contadorEstatico = 2

TERCERA LLAMADA
Antes de incrementar:
contadorLocal = 0
contadorEstatico = 2
Despues de incrementar:
contadorLocal = 1
contadorEstatico = 3
```

### Explicación

`contadorLocal` se inicializa en cada llamada y deja de existir al terminar esa ejecución de la función.

`contadorEstatico` conserva su valor entre llamadas y se inicializa una sola vez, aunque su **identificador sigue siendo local** a la función. Ámbito y duración no son lo mismo.

### Experimento o comprobación

**Prueba de comparación acordada:** ejecuta las tres llamadas; elimina únicamente `static`, recompila y compara las salidas. Explica por qué cambian.

### Preguntas de comprensión

1. ¿Por qué `contadorLocal` comienza en cero en cada llamada?
2. ¿Por qué `contadorEstatico` muestra los valores iniciales `0`, `1` y `2`?
3. ¿Podríamos escribir `cout << contadorEstatico;` directamente en `main()`? ¿Por qué?
4. ¿Qué cambia al eliminar únicamente la palabra `static`?

---

## Ejemplo 3. Reserva y liberación de memoria dinámica con `new` y `delete`

**Archivo:** [`03_memoria_dinamica.cpp`](./03_memoria_dinamica.cpp)

**Objetivo:** Comprobar que un entero dinámico sigue existiendo después del bloque donde se reservó y aprender a liberarlo expresamente.

### Código completo

```cpp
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
```

### Salida orientativa

```text
MOMENTO 1: Antes del bloque
Valor del puntero p: (representacion del puntero nulo)

MOMENTO 2: Dentro del bloque
Direccion almacenada en p: (direccion de memoria)
Valor almacenado: 25
Nuevo valor: 50

MOMENTO 3: Fuera del bloque
Direccion almacenada en p: (misma direccion anterior)
Valor almacenado: 50

MOMENTO 4: Liberacion de memoria
La memoria dinamica fue liberada.
El puntero p ahora es nullptr.
```

### Explicación

`p` es una variable local automática de `main()`. El entero creado por `new int(25)` tiene duración de almacenamiento dinámica y permanece vivo al terminar el bloque anidado.

`delete p` libera el entero. Después se asigna `nullptr` para que `p` no conserve la dirección del objeto eliminado. **Asignar `nullptr` por sí solo no libera memoria.**

### Experimento o comprobación

**Prueba de observación:** identifica los momentos de reserva, modificación y liberación. No intentes desreferenciar el puntero después de `delete`.

### Preguntas de comprensión

1. ¿Cuál es la diferencia entre `p` y el entero reservado mediante `new`?
2. ¿Por qué `*p` sigue siendo válido después del bloque anidado?
3. ¿Qué hace exactamente `delete p`? ¿Qué hace `p = nullptr`?
4. ¿Por qué no debemos consultar `*p` después de ejecutar `delete p`?

---

## Ejemplo 4. Memoria automática y dinámica dentro de funciones

**Archivo:** [`04_memoria_en_funciones.cpp`](./04_memoria_en_funciones.cpp)

**Objetivo:** Diferenciar la duración de los punteros locales y la del objeto dinámico cuya dirección devuelve una función.

### Código completo

```cpp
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
```

### Salida orientativa

```text
MOMENTO 1: Antes de llamar a la funcion

MOMENTO 2: Llamada a la funcion
DENTRO DE crearEntero()
Valor de numeroLocal: 10
Direccion de numeroLocal: (direccion local)
Direccion del puntero local: (direccion del puntero)
Direccion del entero dinamico: (direccion dinamica)
Valor del entero dinamico: 25

MOMENTO 3: Despues de terminar la funcion
Direccion recibida: (misma direccion dinamica)
Valor almacenado: 25
Nuevo valor: 100

MOMENTO 4: Liberacion de memoria
Memoria dinamica liberada.
```

### Explicación

`numeroLocal` y `punteroLocal` dejan de existir cuando finaliza `crearEntero()`. Sin embargo, la dirección devuelta apunta al entero creado con `new`, que aún vive.

Devolver **el valor del puntero** es válido en este caso; devolver `&numeroLocal` para usar esa dirección después no lo sería porque el entero local dejó de existir.

### Experimento o comprobación

**Prueba de razonamiento:** describe, en el orden del programa, qué ocurre con `numeroLocal`, `punteroLocal`, el entero dinámico y `punteroMain`.

### Preguntas de comprensión

1. ¿Qué representa `&punteroLocal` y qué representa `punteroLocal` sin `&`?
2. ¿Qué objetos dejan de existir al finalizar `crearEntero()`?
3. ¿Por qué el valor `25` puede seguir consultándose desde `main()`?
4. ¿Qué error conceptual habría al devolver `&numeroLocal` en vez de `punteroLocal`?

---

## Ejemplo 5. Reserva dinámica de arreglos mediante `new[]`

**Archivo:** [`05_arreglo_dinamico.cpp`](./05_arreglo_dinamico.cpp)

**Objetivo:** Reservar un arreglo de tamaño elegido durante la ejecución, modificar sus elementos y liberar su memoria correctamente.

### Código completo

```cpp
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
```

### Salida orientativa

```text
Cantidad de elementos (1 a 10): 4

MOMENTO 1: Memoria reservada
Direccion del primer elemento: (direccion del arreglo)
datos[0] = 0
datos[1] = 0
datos[2] = 0
datos[3] = 0

MOMENTO 2: Modificacion del arreglo
Direccion de datos[0]: (direccion 0) | Valor: 10
Direccion de datos[1]: (direccion 1) | Valor: 20
Direccion de datos[2]: (direccion 2) | Valor: 30
Direccion de datos[3]: (direccion 3) | Valor: 40

MOMENTO 3: Liberacion de memoria
Memoria del arreglo liberada.
```

### Explicación

`new int[cantidad]{}` crea un arreglo dinámico de `cantidad` enteros **inicializados en cero**. Los elementos son contiguos y `datos[i]` equivale a `*(datos + i)`.

Un arreglo reservado con `new[]` se libera con **`delete[]`**, no con `delete`. La representación de las direcciones varía y su separación depende de `sizeof(int)`.

### Experimento o comprobación

**Prueba de comparación:** ejecuta el programa con `cantidad = 3` y luego con `cantidad = 7`. Compara cuántos elementos se reservan y se muestran.

### Preguntas de comprensión

1. ¿Por qué el programa puede cambiar la cantidad de elementos sin recompilarse?
2. ¿Qué significan las llaves `{}` en `new int[cantidad]{}`?
3. ¿Por qué `datos[i]` y `*(datos + i)` consultan el mismo elemento?
4. ¿Cuál es la diferencia entre `delete[] datos;` y `datos = nullptr;`?

---

## Ejemplo 6. Liberar un arreglo desde una función mediante referencia al puntero

**Archivo:** [`06_liberar_arreglo_en_funcion.cpp`](./06_liberar_arreglo_en_funcion.cpp)

**Objetivo:** Comprender que `int*&` permite cambiar el puntero original del llamador después de liberar un arreglo dinámico.

### Código completo

```cpp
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
```

### Salida orientativa

```text
ANTES DE LIBERAR
valores[0] = 5
valores[1] = 10
valores[2] = 15
Arreglo liberado y puntero asignado a nullptr.

DESPUES DE LIBERAR
El puntero valores es nullptr.
No hay memoria dinamica por liberar.
```

### Explicación

`int*& datos` es una **referencia a un puntero a `int`**. La función actúa sobre el mismo puntero que tiene `main()`, no sobre una copia.

`delete[] datos` libera el arreglo y `datos = nullptr` modifica el puntero de `main()` para indicar que ya no apunta al arreglo.

Una segunda llamada de `liberarArreglo` detecta el puntero nulo y no intenta liberar de nuevo el objeto.

### Experimento o comprobación

**Prueba sugerida:** compara el significado de `void liberarArreglo(int*& datos)` con el de un parámetro `int* datos` pasado por valor. Razona qué puntero se modifica al asignar `nullptr`.

### Preguntas de comprensión

1. ¿Qué significa el tipo `int*&` y cómo se diferencia de `int*`?
2. ¿Por qué `valores` es `nullptr` en `main()` después de llamar a `liberarArreglo`?
3. ¿Qué riesgo existiría si se ejecutara `delete[]` dos veces sobre la misma dirección no nula?
4. ¿Por qué la segunda llamada a `liberarArreglo` no libera memoria otra vez?

---

## Ejemplo 7. Fugas de memoria y salidas anticipadas

**Archivo:** [`07_fugas_de_memoria.cpp`](./07_fugas_de_memoria.cpp)

**Objetivo:** Identificar que cada camino de ejecución que adquiere memoria dinámica debe garantizar su liberación.

### Código completo

```cpp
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
```

### Salida orientativa

```text
CASO 1: Salida anticipada
Valor inicial: 20
La funcion terminara anticipadamente.
Memoria liberada antes de return.

CASO 2: Ejecucion completa
Valor inicial: 30
Valor modificado: 40
Memoria liberada al finalizar.
```

### Explicación

En el ejemplo todos los caminos liberan el entero correctamente. Se analiza **qué fuga ocurriría** si quitáramos el `delete` antes de una salida anticipada.

Una fuga aparece cuando se pierde la posibilidad de liberar una reserva todavía activa. Asignar `nullptr` sin liberar antes puede provocar ese problema.

### Experimento o comprobación

**Prueba de lectura:** dibuja o describe los dos recorridos de ejecución (`salirAntes = true` y `false`) e identifica qué liberación corresponde a cada uno. No es necesario provocar una fuga.

### Preguntas de comprensión

1. ¿En qué instrucción se reserva el entero dinámico?
2. ¿Cuántos caminos distintos pueden terminar la función `procesar()`?
3. ¿Qué sucedería si elimináramos `delete dato;` del camino con `return` anticipado?
4. ¿Por qué `dato = nullptr;` no sustituye a `delete dato;`?

---

## Ejemplo 8. Punteros colgantes al finalizar un bloque

**Archivo:** [`08_punteros_colgantes.cpp`](./08_punteros_colgantes.cpp)

**Objetivo:** Reconocer que un puntero puede conservar la dirección de una variable local cuya vida ya terminó.

### Código completo

```cpp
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
```

### Salida orientativa

```text
MOMENTO 1: Antes del bloque

MOMENTO 2: Dentro del bloque
Valor de numero: 42
Valor consultado con *p: 42

MOMENTO 3: Fuera del bloque
La variable numero ya no existe.
No se intenta acceder al objeto terminado.
El puntero p se establecio en nullptr.
```

### Explicación

Dentro del bloque, `p = &numero` hace que `p` apunte a un objeto válido. Al salir, `numero` termina su tiempo de vida y `p` deja de servir para acceder a ese objeto.

**No se debe consultar `*p` después del bloque.** En este ejercicio se muestra el riesgo mediante comentarios, sin ejecutar comportamiento indefinido.

### Experimento o comprobación

**Prueba de comprensión:** señala la instrucción que haría inseguro el acceso fuera del bloque. No intentes ejecutar una desreferenciación inválida.

### Preguntas de comprensión

1. ¿En qué momento `p` apunta a una variable viva?
2. ¿Por qué `*p` puede consultarse dentro del bloque, pero no después de cerrarlo?
3. ¿En qué consiste un puntero colgante?
4. ¿Qué consigue `p = nullptr` al terminar el bloque?

---

## Ejemplo 9. Uso después de liberar y copias de punteros

**Archivo:** [`09_uso_despues_de_liberar.cpp`](./09_uso_despues_de_liberar.cpp)

**Objetivo:** Comprender que liberar un objeto invalida el acceso mediante cualquier puntero que señale ese mismo objeto.

### Código completo

```cpp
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
```

### Salida orientativa

```text
ANTES DE LIBERAR
Valor mediante original: 75
Valor mediante copia: 75
Ambos punteros consultan el mismo objeto.

DESPUES DE LIBERAR
El entero dinamico ya no existe.
original es nullptr.
La copia no debe utilizarse para acceder al entero.
Ambos punteros se dejaron en nullptr.
```

### Explicación

`original` y `copia` contienen inicialmente la misma dirección. `delete original` libera **el único entero**, no una copia.

Después de `delete`, `copia` no puede utilizarse para acceder al entero. Asignar `nullptr` a `original` **no cambia automáticamente** el valor almacenado en `copia`.

El código evita completamente desreferenciar punteros inválidos; se limita a explicar qué acciones no deben realizarse.

### Experimento o comprobación

**Prueba de razonamiento:** identifica qué variable conserva una dirección colgante después de `delete original;`. Explica por qué no deben ejecutarse ni `*copia` ni `delete copia` sobre ese objeto ya liberado.

### Preguntas de comprensión

1. ¿Cuántos enteros se reservan con `new` aunque existan dos punteros?
2. ¿Por qué `*original` y `*copia` muestran inicialmente el mismo valor?
3. ¿Qué sucede con el objeto al ejecutar `delete original;`?
4. ¿Por qué `original = nullptr;` no garantiza que `copia` sea `nullptr`?

---

## Ejemplo 10. Administración automática con `std::unique_ptr`

**Archivo:** [`10_unique_ptr.cpp`](./10_unique_ptr.cpp)

**Objetivo:** Conocer una alternativa moderna que libera de forma automática el objeto dinámico cuando termina la vida de su propietario.

### Código completo

```cpp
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
```

### Salida orientativa

```text
MOMENTO 1: Antes del bloque

MOMENTO 2: Dentro del bloque
Valor inicial del entero: 25
Direccion del entero: (direccion dinamica)
Valor modificado: 50

MOMENTO 3: Fuera del bloque
Al terminar el bloque, unique_ptr libero el entero.
```

### Explicación

`std::make_unique<int>(25)` crea un entero dinámico y transfiere su propiedad exclusiva al objeto `std::unique_ptr<int>`.

`numero` es local al bloque; al finalizar el bloque se destruye el `unique_ptr` y se libera automáticamente el entero dinámico, sin escribir `delete`.

La idea se relaciona con **RAII**: la propiedad del recurso queda ligada al tiempo de vida de un objeto. Este ejemplo requiere C++14 o posterior; aquí compilamos con C++17.

### Experimento o comprobación

**Prueba de síntesis:** compara el momento de liberación de este ejemplo con los ejemplos 3 y 7. Explica cuándo conviene que un recurso tenga un propietario que lo libere automáticamente.

### Preguntas de comprensión

1. ¿Qué función cumple `make_unique<int>(25)`?
2. ¿Por qué podemos escribir `*numero = 50;` aunque `numero` no sea un `int*` convencional?
3. ¿En qué momento se libera el entero si no escribimos `delete`?
4. ¿Qué ventaja ofrece `unique_ptr` frente a un puntero crudo cuando la función sale antes de lo previsto?

---

## Cierre del tutorial

Los primeros ejemplos permiten distinguir **ámbito**, **tiempo de vida** y **duración de almacenamiento**. Los siguientes muestran cómo reservar y liberar memoria, por qué surgen fugas y punteros colgantes, y cómo un propietario automático reduce riesgos.

Una distinción clave: declarar un puntero no equivale a reservar memoria para el objeto apuntado. Además, **liberar** un objeto dinámico y **poner en `nullptr`** la variable puntero son operaciones distintas.

## Preguntas integradoras

1. ¿En qué se diferencian una variable local automática, una variable local `static` y un objeto creado con `new`?
2. ¿Por qué es correcto devolver un puntero a un entero dinámico, pero no la dirección de una variable local automática para utilizarla después?
3. ¿Cuándo corresponde `delete[]` en lugar de `delete`?
4. ¿Por qué asignar `nullptr` no arregla una fuga de memoria que ya se produjo?
5. ¿Qué problema evita `std::unique_ptr` al relacionar la liberación de un recurso con el tiempo de vida de un objeto?

## Referencia

Para repasar punteros y referencias antes de comenzar, consulta la carpeta [punteros](../punteros).
