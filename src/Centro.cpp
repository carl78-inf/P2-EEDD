#include "Centro.h"

//Genera un ID de centro aleatorio
int generarIDCentroRandom()
{
    int id, DESDE = 100, HASTA = 999;
    id = rand() % (HASTA - DESDE + 1) + DESDE; //ID de centro aleatorio
    return id;
}

//Genera una Localidad aleatoria
Localidad generarLocalidadRandom()
{
    return (Localidad)(rand() % N_LOCALIDADES);
}

//Genera un centro aleatorio con la lista de ventas vacía
Centro generarCentroRandom(int id)
{
    Centro c; //Centro a devolver

    //Si no le pasamos un ID
    if(id == NULL)
    {
        c.id_centro = generarIDCentroRandom(); //Generamos id aleatorio
    }

    //Si le pasamos un ID
    else
    {
        c.id_centro = id; //Se lo asignamos al centro
    }

    c.localidad = (Localidad)(rand() % N_LOCALIDADES); //Localidad aleatoria

    return c;
}

//-----------------------------------------------------------------------------------------------//

//Pasa el tipo enumerado Localidad a string
string localidadToString(Localidad localidad)
{
    string resultado;

    switch(localidad)
    {
    case Mostoles:
        resultado = "Mostoles";
        break;
    case Alcala:
        resultado = "Alcala de Henares";
        break;
    case Leganes:
        resultado = "Leganes";
        break;
    case Fuenlabrada:
        resultado = "Fuenlabrada";
        break;
    case Getafe:
        resultado = "Getafe";
        break;
    case Alcorcon:
        resultado = "Alcorcon";
        break;
    case Torrejon:
        resultado = "Torrejon";
        break;
    case Parla:
        resultado = "Parla";
        break;
    case Alcobendas:
        resultado = "Alcobendas";
        break;
    case Coslada:
        resultado = "Coslada";
        break;
    case Pozuelo:
        resultado = "Pozuelo";
        break;
    case Rivas:
        resultado = "Rivas";
        break;
    case Valdemoro:
        resultado = "Valdemoro";
        break;
    case Majadahonda:
        resultado = "Majadahonda";
        break;
    case Aranjuez:
        resultado = "Aranjuez";
        break;
    case Arganda:
        resultado = "Arganda";
        break;
    case Boadilla:
        resultado = "Boadilla";
        break;
    case Pinto:
        resultado = "Pinto";
        break;
    case Colmenar:
        resultado = "Colmenar";
        break;
    case TresCantos:
        resultado = "Tres Cantos";
        break;
    case Azuqueca:
        resultado = "Azuqueca de Henares";
        break;
    defautl:
        resultado = "NULL";
    }

    return resultado;
}

//-----------------------------------------------------------------------------------------------//

//Copia toda la información del centro c1 en c2
void copiarCentro(Centro& c1, Centro& c2)
{
    c2.id_centro = c1.id_centro; //Copiamos el ID del centro
    c2.localidad = c1.localidad; //Copiamos la Localidad
    c2.ventas.copiar(c1.ventas); //Copiamos la lista de ventas
}

//-----------------------------------------------------------------------------------------------//

//Muestra el Centro por pantalla con su información y la de todas sus ventas asociadas
void mostrarCentro(Centro& c)
{
    //Imprimimos la cabecera con el ID del centro y su Localidad
    cout << "+---------------------------------------------------------------------------+" << endl
         << "| IDENTIFICADOR DEL CENTRO | " << setw(8) << c.id_centro                       //ID del pedido
         << " | LOCALIDAD | " << setw(23) << localidadToString(c.localidad) << " |" << endl //Localidad
         << "+---------------------------------------------------------------------------+" << endl
         << "|                              VENTAS ASOCIADAS                             |" << endl;

    //Si la lista de ventas está vacía se indica expresamente
    if(c.ventas.esVacia())
    {
        cout << "+---------------------------------------------------------------------------+" << endl
             << "|                    El centro no tiene ventas registradas                  |" << endl
             << "+---------------------------------------------------------------------------+" << endl;
    }

    //Si no
    else
    {
        c.ventas.mostrar(); //Imprimimos la lista de ventas
    }
}
