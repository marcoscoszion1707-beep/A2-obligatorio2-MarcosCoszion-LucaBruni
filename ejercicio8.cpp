#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

int main()
{
    const int CANTIDAD_CATEGORIAS = 4;
    int cantidadProductos, pesoMaximo;
    cin >> cantidadProductos >> pesoMaximo;
    int limite[CANTIDAD_CATEGORIAS];
    for (int categoria = 0; categoria < CANTIDAD_CATEGORIAS; categoria++){
        cin >> limite[categoria];
    }

    int *peso = new int[cantidadProductos + 1];
    int *satisfaccion = new int[cantidadProductos + 1];
    int *categoriaProducto = new int[cantidadProductos + 1];
    for (int producto = 1; producto <= cantidadProductos; producto++){
        cin >> peso[producto] >> satisfaccion[producto] >> categoriaProducto[producto];
    }

    int paso[CANTIDAD_CATEGORIAS];
    paso[3] = 1;
    paso[2] = (limite[3] + 1);
    paso[1] = (limite[2] + 1) * paso[2];
    paso[0] = (limite[1] + 1) * paso[1];
    int cantidadEstadosCategorias = (limite[0] + 1) * paso[0];
    int tamanioPorPeso = cantidadEstadosCategorias;
    int tamanioPorProducto = (pesoMaximo + 1) * tamanioPorPeso;

    int *tabla = new int[(cantidadProductos + 1) * tamanioPorProducto];
    for (int indice = 0; indice < tamanioPorProducto; indice++){
        tabla[indice] = 0;
    }

    int usados[CANTIDAD_CATEGORIAS];
    for (int producto = 1; producto <= cantidadProductos; producto++){
        int categoria = categoriaProducto[producto];
        for (int pesoActual = 0; pesoActual <= pesoMaximo; pesoActual++){
            for (usados[0] = 0; usados[0] <= limite[0]; usados[0]++){
                for (usados[1] = 0; usados[1] <= limite[1]; usados[1]++){
                    for (usados[2] = 0; usados[2] <= limite[2]; usados[2]++){
                        for (usados[3] = 0; usados[3] <= limite[3]; usados[3]++){
                            int estado = usados[0] * paso[0] + usados[1] * paso[1]
                                       + usados[2] * paso[2] + usados[3] * paso[3];
                            int indiceActual = producto * tamanioPorProducto + pesoActual * tamanioPorPeso + estado;
                            int indiceSinEste = (producto - 1) * tamanioPorProducto + pesoActual * tamanioPorPeso + estado;
                            int mejor = tabla[indiceSinEste];
                            if (peso[producto] <= pesoActual && usados[categoria] > 0){
                                int indiceConEste = (producto - 1) * tamanioPorProducto
                                                  + (pesoActual - peso[producto]) * tamanioPorPeso
                                                  + estado - paso[categoria];
                                int satisfaccionComprando = tabla[indiceConEste] + satisfaccion[producto];
                                if (satisfaccionComprando > mejor) mejor = satisfaccionComprando;
                            }
                            tabla[indiceActual] = mejor;
                        }
                    }
                }
            }
        }
    }

    int estadoFinal = limite[0] * paso[0] + limite[1] * paso[1] + limite[2] * paso[2] + limite[3] * paso[3];
    cout << tabla[cantidadProductos * tamanioPorProducto + pesoMaximo * tamanioPorPeso + estadoFinal] << endl;

    delete[] peso;
    delete[] satisfaccion;
    delete[] categoriaProducto;
    delete[] tabla;
    return 0;
}