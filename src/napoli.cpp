#include "napoli.h"

//Constructor
napoli::napoli()
{
    crearDatosIniciales();
}

//Destructor
napoli::~napoli(){}

//-----------------------------------------------------------------------------------------------//

//Devuelve True si el ID de centro ya está en el sistema
bool napoli::idYaEnSistema(int id_centro)
{
    return centros.estaEnArbol(id_centro);
}

//Genera N_CENTROS centros aleatorios (con localidades diferentes) y los inserta en el ABB
void napoli::generarCentros()
{
    int id;              //ID del centro
    Localidad localidad; //Localidad

    bool localidadesEnSistema[N_LOCALIDADES] = {false}; //Array binario para comprobar las localidades ya registradas

    //Repetimos N_CENTROS veces el proceso de crear e insertar un centro
    for(int i = 0; i < N_CENTROS; i++)
    {
        do
        {
            id = generarIDCentroRandom(); //Generamos un ID de centro aleatorio
        }
        while(idYaEnSistema(id));         //Repetir si el ID ya existe

        do
        {
            localidad = generarLocalidadRandom();    //Generamos una localidad aleatoria
        }
        while(localidadesEnSistema[(int)localidad]); //Repetimos si la localidad ya existe

        Centro c;                //Centro generado
        c.id_centro = id;        //Le asignamos el ID aleatorio
        c.localidad = localidad; //Le asignamos la localidad aleatoria

        localidadesEnSistema[(int)localidad] = true; //Marcamos la localidad en el array binario

        centros.insertar(c); //Insertamos el centro en el ABB del sistema
    }
}

//-----------------------------------------------------------------------------------------------//

//Devuelve True si el ID de venta ya está en el sistema
bool napoli::idYaEnSistema(string id_venta)
{
    return centros.estaEnArbol(id_venta);
}

//Genera N_VENTAS ventas aleatorias y las añade a la lesta de "ventas"
void napoli::generarVentas(Lista& ventas)
{
    int ids[centros.getNodos()]; //Array para almacenar el ID de todos los centros registrados

    centros.getIDs(ids); //Lo rellenamos con los ID de los centros contenidos en el ABB del sistema

    string id; //ID de la venta

    //Repetimos N_VENTAS veces el proceso de crear una venta y añadirla a la lista
    for(int i = 0; i < N_VENTAS; i++)
    {
        do
        {
            id = generarIDVentaRandom(); //Generamos un ID de venta aleatorio
        }
        while(idYaEnSistema(id));        //Repetir si el ID ya existe

        Venta v = generarVentaRandom(id);               //Creamos una venta aleatoria con ese ID
        v.id_centro = ids[rand() % centros.getNodos()]; //Le asignamos uno de los centros existentes de forma aleatoria

        ventas.insertar(v); //Añadimos la venta a la lista
    }
}

//-----------------------------------------------------------------------------------------------//

//Distribuye las ventas de la Lista según su centro en el ABB del sistema
void napoli::distribuirVentas(Lista& ventas)
{
    //Recorremos todas las ventas de la lista
    for(int i = 0; i < ventas.getLongitud(); i++)
    {
        Venta v = ventas.obtener(i); //Obtenemos la venta en la posicion i

        centros.insertar(v);         //La insertamos en el ABB del sistema
    }
}

//-----------------------------------------------------------------------------------------------//

//Crea los datos iniciales del sistema: N_Centros y N_Ventas distribuidas en esos centros
void napoli::crearDatosIniciales()
{
    cout << "Creando el ABB con " << N_CENTROS << " centros:" << endl;
    generarCentros();  //Generamos los N_Centros

    cout << "\nArbol inicial:" << endl;
    centros.mostrar(); //Mostramos los centros generados

    Lista ventas;          //Lista temporal para almacenar las ventas
    generarVentas(ventas); //Generamos las N_VENTAS y las guardamos en la lista

    cout << endl << "Ventas nuevas:" << endl;
    ventas.mostrar(); //Mostramos las ventas generadas

    cout << endl << "Pulse Enter para distribuir las ventas" << endl;
    cin.get(); //Esperamos hasta que el usuario pulse Enter

    distribuirVentas(ventas); //Distribuimos las ventas en sus centros correspondientes

    cout << "Ventas distribuidas. Estado del arbol:" << endl;
    centros.mostrar(); //Mostramos el estado del sistema
}

//-----------------------------------------------------------------------------------------------//

//Lee un entero positivo por teclado y lo valida
bool napoli::leerEntero(int& valor)
{
    string texto;   //Lo que escribe el usuario, como texto
    int numero = 0; //Numero que vamos construyendo

    cin >> texto; //Leemos la entrada como texto

    //Recorremos el texto caracter a caracter
    for(int i = 0; i < (int)texto.length(); i++)
    {
        //Si algun caracter no esta entre '0' y '9', no es un numero
        if(texto[i] < '0' || texto[i] > '9')
        {
            return false;
        }

        //Convertimos el caracter a digito y lo añadimos al final:
        numero = numero * 10 + (texto[i] - '0');
    }

    //Guardamos el resultado en la variable pasada como argumento
    valor = numero;

    return true; //Devolvemos que la lectura ha sido correcta
}

//Muestra las localidades numeradas (1..21) y pide una opcion
int napoli::pedirLocalidad()
{
    int opcion; //Opción escogida

    cout << endl << "Localidades disponibles:" << endl;

    //Mostramos las N_LOCALIDADES localidades con un numero delante.
    for(int i = 1; i <= N_LOCALIDADES; i++)
    {
        cout << "  " << i << ". " << localidadToString((Localidad)(i - 1)) << endl;
    }

    cout << "\nLocalidad (1-" << N_LOCALIDADES << "): ";

    //Validamos que sea un numero y que este dentro del rango
    if(!leerEntero(opcion) || opcion < 1 || opcion > N_LOCALIDADES)
    {
        return -1; //Opcion no valida
    }

    return opcion - 1; //El enum Localidad empieza en 0
}

//-----------------------------------------------------------------------------------------------//

//Opcion 1: pide un id y una localidad y crea un centro manualmente
void napoli::insertarCentro()
{
    int id;        //Identificador del nuevo centro
    int localidad; //Indice del enum Localidad elegido

    cout << "ID del centro (100-999): ";

    //Validamos que el id sea un numero de 3 cifras
    if(!leerEntero(id) || id < 100 || id > 999)
    {
        cout << "\nError: el identificador debe ser un numero de 3 cifras (100-999)." << endl;
        return;
    }

    //Si ya existe un centro con ese id, no se modifica el arbol
    if(centros.estaEnArbol(id))
    {
        cout << "\nError: ya existe un centro con el identificador " << id
             << ". No se modifica el arbol." << endl;
        return;
    }

    localidad = pedirLocalidad(); //Pedimos la localidad

    //Si no es una localidad válida
    if(localidad == -1)
    {
        cout << "\nError: localidad no valida. No se inserta el centro." << endl;
        return;
    }

    Centro c;                           //Creamos el centro
    c.id_centro = id;                   //Le asignamos el id
    c.localidad = (Localidad)localidad; //Le asignamos la localidad

    centros.insertar(c); //Lo insertamos en el ABB

    cout << endl << "Centro insertado correctamente:" << endl;
    centros.mostrar(); //Mostramos el estado del sistema
}

//-----------------------------------------------------------------------------------------------//

//Opcion 2: pide un id y elimina ese centro del arbol con todas sus ventas
void napoli::borrarCentro()
{
    int id; //Identificador del centro que se quiere borrar

    cout << "ID del centro (100-999): ";

    //Validamos el identificador
    if(!leerEntero(id) || id < 100 || id > 999)
    {
        cout << "\nError: el identificador debe ser un numero de 3 cifras (100-999)." << endl;
        return;
    }

    //Comprobamos que existe
    if(!idYaEnSistema(id))
    {
        //Si no existe
        cout << "\nNo existe un centro con el identificador " << id << " en el sistema." << endl;
    }
    else
    {
        centros.eliminar(id); //Si existe, lo eliminamos del ABB

        cout << endl << "Centro eliminado correctamente:" << endl;
        centros.mostrar(); //Mostramos el estado del sistema
    }
}

//-----------------------------------------------------------------------------------------------//

//Opcion 3: pide un id y muestra la localidad y las ventas de ese centro
void napoli::mostrarVentasCentro()
{
    int id; //Identificador del centro que se quiere consultar

    cout << "ID del centro (100-999): ";

    //Validamos el identificador
    if(!leerEntero(id))
    {
        cout << "\nError: el identificador no es un numero valido." << endl;
        return;
    }

    //Comprobamos que el centro existe
    Centro c;
    if(!centros.buscar(id, c))
    {
        cout << "\nError: no existe ningun centro con el identificador " << id << "." << endl;
        return;
    }
    else
    {
        mostrarCentro(c); //Mostramos el centro
    }
}

//-----------------------------------------------------------------------------------------------//

//Opcion 4: pide un id_venta y lo busca en todos los centros
void napoli::buscarVenta()
{
    string id; //Identificador de la venta que se busca
    Venta v;   //Aqui se guardara la venta encontrada

    cout << "ID de la venta (formato V12345): ";
    cin >> id;

    //Buscamos la venta en todos los centros del arbol
    if(!centros.buscar(id, v))
    {
        //Si no existe
        cout << "\nError: no existe ninguna venta con el identificador " << id << "." << endl;
    }
    else
    {
        //Si existe
        cout << endl << "Venta encontrada:" << endl;
        mostrarVenta(v); //Mostramos la venta
    }
}

//-----------------------------------------------------------------------------------------------//

//Opcion 5: elimina una venta por su identificador
void napoli::extraerVenta()
{
    string id; //Identificador de la venta que se quiere extraer
    Venta v;   //Aqui se guardara la venta extraida

    cout << "ID de la venta (formato V12345): ";
    cin >> id;

    //Buscamos la venta para comprobar que existe y guardar sus datos
    if(!centros.buscar(id, v))
    {
        cout << "\nError: no existe ninguna venta con el identificador " << id << "." << endl;
        return;
    }

    //La quitamos de la lista de su centro
    centros.eliminar(id);

    //Mostramos la venta que se ha extraido
    cout << endl << "Venta extraida correctamente:" << endl;
    mostrarVenta(v);
}

//-----------------------------------------------------------------------------------------------//

//Opcion 6: traslada una venta a otro centro
void napoli::trasladarVenta()
{
    string id;      //Identificador de la venta que se quiere trasladar
    int id_destino; //Identificador del centro de destino
    Venta v;        //Venta encontrada (todavia en su centro de origen)

    cout << "ID de la venta (formato V12345): ";
    cin >> id;

    //Comprobamos que la venta existe
    if(!centros.buscar(id, v))
    {
        cout << "\nError: no existe ninguna venta con el identificador " << id << "." << endl;
        return;
    }

    //Pedimos y validamos el centro de destino
    cout << "ID del centro de destino (100-999): ";
    if(!leerEntero(id_destino) || id_destino < 100 || id_destino > 999)
    {
        cout << "Error: el identificador debe ser un numero de 3 cifras (100-999)." << endl;
        return;
    }

    //Comprobamos que el centro de destino existe
    if(!centros.estaEnArbol(id_destino))
    {
        cout << "\nError: no existe ningun centro con el identificador " << id_destino << "." << endl;
        return;
    }

    //Si la venta ya esta en el centro de destino, no se traslada
    if(v.id_centro == id_destino)
    {
        cout << "\nError: la venta ya pertenece al centro " << id_destino << "." << endl;
        return;
    }

    //Quitamos la venta de su centro de origen
    centros.eliminar(id);

    //Actualizamos su centro y la anyadimos al final de la lista del destino
    v.id_centro = id_destino;
    centros.insertar(v);

    cout << "\nVenta " << id << " trasladada al centro " << id_destino << " correctamente." << endl;
}

//-----------------------------------------------------------------------------------------------//

//Opcion 7: muestra estadisticas de los centros
void napoli::mostrarEstadisticas()
{
    centros.mostrarEstadisticas(); //Mostramos las estadísticas
}

//-----------------------------------------------------------------------------------------------/

//Opcion 8: genera otro lote de N_VENTAS y lo distribuye entre los centros
void napoli::generarYDistribuirVentas()
{
    Lista ventas; //Lista temporal para las nuevas ventas

    generarVentas(ventas); //Generamos las ventas nuevas

    cout << "Ventas nuevas:" << endl;
    ventas.mostrar(); //Mostramos las ventas generadas

    distribuirVentas(ventas); //Distribuimos las ventas

    cout << "\nVentas distribuidas. Estado del arbol:" << endl;
    centros.mostrar(); //Mostramos el estado del sistema
}
