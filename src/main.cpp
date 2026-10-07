#include <iostream>
#include <sqlite3.h>
#include <limits>
#include "ManagerDB.h"
#include "manager.h"
/*
Segun probe con la ia, borrando la carpeta build y despues hacer los pasos para compilar, por primera vez(demora), 
se deberia generar un .exe en build. Si lo copias donde quieras deberia funcioanr(cuasi portable).
Al no tener el SRM.db, lo genera pero vacio :(, asi que pegale a donde vaya uno usado

use msys2 UCRT64? algo asi era
estando en build ,con los comandos
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release    
cmake --build .
(ya con el ultimo completo deberia estar el .exe)

si hay error pasale a el cmakelists.txt a la ia pa' probar

*/


using namespace std;

int main(int argc, char *argv[]) {
    int opcionCrud = 0;
    ManagerDB db("SRM.db");
    if (!db.Init()) {
        cerr << "Error al inicializar la base de datos." << endl;
        return 1;
    }
    db.Read();  // Carga inicial de datos desde SQLite

    do {
        cout << "+---------------------------------------------+" << endl;
        cout << "| Programa Simulador de Reproductor de Musica |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| [1]. Listar Canciones                       |" << endl;
        cout << "| [2]. Agregar Cancion                        |" << endl;
        cout << "| [3]. Actualizar Cancion                     |" << endl;
        cout << "| [4]. Borrar Cancion                         |" << endl;
        cout << "| [5]. Listar Playlists                       |" << endl;
        cout << "| [6]. Escuchar Cancion                       |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| [0]. Salir                                  |" << endl;
        cout << "+---------------------------------------------+" << endl;
        
        cout << "\nIngrese valor de opcion, 1-6: ";
        opcionCrud = ValidarEntero();
        opcionCrud = ValidarRango(opcionCrud, 0, 6);
        switch (opcionCrud) { 
            case 1: { 
                db.Read();
                db.ListarCanciones();
                break;
            }
            case 2: { 
                cout << "2: Agregar Cancion\n" << endl;
                Cancion aux;
                aux.IngresarNombre();
                aux.IngresarNombreAlbum();
                aux.IngresarNombreArtista();
                aux.IngresarLanzamiento();
                aux.IngresarDuracion();
                aux.IngresarUrl();

                db.Add(aux);
                break;
            }
            case 3: { 
                cout << "3: Actualizar Cancion\n" << endl;
                db.Read();
                db.ListarCanciones();
                cout << "\nIngrese id de cancion a Actualizar: "; 
                db.Update(ValidarEntero());
                break;
            }
            case 4: {
                cout << "4: Borrar Cancion\n" << endl;
                db.Read();
                db.ListarCanciones();
                cout << "\nIngrese id de cancion a eliminar: "; 
                db.Delete( ValidarEntero() );
                break;
            }
            case 5: {
                cout << "5: Listar Playlists\n" << endl;
                db.ListarPlaylist();
                break;
            }
            case 6: {
                cout << "6: Escuchar Cancion\n" << endl;
                db.Read();
                db.ListarCanciones();
                cout << "\nIngrese id de cancion a escuchar: "; 
                db.EscucharCancion( ValidarEntero() );
                break;
            }
            case 0: {
                cout << "\nSaliendo del programa..." << endl;
                break;
            }
        }

        if (opcionCrud != 0) {
            cout << "\nPresione ENTER para continuar...";

            cin.get();
            limpiarPantalla();
        }
    } while (opcionCrud != 0);
    cout << "<--- Programa Terminado --->" << endl;
    return 0;
}