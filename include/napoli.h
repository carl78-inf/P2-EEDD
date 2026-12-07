#ifndef NAPOLI_H
#define NAPOLI_H

#include <Arbol.h>

#define N_CENTROS 10

#define N_VENTAS 30

//Clase Napoli (cadena de pizzerias)
class napoli
{
    private:
        Arbol centros; //ABB con todos los centros de la cadena

        //Métodos auxiliares para comprobar si un identificador está registrado en el sistema
        bool idYaEnSistema(int id_centro);   //Devuelve True si el id_centro está en el ABB
        bool idYaEnSistema(string id_venta); //Devuelve True si el id_venta está en el ABB

        //Métodos auxiliares para la generación aleatoria y distribución de Centros Ventas
        void generarCentros();                //Genera N_CENTROS y los inserta en el ABB
        void generarVentas(Lista& ventas);    //Genera N_VENTAS y las inserta en la lista ventas
        void distribuirVentas(Lista& ventas); //Distribuye las ventas de la lista en sus centros correspondientes
        void crearDatosIniciales();           //Crea los datos iniciales del sistema (constructor)

        //Métodos auxiliares para pedir datos al usuario
        bool leerEntero(int& valor); //Lee un entero positivo por teclado y lo valida
        int pedirLocalidad();        //Lee una localidad de la lista mostrada y la valida

    public:
        napoli();          //Constructor
        virtual ~napoli(); //Destructor

        void insertarCentro();           //Opcion 1: pide un id y una localidad y crea un centro manualmente
        void borrarCentro();             //Opcion 2: pide un id y elimina ese centro del arbol con todas sus ventas
        void mostrarVentasCentro();      //Opcion 3: pide un id y muestra la localidad y las ventas de ese centro
        void buscarVenta();              //Opcion 4: pide un id_venta y lo busca en todos los centros
        void extraerVenta();             //Opcion 5: elimina una venta por su identificador (PENDIENTE)
        void trasladarVenta();           //Opcion 6: traslada una venta a otro centro (PENDIENTE)
        void mostrarEstadisticas();      //Opcion 7: muestra estadisticas de los centros
        void generarYDistribuirVentas(); //Opcion 8: genera otro lote de N_VENTAS y lo distribuye entre los centros
    };

#endif // NAPOLI_H
