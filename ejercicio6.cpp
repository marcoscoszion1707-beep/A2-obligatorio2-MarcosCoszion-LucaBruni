#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

int main()
{
    const int VALOR_MAXIMO = 1000;
    int cantidadPlacas;
    cin >> cantidadPlacas;
    int *cantidadPorNumero = new int[VALOR_MAXIMO + 1];
    for (int numero = 0; numero <= VALOR_MAXIMO; numero++){
        cantidadPorNumero[numero] = 0;
    }
    for (int i = 0; i < cantidadPlacas; i++){
        int numeroPlaca;
        cin >> numeroPlaca;
        cantidadPorNumero[numeroPlaca]++;
    }

    int *mitadIzquierda = new int[cantidadPlacas / 2 + 1];
    int largoMitad = 0;
    for (int numero = VALOR_MAXIMO; numero >= 0; numero--){
        int cantidadPares = cantidadPorNumero[numero] / 2;
        for (int par = 0; par < cantidadPares; par++){
            mitadIzquierda[largoMitad] = numero;
            largoMitad++;
        }
    }

    int placaCentral = -1;
    for (int numero = VALOR_MAXIMO; numero >= 0 && placaCentral == -1; numero--){
        if (cantidadPorNumero[numero] % 2 == 1) placaCentral = numero;
    }

    bool esPrimero = true;
    for (int i = 0; i < largoMitad; i++){
        if (!esPrimero) cout << " ";
        cout << mitadIzquierda[i];
        esPrimero = false;
    }
    if (placaCentral != -1){
        if (!esPrimero) cout << " ";
        cout << placaCentral;
        esPrimero = false;
    }
    for (int i = largoMitad - 1; i >= 0; i--){
        if (!esPrimero) cout << " ";
        cout << mitadIzquierda[i];
        esPrimero = false;
    }
    cout << endl;

    delete[] cantidadPorNumero;
    delete[] mitadIzquierda;
    return 0;
}