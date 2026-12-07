#ifndef LISTA_H
#define LISTA_H

#include <Venta.h>

//Clase NodoLista
class NodoLista
{
    private:
        Venta valor;          //Valor del elemento
        NodoLista *siguiente; //Puntero al siguiente Nodo
        friend class Lista;

    public:
        //Constructor con parámetros
        NodoLista(Venta v, NodoLista *sig = NULL)
        {
            valor = v;
            siguiente = sig;
        }
};

//Clase Lista
class Lista
{
    private:
        NodoLista *cabeza; //Puntero al primer elemento
        NodoLista *ultimo; //Puntero al último elemento
        int longitud;      //Longitud

    public:
        Lista();  //Constructor
        ~Lista(); //Destructor

        bool esVacia();    //Devuelve True si la Lista es vacía
        int getLongitud(); //Devuelve la longitud de la Lista

        void insertar(Venta v, int pos = -1); //Inserta un elemento en la posición indicada (por defecto al final = -1) (0 - longitud-1)

        void eliminar(int pos = 0);           //Elimina el elemento en la posición indicada (por defecto la cabeza) (0 - longitud-1)
        void eliminar(string id);             //Elimina la venta de la lista por su identificador
        void vaciar();                        //Elimina todos los elementos de la lista

        void copiar(Lista& l);                //Realiza una copia de la lista pasada como argumento (arreglar errores de asignación)

        Venta obtener(int pos = 0);           //Obtiene el elemento en la posición indicada (por defecto el primer elemento)(0 - longitud-1)

        bool buscar(string id, Venta& v);     //Devuelve True y la venta con el id buscado en v si se ha encontrado (False si no)
        bool estaEnLista(string id);          //Devuelve True si la venta está en la lista

        void mostrar();                       //Muestra la lista por pantalla en formato de tabla
};

#endif // LISTA_H
