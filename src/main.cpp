#include <iostream>
#include <sqlite3.h>
#include "ManagerDB.h"

using namespace std;

int main(int argc, char *argv[]) {
	int resp = 0, respu2 = 0;
	ManagerDB db("../assets/SRM.db");
	
	db.Init();	
	
	do{
		cout << "\n\033[1;34m<--- Programa Simulador de Reproductor de Musica --->\033[0m" << endl;
		cout<<"\033[1;34m1. Listar Canciones\033[0m"<<endl;
		cout<<"\033[1;34m2. Agregar Cancion\033[0m"<<endl;
		cout<<"\033[1;34m3. Actualizar Cancion\033[0m"<<endl;
		cout<<"\033[1;34m4. Borrar Cancion\033[0m"<<endl;
		cout<<"\033[1;34m5. Listar playlists\033[0m"<<endl;
		cout<<"\033[1;34m6. Salir\033[0m"<<endl;
		
		cout<<"\nIngrese valor de opcion, 1-6: ";
		cin>>resp;
		switch (resp){ 
			case 1:{ 
				cout<<"\n1: Listar Canciones "<<endl;
				db.Read();
				break;
			}
			case 2:{ 
				cout<<"\n2: Agregar Cancion"<<endl;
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
				cout<<"\n3: Actualizar Cancion"<<endl;
				
				break;
			}
			case 4:{
				cout<<"\n4: Borrar Cancion"<<endl;
				
				break;
			}
			case 5:{ 
				cout<<"\n5: Listar playlists"<<endl;
				break;
			}
			case 6:{
				cout<<"\n6: Salir ";
				exit(0);
				break;
			}
			default:{
				cout<<"\033[31mNumero fuera de rango, <0 o >6\033[0m"<<endl;
			}
		}
		cout<<"\n\033[32mDesea realizar otra operacion?: 0 para Salir, cualquier tecla para quedarse: \033[0m";
		cin>>respu2;
		system("clear");
	} while(respu2 != 0);
	
	cout<<"\033[32m<--- Programa Terminado --->\033[0m"<<endl;
	
	

	return 0;
}
