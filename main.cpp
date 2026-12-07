#include <iostream>

#include <napoli.h>

using namespace std;

void pruebas()
{
    cout << "Pruebas de implementacion de listas" << endl;
    cout << "-----------------------------------" << endl;

    Venta v1 = generarVentaRandom();
    Venta v2 = generarVentaRandom();
    Venta v3 = generarVentaRandom();
    Venta v4 = generarVentaRandom();
    Venta v5 = generarVentaRandom();
    Venta v6 = generarVentaRandom();
    Venta v7 = generarVentaRandom();

    Lista l;

    // Lista vacia
    cout << "\n+ Lista vacia" << endl;
    l.mostrar();

    cout << "\n+ Insertamos en lista vacia" << endl;
    cout << "  - Caso 1 / insertar(0) -> ";
    l.insertar(v1, 0);
    cout << "  - Caso 2 / insertar(n) -> ";
    l.insertar(v1, 5);
    cout << "  - Caso 3 / insertar(-1) -> Caso por defecto" << endl;
    l.insertar(v1);
    l.mostrar();

    // Insertar en distintas posiciones
    cout << "\n+ Insertamos al principio de la lista" << endl;
    l.insertar(v2, 0);
    l.mostrar();

    cout << "\n+ Insertamos al final de la lista" << endl;
    l.insertar(v3);
    l.mostrar();

    cout << "\n+ Insertamos en una posicion intermedia (1)" << endl;
    l.insertar(v4, 1);
    l.mostrar();

    cout << "\n+ Insertamos en una posicion erronea (5)" << endl;
    l.insertar(v4, 5);

    // Obtener
    cout << "\n+ Obtenemos todas las ventas de la lista / obtener(n) y una erronea" << endl;
    for (int i = 0; i < l.getLongitud(); i++)
    {
        cout << "  - ID / pos = " << i << " -> " << l.obtener(i).id_venta << endl;
    }
    cout << "  - ID / pos = " << l.getLongitud() << " -> ";
    l.obtener(l.getLongitud());

    // Eliminar por posicion
    cout << "\n+ Eliminamos el primer elemento" << endl;
    l.eliminar(0);
    l.mostrar();

    cout << "\n+ Eliminamos una posicion intermedia (1)" << endl;
    l.eliminar(1);
    l.mostrar();

    cout << "\n+ Eliminamos el ultimo elemento" << endl;
    l.eliminar(l.getLongitud() - 1);
    l.mostrar();

    cout << "\n+ Eliminamos una posicion erronea (5)" << endl;
    l.eliminar(5);

    cout << "\n+ Eliminamos el unico elemento de la lista" << endl;
    l.eliminar(0);
    l.mostrar();

    cout << "\n+ Reinsertamos tras vaciar con eliminaciones: " << v1.id_venta << endl;
    l.insertar(v1);
    l.mostrar();

    // Comprobar si esta en la lista
    cout << "\n+ Comprobamos si distintas ventas estan en la lista" << endl;
    cout << "  - " << v1.id_venta << ": " << (l.estaEnLista(v1.id_venta) ? "True" : "False") << endl;
    cout << "  - " << v2.id_venta << ": " << (l.estaEnLista(v2.id_venta) ? "True" : "False") << endl;
    cout << "  - " << v3.id_venta << ": " << (l.estaEnLista(v3.id_venta) ? "True" : "False") << endl;
    cout << "  - " << v4.id_venta << ": " << (l.estaEnLista(v4.id_venta) ? "True" : "False") << endl;
    cout << "  - " << v5.id_venta << ": " << (l.estaEnLista(v5.id_venta) ? "True" : "False") << endl;
    cout << "  - " << v6.id_venta << ": " << (l.estaEnLista(v6.id_venta) ? "True" : "False") << endl;
    cout << "  - " << v7.id_venta << ": " << (l.estaEnLista(v7.id_venta) ? "True" : "False") << endl;

    cout << "\n+ Vaciamos y comprobamos en una lista vacia" << endl;
    l.vaciar();
    l.mostrar();
    cout << "  - " << v1.id_venta << ": " << (l.estaEnLista(v1.id_venta) ? "True" : "False") << endl;

    // Buscar
    Venta v_test;
    cout << "\n+ Buscamos " << v1.id_venta << " en una lista vacia" << endl;
    cout << v1.id_venta << ": " << (l.buscar(v1.id_venta, v_test) ? v_test.id_venta : "No encontrado") << endl;

    cout << "\n+ Insertamos varias ventas y buscamos" << endl;
    l.insertar(v7);
    l.insertar(v5);
    l.insertar(v2);
    l.insertar(v1);
    l.insertar(v4);
    l.mostrar();
    cout << v1.id_venta << ": " << (l.buscar(v1.id_venta, v_test) ? v_test.id_venta : "No encontrado") << endl;
    cout << v3.id_venta << ": " << (l.buscar(v3.id_venta, v_test) ? v_test.id_venta : "No encontrado") << endl;

    // Centro y copia de lista
    cout << "\n+ Creamos un centro y copiamos la lista de ventas" << endl;
    Centro c = generarCentroRandom();
    mostrarCentro(c);

    cout << "\n+ Asignamos ventas al centro mediante copiar()" << endl;
    c.ventas.copiar(l);
    mostrarCentro(c);

    /////////////////////////////////////////////////

    cout << "\n\nPruebas de implementacion de arboles" << endl;
    cout << "-----------------------------------" << endl;

    {
        Arbol a;
        cout << "\n+ Arbol vacio" << endl;
        a.mostrar();

        Centro c1 = generarCentroRandom(100);
        Centro c2 = generarCentroRandom(200);
        Centro c3 = generarCentroRandom(300);
        Centro c4 = generarCentroRandom(400);
        Centro c5 = generarCentroRandom(500);
        Centro c6 = generarCentroRandom(600);

        cout << "\n+ Insertamos en el Arbol (se muestra inorden)" << endl;
        a.insertar(c4); a.mostrar();
        a.insertar(c2); a.mostrar();
        a.insertar(c6); a.mostrar();
        a.insertar(c1); a.mostrar();
        a.insertar(c5); a.mostrar();
        a.insertar(c3); a.mostrar();

        cout << "\nArbol inicial esperado:" << endl
             << "400" << endl
             << " |- 200" << endl
             << " |   |- 100" << endl
             << " |   |- 300" << endl
             << " |- 600" << endl
             << "     |- 500" << endl;

        cout << "\n+ Eliminamos -> 500 (Hoja)" << endl;
        a.eliminar(500);
        a.mostrar();

        cout << "\n+ Eliminamos -> 200 (2 Hijos; max subarbol izq = 100, con hijo der 300)" << endl;
        a.eliminar(200);
        a.mostrar();
        cout << "\nArbol esperado tras eliminar 200 (sustituyendo por max izq):" << endl
             << "400" << endl
             << " |- 100" << endl
             << " |   |- 300" << endl
             << " |- 600" << endl;

        cout << "\n+ Eliminamos -> 100 (1 Hijo derecho: 300)" << endl;
        a.eliminar(100);
        a.mostrar();

        cout << "\n+ Eliminamos -> 400 (Raiz con 2 Hijos)" << endl;
        a.eliminar(400);
        a.mostrar();

        cout << "\n+ Eliminamos -> 300 (Raiz con 1 Hijo)" << endl;
        a.eliminar(300);
        a.mostrar();

        cout << "\n+ Eliminamos -> 600 (Ultimo nodo / Hoja)" << endl;
        a.eliminar(600);
        a.mostrar();

        cout << "\n+ Eliminamos -> 900 (No existe)" << endl;
        a.eliminar(900);
        a.mostrar();
    }

    {
        Arbol a2;
        cout << "\n+ Insertamos centros con distintos IDs para probar estaEnArbol y buscar" << endl;
        int ids[] = {435, 934, 300, 543, 527, 112};
        for (int i = 0; i < 6; i++)
        {
            Centro cx = generarCentroRandom(ids[i]);
            a2.insertar(cx);
        }
        a2.mostrar();

        int consultas[] = {435, 934, 300, 543, 527, 112, 222};
        cout << "\n+ Comprobamos estaEnArbol:" << endl;
        for (int i = 0; i < 7; i++)
        {
            cout << "  - " << consultas[i] << ": " << (a2.estaEnArbol(consultas[i]) ? "True" : "False") << endl;
        }

        Centro c_test;
        cout << "\n+ Buscamos localidad por ID centro:" << endl;
        for (int i = 0; i < 7; i++)
        {
            cout << "  - " << consultas[i] << ": "
                 << (a2.buscar(consultas[i], c_test) ? localidadToString(c_test.localidad) : "No encontrado")
                 << endl;
        }

        cout << "\n+ Estadisticas con centros sin ventas:" << endl;
        a2.mostrarEstadisticas();
    }
}

int main()
{
    srand(time(NULL)); //Una vez en todo el programa para que funcione rand()

    napoli app; //Contiene el ABB de centros y cada una de las opciones del menú

    int option; //Opción elegida

    do
    {
        cout << endl;
        cout << "+--------------------------------------------------+" << endl;
        cout << "|            SIMULACION PIZZERIA NAPOLI            |" << endl;
        cout << "+--------------------------------------------------+" << endl;
        cout << "|  1. Insertar un centro                           |" << endl;
        cout << "|  2. Borrar un centro                             |" << endl;
        cout << "|  3. Mostrar las ventas de un centro              |" << endl;
        cout << "|  4. Buscar una venta                             |" << endl;
        cout << "|  5. Extraer una venta                            |" << endl;
        cout << "|  6. Trasladar una venta a otro centro            |" << endl;
        cout << "|  7. Mostrar estadisticas de los centros          |" << endl;
        cout << "|  8. Generar y distribuir nuevas ventas           |" << endl;
        cout << "|  0. Salir                                        |" << endl;
        cout << "|                                                  |" << endl;
        cout << "+--------------------------------------------------+" << endl;
        cout << "|  99 --> Pruebas                                  |" << endl;
        cout << "+--------------------------------------------------+" << endl;
        cout << "Seleccion > ";

        cin >> option;
        cout << endl;

        switch (option)
        {

        case 1:
            app.insertarCentro();
            break;

        case 2:
            app.borrarCentro();
            break;

        case 3:
            app.mostrarVentasCentro();
            break;

        case 4:
            app.buscarVenta();
            break;

        case 5:
            app.extraerVenta();
            break;

        case 6:
            app.trasladarVenta();
            break;

        case 7:
            app.mostrarEstadisticas();
            break;

        case 8:
            app.generarYDistribuirVentas();
            break;

        case 0:
            cout << "Saliendo" << endl;
            break;

        case 99:
            pruebas();
            break;

        default:
            cout << "Opcion no valida." << endl;
        }

    }
    while (option != 0);

    return 0;
}
