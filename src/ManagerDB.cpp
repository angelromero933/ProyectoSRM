#include "ManagerDB.h"
#include <limits> 
ManagerDB:: ManagerDB(const string &direccion ) : m_direccion(direccion), m_db(nullptr), m_conectado(false){}

ManagerDB::~ManagerDB(){
    if (m_db) {
        for(auto c : m_canciones) delete c;
        
        sqlite3_close(m_db);
        cout << "Base de datos cerrada" << endl;
    }
}

bool ManagerDB:: Init(){
    int rc = sqlite3_open(m_direccion.c_str(), &m_db); //con 1 punto o 2?, lo tengo con dos jsjs
	
	if (rc != SQLITE_OK) {
		cerr << "E R R O R: No se Pudo Abrir BD: " << sqlite3_errmsg(m_db) << endl;
		return false;
	}
    m_conectado = true;

    const char* createTableQuery = 
        "CREATE TABLE IF NOT EXISTS cancion ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "nombre TEXT, "
        "album TEXT, "
        "artista TEXT, "
        "duracion REAL, " // FLOAT se almacena como REAL en SQLite
        "lanzamiento INTEGER, "
        "url TEXT UNIQUE);";
        
    rc = sqlite3_exec(m_db, createTableQuery, 0, 0, 0);
    if (rc != SQLITE_OK) {
        cerr << "Cannot create table: " << sqlite3_errmsg(m_db) << endl;
        sqlite3_close(m_db);
        return rc;
    }

    cout << "Base de datos Conectada: " << m_direccion << endl;
    return true;
}

bool ManagerDB::Add(Cancion &m_cancion) {
    /*-Define la consulta SQL con marcadores de posición ?
      -Estos ? son placeholders que luego se reemplazarán con valores reales*/
    const char* insertQuery = 
        "INSERT OR IGNORE INTO cancion (nombre, album, artista, duracion, lanzamiento, url) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    /*-Compila la consulta SQL en un objeto interno
      -SQLite valida la sintaxis
      -No ejecuta la consulta, solo la "prepara"
      -rc contiene el código de resultado (SQLITE_OK = éxito) */    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare insert statement: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    //Enlazar las variables a los marcadores '?' por su índice (empezando en 1, 0 es col id)
    sqlite3_bind_text(stmt, 1, m_cancion.VerNombre().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, m_cancion.VerAlbum().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, m_cancion.VerArtista().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, m_cancion.VerDuracion());
    sqlite3_bind_int(stmt, 5, m_cancion.VerLanzamiento());
    sqlite3_bind_text(stmt, 6, m_cancion.VerUrl().c_str(), -1, SQLITE_TRANSIENT);

    /*-Ejecuta la consulta preparada, Para INSERT/UPDATE/DELETE: Devuelve SQLITE_DONE cuando termina*/
    rc = sqlite3_step(stmt);
    
    /*-Libera la memoria usada por la sentencia preparada
      -IMPORTANTE: Siempre debes llamarla para evitar fugas de memoria
      -Después de sqlite3_finalize, stmt ya no es válido*/
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    m_cancion.setId(sqlite3_last_insert_rowid(m_db));
    cout << "Canción agregada con ID: " << m_cancion.VerId() << endl;

    return true;
}

bool ManagerDB:: Read(){
    const char* selectQuery = "SELECT * FROM cancion;";
	sqlite3_stmt* stmt;
	
	int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R:  preparando SELECT: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
	
	for (auto c : m_canciones){
        delete c;
    } 
    m_canciones.clear();
	
    while (sqlite3_step(stmt) == SQLITE_ROW) {
		int id = sqlite3_column_int(stmt, 0);
		string nombre = (char*)sqlite3_column_text(stmt, 1);
		string album = (char*)sqlite3_column_text(stmt, 2);
		string artista = (char*)sqlite3_column_text(stmt, 3);
		double duracion = sqlite3_column_double(stmt, 4);
		int lanzamiento = sqlite3_column_int(stmt, 5);
		string url = (char*)sqlite3_column_text(stmt, 6);
		
		Cancion* c = new Cancion(id, nombre, album, artista, duracion, lanzamiento, url);
        m_canciones.push_back(c);
        //m_miLista.Agregar_cancion(*c);
	}
	
	sqlite3_finalize(stmt);

    ListarCanciones();
	/*cout << "Se cargaron canciones de la DB:" << endl;
	m_miLista.Mostrar_lista();
	
	cout << "\nActual es: " << m_miLista.actual-> dato.m_nombre << endl;
	m_miLista.Siguiente_cancion();
	
	cout << "Siguiente es: " << m_miLista.actual-> dato.m_nombre << endl;*/

	return true;
}

bool ManagerDB:: Update(int upd){
    const char* selectQuery = "UPDATE cancion SET nombre = ?, album = ?, artista = ?, duracion = ?, lanzamiento = ?, url = ? WHERE id = ?;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R:  preparando UPDATE: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    Cancion cancionEncontrada;
    for(auto c : m_canciones){
        if (c->VerId() == upd) {
            cancionEncontrada = *c;
            break;
        }
    }
    int opcion = 0;
    cout<<"\033[1;34m1. Cambiar Nombre\033[0m"<<endl;
    cout<<"\033[1;34m2. Cambiar Artista\033[0m"<<endl;
    cout<<"\033[1;34m3. Cambiar Album\033[0m"<<endl;
    cout<<"\033[1;34m4. Cambiar Duracion\033[0m"<<endl;
    cout<<"\033[1;34m5. Cambiar Lanzamiento\033[0m"<<endl;
    cout<<"\033[1;34m6. Cambiar Url\033[0m"<<endl;
    cout<<"\033[1;34m7. Cambiar Todo\033[0m"<<endl;

    cout<<"ingrese opcion a cambiar: ";  
    cin>>opcion;
    limpiarBuffer();
    
    switch(opcion){     //Cambiar solo el señalado en cd case, excepto el 7
        case 1:{
            cout<<"\nCambiar Nombre ...";
            cancionEncontrada.IngresarNombre();
            break;
        }
        case 2:{
            cout<<"\nCambiar Artista ...";
            cancionEncontrada.IngresarNombreArtista();
            break;
        }
        case 3:{
            cout<<"\nCambiar Album ...";
            cancionEncontrada.IngresarNombreAlbum();
            break;
        }
        case 4:{
            cout<<"\nCambiar Duracion ...";
            cancionEncontrada.IngresarDuracion();
            break;
        }
        case 5:{
            cout<<"\nCambiar Lanzamiento ...";
            cancionEncontrada.IngresarLanzamiento();
            break;
        }
        case 6:{
            cout<<"\nCambiar Url ...";
            cancionEncontrada.IngresarUrl();
            break;
        }
        case 7:{
            cout<<"\nCambiar Todo ...\n";
            cancionEncontrada.IngresarNombre();
            cancionEncontrada.IngresarNombreAlbum();
            cancionEncontrada.IngresarNombreArtista();
            cancionEncontrada.IngresarDuracion();
            cancionEncontrada.IngresarLanzamiento();
            cancionEncontrada.IngresarUrl();
            break;
        }
        default:{
            cout<<"Opcion fuera de Rango: <0 o > 7"<<endl;
            sqlite3_finalize(stmt);
            return false;
        }
    }

    sqlite3_bind_text(stmt, 1, cancionEncontrada.VerNombre().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, cancionEncontrada.VerAlbum().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, cancionEncontrada.VerArtista().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, cancionEncontrada.VerDuracion());
    sqlite3_bind_int(stmt, 5, cancionEncontrada.VerLanzamiento());
    sqlite3_bind_text(stmt, 6, cancionEncontrada.VerUrl().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, upd);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        cerr << "Cannot update data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    cout<<"Cancion con id " << upd << " Actualizada correctamente"<<endl;
    return rc == SQLITE_DONE;
}

void ManagerDB:: limpiarBuffer() {//borrar y reiniciar la entrada de la consola cuando ocurre un error o quedan datos acumulados
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool ManagerDB:: Delete(int del){
    const char* selectQuery = "DELETE FROM cancion WHERE id = ?;";
	sqlite3_stmt* stmt;

	int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R:  preparando DELETE: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, del);

    for (size_t i = 0; i < m_canciones.size(); ++i) {
        if (m_canciones[i]->VerId() == del) {
            m_canciones.erase(m_canciones.begin() + i); //borro el elemento con el id indicado, borrando la cancion de la BD y del vector 
            break; 
        }
    }

    cout<<"\nCancion con id " << del << " Eliminada correctamente\n"<<endl;
    rc = sqlite3_step(stmt);
    
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    return rc == SQLITE_DONE;
}