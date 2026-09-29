#include "ManagerDB.h"

ManagerDB::ManagerDB(const string &direccion) : m_direccion(direccion), m_db(nullptr), m_conectado(false){}

ManagerDB::~ManagerDB(){
    if (m_db) {
        for(auto c : m_canciones) delete c;
        
        sqlite3_close(m_db);
        cout << "Base de datos cerrada" << endl;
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

    cout << "Base de datos Conectada: " << m_direccion << endl;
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
    m_miLista.Limpiar_lista();
    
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
        m_miLista.Agregar_cancion(*c);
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
    cout << "Canción agregada con ID: " << m_cancion.VerId() << endl;
    return true;
}

bool ManagerDB:: Update(int upd){
    bool encontro;
    upd = ValidarRango(upd, 1, m_canciones.back()->VerId());
    int indiceActualizar = 0;

    for (size_t i = 0; i < m_canciones.size(); ++i) {
        if (m_canciones[i]->VerId() == upd) {
            indiceActualizar = i;
            encontro = true;
            break; 
        }
    }
    if(encontro){
        const char* selectQuery = "UPDATE cancion SET nombre = ?, album = ?, artista = ?, duracion = ?, lanzamiento = ?, url = ? WHERE id = ?;";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
        if (rc != SQLITE_OK) {
            cerr << "E R R O R:  preparando UPDATE: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        Cancion cancionEncontrada;
        cancionEncontrada = *GetCancion(indiceActualizar);
        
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
        
        switch(opcion){    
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
    }else{
        cout<<"Cancion con id " << upd << " No Encontrada correctamente"<<endl;
    }
    return true;
}

bool ManagerDB::Delete(int del){
    bool encontro;
    del = ValidarRango(del, 1, m_canciones.back()->VerId());
    int indiceEliminar = 0;

    for (size_t i = 0; i < m_canciones.size(); ++i) {
        if (m_canciones[i]->VerId() == del) {
            indiceEliminar = i;
            encontro = true;
            break; 
        }
    }
    
    if(encontro){
        const char* selectQuery = "DELETE FROM cancion WHERE id = ?;";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
        if (rc != SQLITE_OK) {
            cerr << "E R R O R:  preparando DELETE: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        sqlite3_bind_int(stmt, 1, del);
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        if(rc != SQLITE_DONE){
            cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }
        delete m_canciones[indiceEliminar];
        m_canciones.erase(m_canciones.begin() + indiceEliminar);

        cout << "\nCancion con id " << del << " Eliminada correctamente\n" << endl;
    }else{
        cout << "\nCancion con id " << del << " No encontrada correctamente\n" << endl;
    }
    return true;
}

void ManagerDB::ListarCanciones() {
    if (m_canciones.empty()) {
        cout << "   No hay canciones" << endl;
        return;
    }

    int i = 1;
    cout << "\n--- CANCIONES EN BASE DE DATOS ---" << endl;
    for (auto c : m_canciones) {
        cout << i++ << " (ID:" << c->VerId() << ") " 
             << c->VerNombre() << " - " << c->VerArtista() 
             << " - " << c->VerAlbum() 
             << " (" << c->VerDuracion() << " min)" 
             << " - año: " << c->VerLanzamiento()<< endl;
    }
}

void ManagerDB::ListarPlaylist() {
    int opcion = 0;
    do{
        cout<<"\n\033[1;34m1. Crear Playlist\033[0m"<<endl;
        cout<<"\033[1;34m2. Eliminar Playlist\033[0m"<<endl;
        cout<<"\033[1;34m3. Ver Playlists\033[0m"<<endl;
        cout<<"\033[1;34m4. Cambiar nombre Playlist\033[0m"<<endl;
        cout<<"\033[1;34m5. Agregar cancion/es a Playlist\033[0m"<<endl;
        cout<<"\033[1;34m6. Eliminar cancion/es a Playlist\033[0m"<<endl;
        cout<<"Ingrese opcion : ";  
        cin>>opcion;
        opcion = ValidarRango(opcion, 1, 6);
        switch(opcion){    
            case 1:{
                cout<<"\nCrear Playlist ...";
                string name;
                cout<<"\n Ingrese el nombre de la Playlist: ";
                limpiarBuffer();
                getline(cin, name);
                AddPlaylist(name);
                break;
            }
            case 2:{
                cout<<"\nEliminar Playlist ...";
                int del;
                ReadPlaylists();
                cout<<"\n Ingrese ID para Eliminar Playlist: "; cin>>del;
                DeletePlaylist(del);
                break;
            }
            case 3:{
                cout<<"\nVer Playlists ...";
                ReadPlaylists();
                int id;
                cout<<"\n Ingrese ID de Playlist para ver la lista de canciones: "; cin>>id;
                ListarCancionesDePlaylist(id);
                break;
            }
            case 4:{
                cout<<"\nCambiar nombre a Playlist ...";
                int upd;
                ReadPlaylists();
                cout<<"\n Ingrese ID para Cambiar Nombre Playlist: "; cin>>upd;
                UpdatePlaylist(upd);
                break;
            }
            case 5:{
                cout<<"\nAgregar cancion/es a Playlist ...";
                ReadPlaylists();
                int id_playlist;
                cout<<"\n Ingrese ID de Playlist para Agregar Cancion/es: "; cin>>id_playlist;
                limpiarBuffer();
                ListarCancionesDePlaylist(id_playlist);
                int opcion = 0, id = 0;
                ListarCanciones();
                do{
                    cout<<" Ingrese ID de cancion a Agregar a la Playlist "<< getNombrePlaylist(id_playlist)<< ": " <<endl; cin>>id;
                    if (id == 0) {
                        break; // Salir inmediatamente si ingresa 0
                    }
                    Cancion* cancionEncontrada = GetCancion(id);
                    if (cancionEncontrada != nullptr) {
                        AddCancionPlaylist( cancionEncontrada->VerId() , id_playlist);
                    } else {
                        cout << " No existe una canción con el ID: " << id << endl;
                    }
                }while(id != 0);
                break;
            }
            case 6:{
                cout<<"\nEliminar cancion/es de Playlist ...";
                ReadPlaylists();
                int id_playlist;
                cout<<"\n Ingrese ID de Playlist para Eliminar Cancion/es: "; cin>>id_playlist;
                limpiarBuffer();
                ListarCancionesDePlaylist(id_playlist);
                int opcion = 0, id = 0;
                do{
                    cout<<" Ingrese ID de cancion a Eliminar de la Playlist "<< getNombrePlaylist(id_playlist)<< ": " <<endl; cin>>id;
                    if (id == 0) {
                        break; // Salir si ingresa 0
                    }
                    Cancion* cancionEncontrada = GetCancion(id);
                    if (cancionEncontrada != nullptr) {
                        DeleteCancionPlaylist( cancionEncontrada->VerId() , id_playlist);
                    } else {
                        cout << " No existe una canciOn con el ID: " << id << endl;
                    }
                }while(id != 0);
                break;
            }
            default:{
                cout<<"Opcion fuera de Rango: <0 o > 6"<<endl;
            }
        }
    }while(opcion != 0);
}

void ManagerDB:: ListarCancionesDePlaylist(int id_playlist) {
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

    // Vincular el ID de la playlist ingresado por el usuario
    sqlite3_bind_int(stmt, 1, id_playlist);

    cout << "\n--- CANCIONES EN LA PLAYLIST (ID: " << id_playlist << ") ---" << endl;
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
        
        cout << i++ << " (ID:" << id << ") " 
             << nombre << " - " << artista 
             << " - " << album 
             << " (" << duracion << " min)" 
             << " - año: " << lanzamiento << endl;
    }

    if (!hayCanciones) {
        cout << "   (La playlist está vacía o el ID no existe)" << endl;
    }

    sqlite3_finalize(stmt);
}

void ManagerDB:: EscucharCancion(int i){
    Cancion *cancionEncontrada = nullptr;

    for (auto c : m_canciones){
        if (c->VerId() == i){
            cancionEncontrada = c;
            break;
        }
    }if (cancionEncontrada == nullptr){
        cout << "\nNo existe ninguna cancion con el ID: " << i << endl;
        return;
    }
    string medio = "brave-browser-stable"; // nombre navefador,"firefox","microsoft-edge"
    string cod = medio + " --new-tab " + cancionEncontrada->VerUrl() + "&";
    system(cod.c_str());
}

bool ManagerDB:: ReadPlaylists(){
    cantPlaylists = 0;
    const char* selectQuery = "SELECT * FROM Playlists;";
    sqlite3_stmt* stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "E R R O R:  preparando SELECT: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    cout << "\n--- Playlists EN BASE DE DATOS ---" << endl;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string nombre = (char*)sqlite3_column_text(stmt, 1);
        cantPlaylists++;
        cout<<"(ID: "<< id <<") - "<< nombre <<endl;
    }
    cout<<endl;
    sqlite3_finalize(stmt);

    return true;
}

bool ManagerDB:: AddPlaylist(const string &name){
    const char* insertQuery = 
        "INSERT OR IGNORE INTO Playlists (nombre) "
        "VALUES (?);";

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
    cout << "Playlist agregada" << endl;

    return true;
}

bool ManagerDB:: UpdatePlaylist(int id_playlist){
    id_playlist = ValidarRango(id_playlist, 1, cantPlaylists );

    const char *selectQuery = "UPDATE Playlists SET nombre = ? WHERE id = ?;";
    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK){
        cerr << "E R R O R:  preparando SET: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    limpiarBuffer();
    string name = "";
    cout<<" Ingrese nombre nuevo: ";
    getline(cin, name);

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, id_playlist);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
        cout << "\nPlaylists con id " << id_playlist << " No encontrada correctamente\n"<< endl;
        return false;
    }

    cout << "\nPlaylist con id " << id_playlist << " Actualizada correctamente\n"<< endl;
    return true;
}

bool ManagerDB:: DeletePlaylist(int del){
    bool encontro = true;
    del = ValidarRango(del, 1, cantPlaylists );
    
    if(encontro){
        const char* selectQuery = "DELETE FROM Playlists WHERE id = ?;";
        sqlite3_stmt* stmt;

        int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
        if (rc != SQLITE_OK) {
            cerr << "E R R O R:  preparando DELETE: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        sqlite3_bind_int(stmt, 1, del);
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        if(rc != SQLITE_DONE){
            cerr << "Cannot delete data: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        cout << "\nPlaylist con id " << del << " Eliminada correctamente\n" << endl;
    }else{
        cout << "\nPlaylists con id " << del << " No encontrada correctamente\n" << endl;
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

    cout << "Canción agregada con ID: " << id_cancion << ", en Playlist: "<< id_playlist << endl;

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

    cout << "Cancion Eliminada con ID: " << id_cancion << ", en Playlist: "<< id_playlist << endl;

    return true;
}