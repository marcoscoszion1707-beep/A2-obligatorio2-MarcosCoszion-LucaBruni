#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

int main()
{
    int cantidadCorredores;
    cin >> cantidadCorredores;
    int *dorsales = new int[cantidadCorredores];
    for (int i = 0; i < cantidadCorredores; i++){
        cin >> dorsales[i];
    }

    int *auxiliar = new int[cantidadCorredores];
    long long totalRemontadas = 0;
    for (int tamanioBloque = 1; tamanioBloque < cantidadCorredores; tamanioBloque *= 2){
        for (int inicio = 0; inicio + tamanioBloque < cantidadCorredores; inicio += 2 * tamanioBloque){
            int medio = inicio + tamanioBloque - 1;
            int fin = inicio + 2 * tamanioBloque - 1;
            if (fin > cantidadCorredores - 1) fin = cantidadCorredores - 1;

            int derecha = medio + 1;
            for (int izquierda = inicio; izquierda <= medio; izquierda++){
                while (derecha <= fin && dorsales[izquierda] > 2 * dorsales[derecha]){
                    derecha++;
                }
                totalRemontadas += derecha - (medio + 1);
            }

            int izquierda = inicio;
            derecha = medio + 1;
            int posicion = inicio;
            while (izquierda <= medio && derecha <= fin){
                if (dorsales[izquierda] <= dorsales[derecha]){
                    auxiliar[posicion] = dorsales[izquierda];
                    izquierda++;
                }
                else{
                    auxiliar[posicion] = dorsales[derecha];
                    derecha++;
                }
                posicion++;
            }
            while (izquierda <= medio){
                auxiliar[posicion] = dorsales[izquierda];
                izquierda++;
                posicion++;
            }
            while (derecha <= fin){
                auxiliar[posicion] = dorsales[derecha];
                derecha++;
                posicion++;
            }
            for (int i = inicio; i <= fin; i++){
                dorsales[i] = auxiliar[i];
            }
        }
    }
    cout << totalRemontadas << endl;

    delete[] dorsales;
    delete[] auxiliar;
    return 0;
}