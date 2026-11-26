#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

const int NO_CALCULADO = -1;
int likesDesde(int ronda, int diferencia, int bailoAnterior, int cantidadRondas, int *convierteA, int *likes, int ***memo)
{
    if (ronda == cantidadRondas) return 0;
    if (memo[ronda][diferencia][bailoAnterior] != NO_CALCULADO){
        return memo[ronda][diferencia][bailoAnterior];
    }
    int diferenciaTrasTiroA = diferencia + convierteA[ronda];
    int mejor = likesDesde(ronda + 1, diferenciaTrasTiroA, 0, cantidadRondas, convierteA, likes, memo);
    if (diferenciaTrasTiroA >= 1){
        int likesBaile = likes[ronda];
        if (bailoAnterior == 1) likesBaile = likes[ronda] / 2;
        int conBaile = likesBaile + likesDesde(ronda + 1, diferenciaTrasTiroA - 1, 1, cantidadRondas, convierteA, likes, memo);
        if (conBaile > mejor) mejor = conBaile;
    }
    memo[ronda][diferencia][bailoAnterior] = mejor;
    return mejor;
}

int main()
{
    int cantidadRondas;
    cin >> cantidadRondas;

    int *convierteA = new int[cantidadRondas];
    for (int ronda = 0; ronda < cantidadRondas; ronda++){
        cin >> convierteA[ronda];
    }
    int *likes = new int[cantidadRondas];
    for (int ronda = 0; ronda < cantidadRondas; ronda++){
        cin >> likes[ronda];
    }

    int ***memo = new int **[cantidadRondas + 1];
    for (int ronda = 0; ronda <= cantidadRondas; ronda++){
        memo[ronda] = new int *[cantidadRondas + 1];
        for (int diferencia = 0; diferencia <= cantidadRondas; diferencia++){
            memo[ronda][diferencia] = new int[2];
            memo[ronda][diferencia][0] = NO_CALCULADO;
            memo[ronda][diferencia][1] = NO_CALCULADO;
        }
    }
    cout << likesDesde(0, 0, 0, cantidadRondas, convierteA, likes, memo) << endl;
    for (int ronda = 0; ronda <= cantidadRondas; ronda++){
        for (int diferencia = 0; diferencia <= cantidadRondas; diferencia++){
            delete[] memo[ronda][diferencia];
        }
        delete[] memo[ronda];
    }
    delete[] memo;
    delete[] convierteA;
    delete[] likes;
    return 0;
}