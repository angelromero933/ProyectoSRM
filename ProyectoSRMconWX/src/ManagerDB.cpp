#include "ManagerDB.h"

ManagerDB::ManagerDB(const string &direccion) : m_direccion(direccion), m_db(nullptr), m_conectado(false){}

ManagerDB::~ManagerDB(){
    if (m_db) {
        for(auto c : m_canciones) delete c;
        for(auto p : m_playlists) delete p;
        for(auto cp : m_cancionesPlaylist) delete cp;
        sqlite3_close(m_db);
    }
}

bool ManagerDB::Init(){
    int rc = sqlite3_open(m_direccion.c_str(), &m_db);
    
    if (rc != SQLITE_OK) {
        cerr << "E R R O R: No se Pudo Abrir BD: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    const char* createTableQuery = 
        "CREATE TABLE IF NOT EXISTS cancion ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "nombre TEXT, "
        "album TEXT, "
        "artista TEXT, "
        "duracion REAL, "
        "lanzamiento INTEGER, "
        "url TEXT UNIQUE);";

    const char* createTablePlaylists = 
        "CREATE TABLE IF NOT EXISTS Playlists ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "nombre TEXT NOT NULL UNIQUE);";    
        
    const char* createTablePlaylists_Canciones = 
        "CREATE TABLE IF NOT EXISTS Playlists_Canciones ("
        "playlist_id INTEGER,"
        "cancion_id INTEGER,"
        "PRIMARY KEY (playlist_id, cancion_id),"
        "FOREIGN KEY (playlist_id) REFERENCES Playlists(id) ON DELETE CASCADE,"
        "FOREIGN KEY (cancion_id) REFERENCES cancion(id) ON DELETE CASCADE);"; 

    rc = sqlite3_exec(m_db, createTableQuery, 0, 0, 0);

    if (rc != SQLITE_OK) {
        cerr << "Cannot create table cancion: " << sqlite3_errmsg(m_db) << endl;
        sqlite3_close(m_db);
        return false;
    }

    rc = sqlite3_exec(m_db, createTablePlaylists, 0, 0, 0);
    if (rc != SQLITE_OK) {
        cerr << "Cannot create table Playlists: " << sqlite3_errmsg(m_db) << endl;
        sqlite3_close(m_db);
        return false;
    }

    rc = sqlite3_exec(m_db, createTablePlaylists_Canciones, 0, 0, 0);
    if (rc != SQLITE_OK) {
        cerr << "Cannot create table Playlists_Canciones: " << sqlite3_errmsg(m_db) << endl;
        sqlite3_close(m_db);
        return false;
    }

    return true;
}
bool ManagerDB::Read(){
    const char* selectQuery = "SELECT * FROM cancion;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R:  preparando SELECT: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    
    for(auto c : m_canciones){ delete c; }
    m_canciones.clear();
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        
        const unsigned char* text_nombre   = sqlite3_column_text(stmt, 1);
        const unsigned char* text_album    = sqlite3_column_text(stmt, 2);
        const unsigned char* text_artista  = sqlite3_column_text(stmt, 3);
        const unsigned char* text_url      = sqlite3_column_text(stmt, 6);

        string nombre   = text_nombre   ? reinterpret_cast<const char*>(text_nombre)   : "";
        string album    = text_album    ? reinterpret_cast<const char*>(text_album)    : "";
        string artista  = text_artista  ? reinterpret_cast<const char*>(text_artista)  : "";
        string url      = text_url      ? reinterpret_cast<const char*>(text_url)      : "";
        double duracion = sqlite3_column_double(stmt, 4);
        int lanzamiento = sqlite3_column_int(stmt, 5);
        
        Cancion* c = new Cancion(id, nombre, album, artista, duracion, lanzamiento, url);
        m_canciones.push_back(c);
    }
    
    sqlite3_finalize(stmt);
    return true;
}

bool ManagerDB:: Add(Cancion &m_cancion) {
    const char* insertQuery = "INSERT OR IGNORE INTO cancion (nombre, album, artista, duracion, lanzamiento, url) VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare insert statement: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, m_cancion.VerNombre().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, m_cancion.VerAlbum().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, m_cancion.VerArtista().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, m_cancion.VerDuracion());
    sqlite3_bind_int(stmt, 5, m_cancion.VerLanzamiento());
    sqlite3_bind_text(stmt, 6, m_cancion.VerUrl().c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    m_cancion.setId(sqlite3_last_insert_rowid(m_db));
    return true;
}

bool ManagerDB:: Update(Cancion &m_cancion){
    const char *selectQuery = "UPDATE cancion SET nombre = ?, album = ?, artista = ?, duracion = ?, lanzamiento = ?, url = ? WHERE id = ?;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK){
        cerr << "E R R O R:  preparando UPDATE: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, m_cancion.VerNombre().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, m_cancion.VerAlbum().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, m_cancion.VerArtista().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, m_cancion.VerDuracion());
    sqlite3_bind_int(stmt, 5, m_cancion.VerLanzamiento());
    sqlite3_bind_text(stmt, 6, m_cancion.VerUrl().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, m_cancion.VerId());

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE){
        cerr << "Cannot update data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    return true;
}

bool ManagerDB::Delete(int del){
    const char *selectQuery = "DELETE FROM cancion WHERE id = ?;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK){
        cerr << "E R R O R:  preparando DELETE: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, del);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE){
        cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    for (size_t i = 0; i < m_canciones.size(); ++i){
        if (m_canciones[i]->VerId() == del){
            delete m_canciones[i]; // Liberar memoria
            m_canciones.erase(m_canciones.begin() + i);
            break;
        }
    }

    return true;
}

void ManagerDB:: ListarCancionesDePlaylist(int id_playlist) {
    for(auto cp: m_cancionesPlaylist){ delete cp; }
    m_cancionesPlaylist.clear();

    const char* selectQuery = 
        "SELECT c.id, c.nombre, c.album, c.artista, c.duracion, c.lanzamiento, c.url "
        "FROM cancion c "
        "JOIN Playlists_Canciones pc ON c.id = pc.cancion_id "
        "WHERE pc.playlist_id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R: preparando SELECT para playlist: " << sqlite3_errmsg(m_db) << endl;
        return;
    }

    sqlite3_bind_int(stmt, 1, id_playlist);

    int i = 1;
    bool hayCanciones = false;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        hayCanciones = true;
        int id = sqlite3_column_int(stmt, 0);
        string nombre = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        string album = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        string artista = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        double duracion = sqlite3_column_double(stmt, 4);
        int lanzamiento = sqlite3_column_int(stmt, 5);
        string url = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
        
        m_cancionesPlaylist.push_back(new Cancion(id, nombre, album, artista, duracion, lanzamiento, url));
    }

    if (!hayCanciones) { cout << "   (La playlist esta vacia o el ID no existe)" << endl;    }

    sqlite3_finalize(stmt);
}

bool ManagerDB:: ReadPlaylists(){
    for(auto p: m_playlists){ delete p; }
    m_playlists.clear();
    const char* selectQuery = "SELECT * FROM Playlists;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R:  preparando SELECT: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string nombre = (char*)sqlite3_column_text(stmt, 1);
        m_playlists.push_back(new Playlist(id, nombre));
    }
    sqlite3_finalize(stmt);

    return true;
}

bool ManagerDB:: AddPlaylist(const string &name){
    const char* insertQuery = "INSERT OR IGNORE INTO Playlists (nombre) VALUES (?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare insert statement: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    return true;
}

bool ManagerDB:: UpdatePlaylist(const string &name, int id_playlist){
    const char *selectQuery = "UPDATE Playlists SET nombre = ? WHERE id = ?;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK){
        cerr << "E R R O R:  preparando SET: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, id_playlist);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    return true;
}

bool ManagerDB::DeletePlaylist(int del) {
    const char* selectQuery = "DELETE FROM Playlists WHERE id = ?;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R: preparando DELETE: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, del);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    bool encontro = false;
    for (size_t i = 0; i < m_playlists.size(); ++i) {
        if (m_playlists[i]->getId() == del) {
            delete m_playlists[i]; // Liberamos la memoria del objeto Playlist
            m_playlists.erase(m_playlists.begin() + i); // Lo removemos del vector
            encontro = true;
            break; // Salimos del bucle ya que el ID es único
        }
    }

    return true;
}

bool ManagerDB:: AddCancionPlaylist(int id_cancion, int id_playlist){
    const char* insertQuery = 
        "INSERT OR IGNORE INTO Playlists_Canciones (playlist_id, cancion_id) "
        "VALUES (?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare insert statement: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, id_playlist);
    sqlite3_bind_int(stmt, 2, id_cancion);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    return true;
}

bool ManagerDB:: DeleteCancionPlaylist(int id_cancion, int id_playlist){
    const char* insertQuery = "DELETE FROM Playlists_Canciones WHERE playlist_id = ? AND cancion_id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare insert statement: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_int(stmt, 1, id_playlist);
    sqlite3_bind_int(stmt, 2, id_cancion);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    return true;
}

Playlist* ManagerDB::GetPlaylistPorIndice(int index) {
    if (index >= 0 && index < m_playlists.size()) {
        return m_playlists[index]; // Devuelve el puntero a la Playlist
    }
    return nullptr;
}

string ManagerDB::getNombrePlaylist(int id_playlist){
    const char *selectQuery = "SELECT nombre FROM Playlists WHERE id = ?;";
    sqlite3_stmt *stmt;
    string nombre = "";
    
    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK){
        cerr << "E R R O R:  preparando SELECT: " << sqlite3_errmsg(m_db) << endl;
        return "Error de Consulta"; 
    }
    
    sqlite3_bind_int(stmt, 1, id_playlist);
    
    if(sqlite3_step(stmt) == SQLITE_ROW){
        const unsigned char* text = sqlite3_column_text(stmt, 0);
        if (text != nullptr) {
            nombre = reinterpret_cast<const char*>(text);
        }
    } else {
        nombre = "Playlist Desconocida"; // Valor por defecto si el ID no existe en la BD
    }
    sqlite3_finalize(stmt); 
    
    return nombre;
}
