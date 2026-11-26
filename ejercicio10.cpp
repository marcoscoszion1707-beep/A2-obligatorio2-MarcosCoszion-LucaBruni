#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

int cantidadSumandos;
string palabras[6];       
int indiceDeLetra[26];
int cantidadLetras;
long long coeficiente[10];
bool puedeSerCero[10];
long long moduloAlAsignar[10];

int digitoDeLetra[10];
bool digitoUsado[10];

bool haySolucion;
long long mejorValor[6];

void asignarLetra(int letra, long long sumaParcial)
{
    if (letra == cantidadLetras){
        if (sumaParcial == 0){
            long long valores[6];
            for (int palabra = 0; palabra <= cantidadSumandos; palabra++){
                valores[palabra] = 0;
                int largo = palabras[palabra].length();
                for (int i = 0; i < largo; i++){
                    int indice = indiceDeLetra[palabras[palabra][i] - 'A'];
                    valores[palabra] = valores[palabra] * 10 + digitoDeLetra[indice];
                }
            }

            bool esMejor = !haySolucion;
            bool decidido = !haySolucion;
            if (!decidido && valores[cantidadSumandos] != mejorValor[cantidadSumandos]){
                esMejor = valores[cantidadSumandos] < mejorValor[cantidadSumandos];
                decidido = true;
            }
            for (int palabra = 0; palabra < cantidadSumandos && !decidido; palabra++){
                if (valores[palabra] != mejorValor[palabra]){
                    esMejor = valores[palabra] < mejorValor[palabra];
                    decidido = true;
                }
            }

            if (esMejor){
                haySolucion = true;
                for (int palabra = 0; palabra <= cantidadSumandos; palabra++){
                    mejorValor[palabra] = valores[palabra];
                }
            }
        }
    }
    else{
        for (int digito = 0; digito <= 9; digito++){
            bool digitoLibre = !digitoUsado[digito];
            bool ceroPermitido = digito != 0 || puedeSerCero[letra];
            long long nuevaSuma = sumaParcial + coeficiente[letra] * digito;
            bool columnasCierran = moduloAlAsignar[letra] == 0 || nuevaSuma % moduloAlAsignar[letra] == 0;

            if (digitoLibre && ceroPermitido && columnasCierran){
                digitoDeLetra[letra] = digito;
                digitoUsado[digito] = true;
                asignarLetra(letra + 1, nuevaSuma);
                digitoUsado[digito] = false; 
            }
        }
    }
}

int main()
{
    int cantidadAcertijos;
    cin >> cantidadAcertijos;

    for (int acertijo = 0; acertijo < cantidadAcertijos; acertijo++){
        cin >> cantidadSumandos;
        int largoMaximo = 0;
        for (int palabra = 0; palabra <= cantidadSumandos; palabra++){
            cin >> palabras[palabra];
            int largo = palabras[palabra].length();
            if (largo > largoMaximo) largoMaximo = largo;
        }

        for (int letra = 0; letra < 26; letra++){
            indiceDeLetra[letra] = -1;
        }
        for (int letra = 0; letra < 10; letra++){
            coeficiente[letra] = 0;
            puedeSerCero[letra] = true;
            moduloAlAsignar[letra] = 0;
        }
        for (int digito = 0; digito <= 9; digito++){
            digitoUsado[digito] = false;
        }
        cantidadLetras = 0;
        haySolucion = false;

        long long potencia = 1;
        for (int columna = 0; columna < largoMaximo; columna++){
            for (int palabra = 0; palabra <= cantidadSumandos; palabra++){
                int largo = palabras[palabra].length();
                if (columna < largo){
                    int codigo = palabras[palabra][largo - 1 - columna] - 'A';
                    if (indiceDeLetra[codigo] == -1){
                        indiceDeLetra[codigo] = cantidadLetras;
                        cantidadLetras++;
                    }
                    int indice = indiceDeLetra[codigo];
                    if (palabra < cantidadSumandos){
                        coeficiente[indice] += potencia;
                    }
                    else{
                        coeficiente[indice] -= potencia;
                    }
                    if (columna == largo - 1 && largo > 1){
                        puedeSerCero[indice] = false;
                    }
                }
            }
            potencia *= 10;
            moduloAlAsignar[cantidadLetras - 1] = potencia;
        }

        asignarLetra(0, 0);
        if (!haySolucion) cout << "imposible" << endl;
        else{
            for (int palabra = 0; palabra < cantidadSumandos; palabra++){
                if (palabra > 0) cout << " + ";
                cout << mejorValor[palabra];
            }
            cout << " = " << mejorValor[cantidadSumandos] << endl;
        }
    }
    return 0;
}