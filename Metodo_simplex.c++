/*
Datos para elaborar el metodo simplex

Funcion Objetivo
Z = 3X1 + 5X2

Restricciones
R1 = X1 <= 4
R2 = 2X2 <= 12
R3 = 3X1 + 2X2 <=18

Restricciones de no negatividad
R.N.N. X1, X2 >= 0

cuando son menores o iguales se le añaden variables de holgura
X3, X4, X5

paso 1
Z lo multiplicamos por -1 y despues encontrar la columna con el valor mas pequeño
paso 2
dividir Z de cada fila con el su dato que quedo dentro de la columna seleccionada el menor dato sera la fila seleccionada
paso 3
reemplazar la columna seleccionada con la fila de menor dato, multiplicando la division por cada dato 
ejemplo
1/3 (3,0,0,-1,1,6) = (1,0,0,-1/3,1/3,2)
paso 4
multiplicamos el dato(valor absoluto) que se intercepto en la columna y fila seleccionadas y lo multiplicamos por cada fila
luego ese dato lo sumamos o restamos con la fila para luego reemplazarla
ojo: si el dato es negativo sumamos y si es positivo restamos}
paso 5 
repetimos las veces que sean necesarias hasta que las variables de la fila Z sean 0 no contamos las de holgura
y la suma de X1 y X2 o las que se tengan sean iguales a la Z de la fila Z ultima columna

*/

#include <iostream>
#include <conio.h>
#include <cmath>
#include <limits>
#include <string.h>

using namespace std;

// Estructura que almacena las variables de cada restricción
struct Restricciones {
    float restric[100];
} nRestric[100];

// Variables globales
int cantVariablesDecicion, restricciones;
// Aquí se almacenan las variables de la F.O.
float funcionObjetivo[100];
// Matriz para elaborar el método simplex
float tablaIteraciones[100][100];

// Prototipos de funciones
void datosSimples(int&);
void peticionDatosMetodo(float funcionObjetivo[], int X, Restricciones nRestric[], int Y);
void variablesHolgura(Restricciones nRestric[], int R, int V);
void funcionObjetivoInvertida(float funcionObjetivo[], int variableFO);
void matrizIteracion(float tablaIteraciones[][100], int V, int R, Restricciones nRestric[], float funcionObjetivo[]);
void imprimirTabla(float tablaIteraciones[][100], int& cantVariablesDecicion, int& restricciones);
void metodoSimplex(float tablaIteraciones[][100], int& V, int R, int cantVariables);

// Función principal
int main() {
    int variableFO;

    datosSimples(variableFO);
    peticionDatosMetodo(funcionObjetivo, cantVariablesDecicion, nRestric, restricciones);
    variablesHolgura(nRestric, restricciones, cantVariablesDecicion);
    funcionObjetivoInvertida(funcionObjetivo, variableFO);
    matrizIteracion(tablaIteraciones, cantVariablesDecicion, restricciones, nRestric, funcionObjetivo);
    metodoSimplex(tablaIteraciones, variableFO, restricciones, cantVariablesDecicion);

    getch();
    return 0;
}

// Funciones

// Obtención de datos simples
void datosSimples(int& VFO) {
    int repetir = 1; // Inicializamos en 1 para entrar al bucle

    do {
        cout << "\nCuantas variables de decisión tiene el problema: ";
        cin >> cantVariablesDecicion;
        cout << "\n¿Cuántas restricciones?: ";
        cin >> restricciones;

        cout << "\n¿Desea reingresar de nuevo los datos? 1 = sí, 0 = no: ";
        cin >> repetir;

        if (repetir != 1 && repetir != 0) {
            cout << "Por favor seleccione el valor correspondiente." << endl;
        }
    } while (repetir == 1);

    VFO = cantVariablesDecicion;
}

// Agregando datos a las variables y restricciones
void peticionDatosMetodo(float funcionObjetivo[], int X, Restricciones nRestric[], int Y) {
    cout << "Ingrese los datos de la Función Objetivo y las restricciones:\n" << endl;

    cout << "Función Objetivo Z: " << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < X; i++) {
        cout << "\tX" << i + 1 << " = ";
        while (!(cin >> funcionObjetivo[i])) { // Validación de entrada
            cout << "Entrada inválida. Por favor ingrese un número: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    cout << "----------------------------------------------------\n" << endl;

    cout << "Restricciones: " << endl;
    for (int i = 0; i < Y; i++) {
        cout << "----------------------------------------------------" << endl;
        cout << "R" << i + 1 << ": " << endl;
        for (int j = 0; j < X; j++) {
            cout << "\tX" << j + 1 << " = ";
            while (!(cin >> nRestric[i].restric[j])) { // Validación de entrada
                cout << "Entrada inválida. Por favor ingrese un número: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        cout << "Término Independiente: <= ";
        while (!(cin >> nRestric[i].restric[X + Y])) { // Validación de entrada
            cout << "Entrada inválida. Por favor ingrese un número: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    cout << "----------------------------------------------------\n" << endl;
}

// Función que añade las variables de holgura a las restricciones
void variablesHolgura(Restricciones nRestric[], int R, int V) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++) {
            nRestric[i].restric[V + j] = 0;
        }
        nRestric[i].restric[V + i] = 1;
    }
    cantVariablesDecicion = V + R; // Actualizamos el total de variables de decisión
}

// Invierte la función objetivo multiplicándola por -1
void funcionObjetivoInvertida(float funcionObjetivo[], int variableFO) {
    for (int i = 0; i < variableFO; i++) {
        funcionObjetivo[i] *= -1;
    }
}

// Añadimos la función objetivo y las variables de decisión a una matriz para utilizarla
void matrizIteracion(float tablaIteraciones[][100], int V, int R, Restricciones nRestric[], float funcionObjetivo[]) {
    for (int i = 0; i <= V; i++) {
        tablaIteraciones[0][i] = funcionObjetivo[i];
    }

    for (int i = 0; i < R; i++) {
        for (int j = 0; j <= V; j++) {
            tablaIteraciones[i + 1][j] = nRestric[i].restric[j];
        }
    }
}

// Imprime la tabla de iteraciones
void imprimirTabla(float tablaIteracion[][100], int& cantVariablesDecicion, int& restricciones) {
    static int iteracion = 1;

    cout << "\nIteración " << iteracion << endl;
    cout << "--------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < cantVariablesDecicion; i++) {
        cout << " |\tX" << i + 1 << "\t";
    }
    cout << " |\tZ" << endl;

    for (int i = 0; i <= restricciones; i++) {
        for (int j = 0; j <= cantVariablesDecicion; j++) {
            cout.precision(2);
            cout << " |\t" << tablaIteracion[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "--------------------------------------------------------------------------------------------------------\n" << endl;
    iteracion++;
}

// Método Simplex
void metodoSimplex(float tablaIteraciones[][100], int& V, int R, int cantVariables) {
    float menorColumna = 9999, menorFila = 9999;
    int posicionColumna = -1, posicionFila = -1;
    float menorValor;

    imprimirTabla(tablaIteraciones, cantVariablesDecicion, restricciones);

    for (int i = 0; i < V; i++) {
        if (tablaIteraciones[0][i] < menorColumna) {
            menorColumna = tablaIteraciones[0][i];
            posicionColumna = i;
        }
    }

    for (int i = 1; i <= R; i++) {
        if (tablaIteraciones[i][posicionColumna] > 0) {
            menorValor = tablaIteraciones[i][cantVariables] / tablaIteraciones[i][posicionColumna];
            if (menorValor < menorFila) {
                menorFila = menorValor;
                posicionFila = i;
            }
        }
    }

    if (posicionFila == -1 || posicionColumna == -1) {
        cout << "No se encontró solución óptima." << endl;
        return;
    }

    float pivotePrincipal = tablaIteraciones[posicionFila][posicionColumna];
    for (int i = 0; i <= cantVariables; i++) {
        tablaIteraciones[posicionFila][i] /= pivotePrincipal;
    }

    for (int i = 0; i <= R; i++) {
        if (i != posicionFila) {
            float pivote = tablaIteraciones[i][posicionColumna];
            for (int j = 0; j <= cantVariables; j++) {
                tablaIteraciones[i][j] -= pivote * tablaIteraciones[posicionFila][j];
            }
        }
    }

    bool optimo = true;
    for (int i = 0; i < V; i++) {
        if (tablaIteraciones[0][i] < 0) {
            optimo = false;
            break;
        }
    }

    if (!optimo) {
        metodoSimplex(tablaIteraciones, V, R, cantVariables);
    } else {
        imprimirTabla(tablaIteraciones, cantVariablesDecicion, restricciones);
    }
}
