#include <iostream>
#include "ManagerDB.h"
#include "Utilidades.h"

using namespace std;

int main(int argc, char *argv[]) {
    limpiarPantalla();
    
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
        cout << "| [5]. Menu Playlists                         |" << endl;
        cout << "| [6]. Escuchar Cancion                       |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| [0]. Salir                                  |" << endl;
        cout << "+---------------------------------------------+" << endl;
        
        cout << "Ingrese valor de opcion, 1-6: "<<endl;
        opcionCrud = ValidarEntero();
        opcionCrud = ValidarRango(opcionCrud, 0, 6);
        switch (opcionCrud) { 
            case 1: { 
                db.Read();
                db.ListarCanciones();
                break;
            }
            case 2: { 
                cout << "2: Agregar Cancion" << endl;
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
                cout << "3: Actualizar Cancion" << endl;
                db.Read();
                if (db.sinCanciones()) {
                    cout<<"no hay canciones"<<endl;
                    break;  
                }
                db.ListarCanciones();
                cout << "\nIngrese id de cancion a Actualizar: "<<endl;
                int i = ValidarEntero();
                db.Update(i);
                break;
            }
            case 4: {
                cout << "4: Borrar Cancion" << endl;
                db.Read();
                if (db.sinCanciones()) {
                    cout<<"no hay canciones"<<endl;
                    break;  
                }
                db.ListarCanciones();
                cout << "\nIngrese id de cancion a eliminar: "<<endl; 
                db.Delete( ValidarEntero() );
                break;
            }
            case 5: {
                cout << "5: Menu Playlists\n" << endl;
                db.MenuPlaylists();
                break;
            }
            case 6: {
                cout << "6: Escuchar Cancion" << endl;
                db.Read();
                if (db.sinCanciones()) {
                    cout<<"no hay canciones"<<endl;
                    break;  
                }
                db.ListarCanciones();
                cout << "\nIngrese id de cancion a escuchar: "<<endl; 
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