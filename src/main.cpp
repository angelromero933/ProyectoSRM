#include <iostream>
#include <sqlite3.h>
#include "ManagerDB.h"

using namespace std;

int main(int argc, char *argv[]) {
	int opcionCrud = 0, respu2 = 0;
	ManagerDB db("../assets/SRM.db");
	
	db.Init();	
	
	do{
		cout<< "╔═════════════════════════════════════════════╗" 				  <<endl;
		cout<< "║\033[1;35m Programa Simulador de Reproductor de Musica\033[0m ║" << endl;
		cout<< "╠═════════════════════════════════════════════╣" 				  <<endl;
		cout<< "║\033[1;34m 1. Listar Canciones\033[0m                         ║" <<endl;
		cout<< "║\033[1;34m 2. Agregar Cancion\033[0m                          ║" <<endl;
		cout<< "║\033[1;34m 3. Actualizar Cancion\033[0m                       ║" <<endl;
		cout<< "║\033[1;34m 4. Borrar Cancion\033[0m                           ║" <<endl;
		cout<< "║\033[1;34m 5. Listar playlists\033[0m                         ║" <<endl;
		cout<< "╠═════════════════════════════════════════════╣" 			      <<endl;
		cout<< "║\033[1;31m 6. Salir\033[0m                                    ║" <<endl;
		cout<< "╚═════════════════════════════════════════════╝" 			      <<endl;
		
		cout<< "\nIngrese valor de opcion, 1-6: ";
		cin>>opcionCrud;
		db.limpiarBuffer();
		switch (opcionCrud){ 
			case 1:{ 
				cout<< "1: Listar Canciones\n" <<endl;
				db.Read();
				break;
			}
			case 2:{ 
				cout<< "2: Agregar Cancion\n" <<endl;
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
			case 3:{ 
				cout<< "3: Actualizar Cancion\n" <<endl;
				db.Read();
				int  id;
				cout<< "\nIngrese id de cancion a Actualizar: "; cin>>id;
				db.Update(id);
				break;
			}
			case 4:{
				cout<< "4: Borrar Cancion\n" <<endl;
				db.Read();
				int  id;
				cout<< "\nIngrese id de cancion a eliminar: "; cin>>id;
				db.Delete(id);
				break;
			}
			case 5:{ 
				cout<< "5: Listar playlists\n" <<endl;
				break;
			}
			case 6:{
				cout<< "\n6: Salir "<<endl;
				exit(0);
				break;
			}
			default:{
				cout<< "\033[31mNumero fuera de rango, <0 o >6\033[0m" <<endl;
			}
		}
		cout<< "\n\033[32mDesea realizar otra operacion?: 0 para Salir, cualquier tecla para quedarse: \033[0m";
		cin>>respu2;
		system("clear");
	} while(respu2 != 0);
	
	cout<< "\033[32m<--- Programa Terminado --->\033[0m" <<endl;
	return 0;
}
