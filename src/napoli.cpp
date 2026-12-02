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
    // Recorremos todas las ventas de la lista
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
    ventas.mostrar();      //Mostramos las ventas generadas

    cout << endl << "Pulse Enter para distribuir las ventas" << endl;
    cin.get(); //Esperamos hasta que el usuario pulse Enter

    distribuirVentas(ventas); //Distribuimos las ventas en sus centros correspondientes

    cout << "Ventas distribuidas. Estado del arbol:" << endl;
    centros.mostrar(); //Mostramos el estado del sistema
}

//-----------------------------------------------------------------------------------------------//

// ----------------------------------------------------------------------------
// Lee un entero positivo por teclado.
//
// Por que no usar directamente "cin >> valor"?
// Porque si el usuario escribe letras, cin queda en estado de error y habria
// que limpiarlo. Aqui se lee el texto y se comprueba caracter a caracter:
//
//   "381" -> '3' (numero = 3)
//            '8' (numero = 38)
//            '1' (numero = 381)
//
// Devuelve false si algun caracter no es un digito o si el texto esta vacio.
// El numero final se guarda en "valor", que es un parametro por referencia.
// ----------------------------------------------------------------------------
bool napoli::leerEntero(int& valor)
{
    string texto;      // Lo que escribe el usuario, como texto
    int numero = 0;    // Numero que vamos construyendo

    cin >> texto; // Leemos la entrada como texto

    // Recorremos el texto caracter a caracter
    for(int i = 0; i < (int)texto.length(); i++)
    {
        // Si algun caracter no esta entre '0' y '9', no es un numero
        if(texto[i] < '0' || texto[i] > '9')
        {
            return false;
        }

        // Convertimos el caracter a digito y lo anyadimos al final:
        // numero = numero * 10 + digito
        // Ejemplo: 3 -> 38 -> 381
        numero = numero * 10 + (texto[i] - '0');
    }

    // Guardamos el resultado en la variable del llamador
    valor = numero;
    return true;
}

// ----------------------------------------------------------------------------
// Muestra las localidades numeradas (1..21) y pide una opcion.
// ----------------------------------------------------------------------------
int napoli::pedirLocalidad()
{
    int opcion;

    cout << endl << "Localidades disponibles:" << endl;

    // Mostramos las N_LOCALIDADES localidades con un numero delante.
    // (Localidad)(i - 1) convierte el numero 1..21 al indice 0..20 del enum.
    for(int i = 1; i <= N_LOCALIDADES; i++)
    {
        cout << "  " << i << ". " << localidadToString((Localidad)(i - 1)) << endl;
    }

    cout << "Localidad (1-" << N_LOCALIDADES << "): ";

    // Validamos que sea un numero y que este dentro del rango
    if(!leerEntero(opcion) || opcion < 1 || opcion > N_LOCALIDADES)
    {
        return -1; // Opcion no valida
    }

    return opcion - 1; // El enum Localidad empieza en 0
}


// ----------------------------------------------------------------------------
// OPCION 1: insertar un centro manualmente.
//
// Pasos:
//   1. Pedir el id y comprobar que es un numero entre 100 y 999.
//   2. Comprobar que no existe ya. Si existe, informar y NO tocar el arbol.
//   3. Pedir la localidad.
//   4. Crear el Centro (su lista de ventas se crea vacia).
//   5. Insertarlo en el ABB.
//   6. Mostrarlo por pantalla como confirmacion.
// ----------------------------------------------------------------------------
void napoli::insertarCentro()
{
    int id;        // Identificador del nuevo centro
    int localidad; // Indice del enum Localidad elegido

    cout << "ID del centro (100-999): ";

    // PASO 1: validar que el id sea un numero de 3 cifras
    if(!leerEntero(id) || id < 100 || id > 999)
    {
        cout << "Error: el identificador debe ser un numero de 3 cifras (100-999)." << endl;
        return;
    }

    // PASO 2: si ya existe un centro con ese id, no se modifica el arbol
    if(centros.estaEnArbol(id))
    {
        cout << "Error: ya existe un centro con el identificador " << id
             << ". No se modifica el arbol." << endl;
        return;
    }

    // PASO 3: pedir la localidad
    localidad = pedirLocalidad();

    if(localidad == -1)
    {
        cout << "Error: localidad no valida. No se inserta el centro." << endl;
        return;
    }

    // PASO 4: crear el centro con su lista de ventas vacia
    Centro c;
    c.id_centro = id;
    c.localidad = (Localidad)localidad;

    // PASO 5: insertarlo en el ABB (ordenado por id_centro)
    centros.insertar(c);

    // PASO 6: mostrar el centro recien creado
    cout << endl << "Centro insertado correctamente:" << endl;
    centros.mostrar();
}


// ----------------------------------------------------------------------------
// OPCION 2: borrar un centro por su identificador.
//
// Pasos:
//   1. Pedir el id y comprobar que es un numero de 3 cifras.
//   2. Comprobar que existe en el sistema.
//   3. Si existe, Arbol::eliminar(id) borra el nodo y libera su lista de ventas.
//   4. Mostrar el estado del arbol tras el borrado.
// Si no existe, informar y no modificar nada.
// ----------------------------------------------------------------------------
void napoli::borrarCentro()
{
    int id; // Identificador del centro que se quiere borrar

    cout << "ID del centro (100-999): ";

    // PASO 1: validar el identificador
    if(!leerEntero(id) || id < 100 || id > 999)
    {
        cout << "Error: el identificador debe ser un numero de 3 cifras (100-999)." << endl;
        return;
    }

    // PASO 2: comprobar que existe
    if(!idYaEnSistema(id))
    {
        // PASO 2a: no existe -> informar y no hacer nada
        cout << "No existe un centro con el identificador " << id << " en el sistema." << endl;
    }
    else
    {
        // PASO 3: existe -> eliminarlo del ABB (y con el, su lista de ventas)
        centros.eliminar(id);

        // PASO 4: mostrar el estado del sistema
        cout << endl << "Centro eliminado correctamente:" << endl;
        centros.mostrar();
    }
}


// ----------------------------------------------------------------------------
// OPCION 3: mostrar la localidad y las ventas de un centro.
//
// Pasos:
//   1. Pedir el id y validar que sea un numero.
//   2. Comprobar que el centro existe.
//   3. centros.buscar(id, c) devuelve una copia del centro en c.
//   4. mostrarCentro(c) muestra su localidad y sus ventas en orden.
//      Si la lista esta vacia, muestra el mensaje correspondiente.
// ----------------------------------------------------------------------------
void napoli::mostrarVentasCentro()
{
    int id; // Identificador del centro que se quiere consultar

    cout << "ID del centro (100-999): ";

    // PASO 1: validar que sea un numero
    if(!leerEntero(id))
    {
        cout << "Error: el identificador no es un numero valido." << endl;
        return;
    }

    // PASO 2: comprobar que el centro existe
    Centro c;
    if(!centros.buscar(id, c))
    {
        cout << "Error: no existe ningun centro con el identificador " << id << "." << endl;
        return;
    }
    else
    {
        // PASO 4: mostrar su localidad y sus ventas
        mostrarCentro(c);
    }
}


// ----------------------------------------------------------------------------
// OPCION 4: buscar una venta por su identificador en todos los centros.
//
// Pasos:
//   1. Pedir el id_venta.
//   2. centros.buscar(id, v) recorre el arbol y busca la venta.
//   3. Si no existe, informar del error.
//   4. Si existe, mostrar la cabecera de la tabla y la fila de la venta.
//
// La busqueda no modifica el arbol ni el orden de las listas.
// ----------------------------------------------------------------------------
void napoli::buscarVenta()
{
    string id; // Identificador de la venta que se busca
    Venta v;   // Aqui se guardara la venta encontrada

    cout << "ID de la venta (formato V12345): ";
    cin >> id;

    // PASO 2: buscar la venta en todos los centros del arbol
    if(!centros.buscar(id, v))
    {
        // PASO 3: no existe
        cout << "Error: no existe ninguna venta con el identificador " << id << "." << endl;
    }
    else
    {
        // PASO 4: existe -> mostrar los datos de la venta
        cout << endl << "Venta encontrada:" << endl;

        mostrarVenta(v); //Mostramos la venta
    }
}

//-----------------------------------------------------------------------------------------------//

// ----------------------------------------------------------------------------
// OPCION 5: extraer una venta (PENDIENTE).
//
// Cuando se implemente deberia:
//   1. Pedir el id_venta.
//   2. Localizar la venta y su centro (recorriendo el arbol y las listas).
//   3. Eliminarla de la lista del centro con Lista::eliminar(posicion).
//   4. Si no existe, informar y no modificar ninguna estructura.
// ----------------------------------------------------------------------------
void napoli::extraerVenta()
{
    // Sin implementar
}

//-----------------------------------------------------------------------------------------------//

// ----------------------------------------------------------------------------
// OPCION 6: trasladar una venta a otro centro (PENDIENTE).
//
// Cuando se implemente deberia:
//   1. Pedir el id_venta y el id_centro de destino.
//   2. Comprobar que existen la venta y el centro de destino.
//   3. Extraer la venta de la lista de su centro de origen.
//   4. Actualizar v.id_centro al centro destino.
//   5. Insertarla al final de la lista del centro destino.
//   6. Si algo no existe o el origen es el mismo que el destino, no hacer nada
//      e informar del error.
// ----------------------------------------------------------------------------
void napoli::trasladarVenta()
{
    // Sin implementar
}

//-----------------------------------------------------------------------------------------------//

// ----------------------------------------------------------------------------
// OPCION 7: mostrar estadisticas de los centros (PENDIENTE).
//
// Cuando se implemente deberia recorrer el ABB y las listas para calcular:
//   - numero de ventas y de pizzas vendidas en cada centro,
//   - pizza mas vendida en total (sumando unidades),
//   - centro con mas pizzas vendidas.
// No se deben usar contadores globales: se calcula en el momento de pedirlo.
// ----------------------------------------------------------------------------
void napoli::mostrarEstadisticas()
{
    centros.mostrarEstadisticas();
}


// ----------------------------------------------------------------------------
// OPCION 8: generar otro lote de N_VENTAS y distribuirlo.
//
// Pasos:
//   1. Crear una lista temporal vacia.
//   2. generarVentas(ventas): crea N_VENTAS ventas nuevas, asignadas a centros
//      que ya existen.
//   3. Mostrar las ventas generadas.
//   4. distribuirVentas(ventas): anyadirlas al final de las listas de sus
//      centros. No se sustituyen las ventas anteriores.
//   5. Mostrar el estado final del arbol.
// ----------------------------------------------------------------------------
void napoli::generarYDistribuirVentas()
{
    Lista ventas; // Lista temporal para las nuevas ventas

    // PASO 2: generar las ventas nuevas
    generarVentas(ventas);

    // PASO 3: mostrarlas antes de repartirlas
    cout << "Ventas nuevas:" << endl;
    ventas.mostrar();

    // PASO 4: repartirlas entre los centros existentes
    distribuirVentas(ventas);

    // PASO 5: mostrar el estado final
    cout << "\nVentas distribuidas. Estado del arbol:" << endl;
    centros.mostrar();
}
