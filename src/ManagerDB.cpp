#include "ManagerDB.h"

ManagerDB:: ManagerDB(const string &direccion ) : m_direccion(direccion), m_db(nullptr), m_conectado(false){

}

ManagerDB::~ManagerDB(){
    if (m_db) {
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

    // 2. Crear la tabla 'cancion' con la nueva estructura
    const char* createTableQuery = 
        "CREATE TABLE IF NOT EXISTS cancion ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "nombre TEXT, "
        "album TEXT, "
        "artista TEXT, "
        "duracion REAL, " // FLOAT se almacena como REAL en SQLite
        "lanzamiento INTEGER, "
        "url TEXT);";
        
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
    //Parametrización de Consultas o Prepared Statements son los ?, como indices p prox variables
    const char* insertQuery = 
        "INSERT OR IGNORE INTO cancion (nombre, album, artista, duracion, lanzamiento, url) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare insert statement: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    //Enlazar las variables a los marcadores '?' por su índice (empezando en 1)
    sqlite3_bind_text(stmt, 1, m_cancion.m_nombre.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, m_cancion.m_album.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, m_cancion.m_artista.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, m_cancion.m_duracion);
    sqlite3_bind_int(stmt, 5, m_cancion.m_lanzamiento);
    sqlite3_bind_text(stmt, 6, m_cancion.m_url.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    m_cancion.m_id = sqlite3_last_insert_rowid(m_db);
    
    cout << "Canción agregada con ID: " << m_cancion.m_id << endl;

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
	
	// 2. ESTE WHILE ES TU DAO
	while (sqlite3_step(stmt) == SQLITE_ROW) {
		int id = sqlite3_column_int(stmt, 0);
		string nombre = (char*)sqlite3_column_text(stmt, 1);
		string album = (char*)sqlite3_column_text(stmt, 2);
		string artista = (char*)sqlite3_column_text(stmt, 3);
		double duracion = sqlite3_column_double(stmt, 4);
		int lanzamiento = sqlite3_column_int(stmt, 5);
		string url = (char*)sqlite3_column_text(stmt, 6);
		
		Cancion c(id, nombre, album, artista, duracion, lanzamiento, url);
		m_miLista.Agregar_cancion(c); // 3. en vez de cout, la guardÃ¡s en la lista
	}
	
	sqlite3_finalize(stmt);
	
	cout << "Se cargaron canciones de la DB:" << endl;
	m_miLista.Mostrar_lista();
	
	cout << "\nActual es: " << m_miLista.actual-> dato.m_nombre << endl;
	m_miLista.Siguiente_cancion();
	
	cout << "Siguiente es: " << m_miLista.actual-> dato.m_nombre << endl;

	return rc == SQLITE_DONE;
}

bool ManagerDB:: Update(){

}

bool ManagerDB:: Delete(){

}