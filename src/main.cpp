#include <iostream>
#include <sqlite3.h>
#include <limits>
#include "ManagerDB.h"

using std::cout;
using std::endl;

int main(int argc, char *argv[]) {
    int opcionCrud = 0;
    ManagerDB db("../assets/SRM.db");
    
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
        cout << "| [5]. Listar Playlist                        |" << endl;
        cout << "| [6]. Escuchar Cancion                       |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| [0]. Salir                                  |" << endl;
        cout << "+---------------------------------------------+" << endl;
        
        cout << "\nIngrese valor de opcion, 1-6: ";
        cin >> opcionCrud;
        db.limpiarBuffer();
        opcionCrud = db.ValidarRango(opcionCrud, 0, 6);
        db.limpiarBuffer();
        switch (opcionCrud) { 
            case 1: { 
                db.Read(); // Asegura datos frescos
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
                int id;
                id = db.ValidarRango(db.ValidarEntero(id), 1, 7);
                cout << "\nIngrese id de cancion a Actualizar: "; 
                cin >> id;
                db.limpiarBuffer();
                db.Update(id);
                break;
            }
            case 4: {
                cout << "4: Borrar Cancion\n" << endl;
                db.Read();
                db.ListarCanciones();
                int id;
                cout << "\nIngrese id de cancion a eliminar: "; 
                cin >> id;
                if (cin.fail()) {
                    id = -1; // Forzamos un valor inválido para activar el validador
                } else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                db.Delete(db.ValidarEntero(id));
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
                int id;
                cout << "\nIngrese id de cancion a escuchar: "; 
                cin >> id;
                if (cin.fail()) {
                    id = -1; // Forzamos un valor inválido para activar el validador
                } else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');// Si ingresó un número bien, limpiamos el ENTER sobrante del buffer
                }
                db.EscucharCancion(db.ValidarEntero(id));
                
                break;
            }
            case 0: {
                cout << "\nSaliendo del programa..." << endl;
                break;
            }
            default: {
                cout << "\nOpcion invalida. Debe ser un numero entre 0 y 5" << endl;
                break;
            }
        }

        if (opcionCrud != 0) {
            cout << "\nPresione ENTER para continuar...";
            cin.get();
            system("clear");
        }
    } while (opcionCrud != 0);
    
    cout << "<--- Programa Terminado --->" << endl;
    return 0;
}