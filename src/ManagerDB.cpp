#include <iomanip>
#include "ManagerDB.h"

ManagerDB::ManagerDB(const string &direccion) : m_direccion(direccion), m_db(nullptr), m_conectado(false){  }

ManagerDB::~ManagerDB(){
    if (m_db) {
        for(auto c : m_canciones) delete c;
        for(auto p : m_playlists) delete p;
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
    }
    
    sqlite3_finalize(stmt);
    return true;
}
bool ManagerDB:: Add(Cancion &m_cancion) {
    bool repetida = false;
    for(auto i : m_canciones){
        if(i->VerUrl() == m_cancion.VerUrl()){
            cout<<"cancion repetida con url"<<endl;
            repetida = false;
            return false;
        }
    }
    repetida = true;
    if(repetida){
        const char* insertQuery = "INSERT OR IGNORE INTO cancion (nombre, album, artista, duracion, lanzamiento, url) VALUES (?, ?, ?, ?, ?, ?);";

        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
        
        if (rc != SQLITE_OK) {
            cerr << "Cannot prepare INSERT statement: " << sqlite3_errmsg(m_db) << endl;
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
        cout << "Cancion agregada con ID: " << m_cancion.VerId() << endl;
        string name =  m_cancion.VerNombre()+m_cancion.VerArtista();
        DescargarCancionYouTube(m_cancion.VerUrl(), name);
    }
    return true;
}

bool ManagerDB:: Update(int upd){
    bool encontro = false;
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

        Cancion* cancionEncontrada = GetCancion(upd);
        
        int opcion = 0;
        cout<<"1. Cambiar Nombre"<<endl;
        cout<<"2. Cambiar Artista"<<endl;
        cout<<"3. Cambiar Album"<<endl;
        cout<<"4. Cambiar Duracion"<<endl;
        cout<<"5. Cambiar Lanzamiento"<<endl;
        cout<<"6. Cambiar Url"<<endl;
        cout<<"7. Cambiar Todo"<<endl;

        cout<<"ingrese opcion a cambiar: ";  
        opcion = ValidarEntero();
        opcion = ValidarRango(opcion, 1, 7);
        switch(opcion){    
            case 1:{
                cout<<"\nCambiar Nombre ..."<<endl;
                cout<<"Nombre Anterior: "<<cancionEncontrada->VerNombre()<<endl;
                cout<<"Nuevo Nombre: "<<endl;
                cancionEncontrada->IngresarNombre();
                break;
            }
            case 2:{
                cout<<"\nCambiar Artista ..."<<endl;
                cout<<"Artista Anterior: "<<cancionEncontrada->VerArtista()<<endl;
                cout<<"Nuevo Artista: "<<endl;
                cancionEncontrada->IngresarNombreArtista();
                break;
            }
            case 3:{
                cout<<"\nCambiar Album ..."<<endl;
                cout<<"Album Anterior: "<<cancionEncontrada->VerAlbum()<<endl;
                cout<<"Nuevo Artista: "<<endl;
                cancionEncontrada->IngresarNombreAlbum();
                break;
            }
            case 4:{
                cout<<"\nCambiar Duracion ..."<<endl;
                cout<<"Duracion Anterior: "<<cancionEncontrada->VerDuracion()<<endl;
                cout<<"Nueva Duracion: "<<endl;
                cancionEncontrada->IngresarDuracion();
                break;
            }
            case 5:{
                cout<<"\nCambiar Lanzamiento ..."<<endl;
                cout<<"Lanzamiento Anterior: "<<cancionEncontrada->VerLanzamiento()<<endl;
                cout<<"Nuevo Lanzamiento: "<<endl;
                cancionEncontrada->IngresarLanzamiento();
                break;
            }
            case 6:{
                cout<<"\nCambiar Url ..."<<endl;
                cout<<"Url Anterior: "<<cancionEncontrada->VerUrl()<<endl;
                cout<<"Nueva Url: "<<endl;
                cancionEncontrada->IngresarUrl();
                break;
            }
            case 7:{
                cout<<"\nCambiar Todo ...\n";
                cout << "Cancion Anterior: (ID:" << cancionEncontrada->VerId() << ") " 
                << cancionEncontrada->VerNombre() << " - " << cancionEncontrada->VerArtista() 
                << " - " << cancionEncontrada->VerAlbum() 
                << " (" << cancionEncontrada->VerDuracion() << " min)" 
                << " - año: " << cancionEncontrada->VerLanzamiento() <<"\n"<< endl;

                cancionEncontrada->IngresarNombre();
                cancionEncontrada->IngresarNombreAlbum();
                cancionEncontrada->IngresarNombreArtista();
                cancionEncontrada->IngresarDuracion();
                cancionEncontrada->IngresarLanzamiento();
                cancionEncontrada->IngresarUrl();
                break;
            }
        }
        sqlite3_bind_text(stmt, 1, cancionEncontrada->VerNombre().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, cancionEncontrada->VerAlbum().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, cancionEncontrada->VerArtista().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 4, cancionEncontrada->VerDuracion());
        sqlite3_bind_int(stmt, 5, cancionEncontrada->VerLanzamiento());
        sqlite3_bind_text(stmt, 6, cancionEncontrada->VerUrl().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 7, upd);

        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        
        if (rc != SQLITE_DONE) {
            cerr << "Cannot update data: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }
        cout<<"Cancion con id " << upd << " Actualizada correctamente"<<endl;
        cancionEncontrada->ListarCancion();
    }else{
        cout<<"Cancion con id " << upd << " No Encontrada correctamente"<<endl;
    }
    return true;
}

bool ManagerDB::Delete(int del){
    bool encontro = false;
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

void ManagerDB::MenuPlaylists() {
    limpiarPantalla();
    int opcion = 0;
    do{
        cout << "+---------------------------------------------+" << endl;
        cout << "|               Menu Playlists                |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| [1]. Ver Playlists                          |" << endl;
        cout << "| [2]. Crear Playlist                         |" << endl;
        cout << "| [3]. Eliminar Playlists                     |" << endl;
        cout << "| [4]. Cambiar Nombre Playlist                |" << endl;
        cout << "| [5]. Agregar Cancion/es a Playlist          |" << endl;
        cout << "| [6]. Eliminar Cancion/es a Playlist         |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout << "| [0]. Volver a Menu Principal                |" << endl;
        cout << "+---------------------------------------------+" << endl;
        cout<<"\nIngrese opcion : "<<endl;  
        opcion = ValidarEntero();
        opcion = ValidarRango(opcion, 0, 6);
        switch(opcion){    
            case 1:{
                cout<<"\nVer Playlists ..."<<endl;
                cout<<"... Recuerde ingresar [0] tambien para salir ..."<<endl;
                ReadPlaylists();
                if(m_playlists.empty()){
                    cout<<"Playlists vacia"<<endl;
                    break;
                }
                
                int id;
                cout<<" \nIngrese ID de Playlist para ver su lista de canciones: "<<endl; 
                id = ValidarEntero();
                if(id == 0){
                    cout<<" Saliendo de Menu Playlists..."<<endl; break;
                } 
                ListarCancionesDePlaylist(id);
                break;
            }
            case 2:{
                cout<<"\nCrear Playlist ..."<<endl;
                string name;
                cout<<" \n Ingrese el nombre de la Playlist: "<<endl;
                getline(cin, name);
                AddPlaylist(name);

                ReadPlaylists();
                break;
            }
            case 3:{
                cout<<"\nEliminar Playlist ..."<<endl;
                cout<<"... Recuerde ingresar [0] tambien para salir ..."<<endl;
                int del;
                ReadPlaylists();
                if(m_playlists.empty()){
                    cout<<"Playlists vacia"<<endl;
                    break;
                }
                
                cout<<" \n  Ingrese ID para Eliminar Playlist:"<<endl; 
                del = ValidarEntero();
                if(del == 0){
                    cout<<" Saliendo de Eliminar Playlist..."<<endl; break;
                } 
                DeletePlaylist(del);
                break;
            }
            case 4:{
                cout<<"\nCambiar nombre a Playlist ..."<<endl;
                cout<<"... Recuerde ingresar [0] tambien para salir ..."<<endl;
                int upd;
                ReadPlaylists();
                if(m_playlists.empty()){
                    cout<<"Playlists vacia"<<endl;
                    break;
                }
                
                cout<<"\nIngrese ID para Cambiar el Nombre a la Playlist:"<<endl;
                upd = ValidarEntero();
                if(upd == 0){
                    cout<<" Saliendo de Cambiar Nombre Playlist..."<<endl; break;
                } 
                UpdatePlaylist(upd);
                break;
            }
            case 5:{
                cout<<"\nAgregar cancion/es a Playlist ..."<<endl;
                cout<<"... Recuerde ingresar [0] tambien para salir ..."<<endl;
                ReadPlaylists();
                if(m_playlists.empty()){
                    cout<<"sin Playlists creadas"<<endl;
                    break;
                }
                
                int id_playlist;
                cout<<"\n Ingrese ID de Playlist para Agregar Cancion/es:"<<endl; 
                id_playlist = ValidarEntero();
                if(id_playlist == 0){
                    cout<<" Saliendo de Agregar Cancion/es a Playlist..."<<endl; break;
                } 
                ListarCancionesDePlaylist(id_playlist);
                int opcion = 0, id = 0;
                ListarCanciones();
                do{
                    cout<<"\nIngrese ID de cancion a Agregar a la Playlist "<< getNombrePlaylist(id_playlist)<< ":"<<endl;
                    id = ValidarEntero();
                    if (id == 0) {
                        break; // Salir inmediatamente si ingresa 0
                    }
                    Cancion* cancionEncontrada = GetCancion(id);
                    if (cancionEncontrada != nullptr) {
                        AddCancionPlaylist( cancionEncontrada->VerId() , id_playlist);
                        cout<<"La cancion '"<< cancionEncontrada->VerNombre() 
                                <<"' con ID:"<< cancionEncontrada->VerId() << ", Agregada a playlist: '"
                                << getNombrePlaylist(id_playlist) << "' correctamente!" <<endl;

                    } else {
                        cout << " No existe una cancion con el ID: " << id << endl;
                    }
                }while(id != 0);
                cout<<"ID = 0, Saliendo..."<<endl;
                break;
            }
            case 6:{
                cout<<"\nEliminar cancion/es de Playlist ..."<<endl;
                cout<<"... Recuerde ingresar [0] tambien para salir ..."<<endl;
                ReadPlaylists();
                if(m_playlists.empty()){
                    cout<<"Playlists vacias"<<endl;
                    break;
                }
                
                int id_playlist;
                cout<<"\n Ingrese ID de Playlist para Eliminar Cancion/es:"<<endl;
                id_playlist = ValidarEntero();
                if(id_playlist == 0){
                    cout<<" Saliendo de Agregar Cancion/es a Playlist..."<<endl; break;
                } 
                
                int opcion = 0, id = 0;
                
                if(tienePlaylistCanciones(id_playlist)){
                    ListarCancionesDePlaylist(id_playlist);
                    do{
                        cout<<"\nIngrese ID de cancion a Eliminar de la Playlist "<< getNombrePlaylist(id_playlist)<< ": "<<endl;
                        id = ValidarEntero();
                        if (id == 0) {
                            break; // Salir si ingresa 0
                        }

                        Cancion* cancionEncontrada = GetCancion(id);
                        if (cancionEncontrada != nullptr) {
                            DeleteCancionPlaylist( cancionEncontrada->VerId() , id_playlist);
                            cout<<"La cancion '"<< cancionEncontrada->VerNombre() 
                                <<"' con ID:"<< cancionEncontrada->VerId() << ", Eliminada de playlist: '"
                                << getNombrePlaylist(id_playlist) << "' correctamente!" <<endl;

                        } else {
                            cout << " No existe una cancion con el ID: " << id << endl;
                        }
                    }while(id != 0);
                    cout<<"ID = 0, Saliendo..."<<endl;
                    break;
                }else{
                    cout<<"La playlist "<< getNombrePlaylist(id_playlist) <<" No tiene canciones"<<endl;    
                }
                break;
            }
        }
        if (opcion != 0) {
            cout << "   \nPresione ENTER para continuar...";

            cin.get();
            limpiarPantalla();
        }
    }while(opcion != 0);
}

void ManagerDB:: ListarCancionesDePlaylist(int id_playlist) {
    Playlist *playlistsEncontrada = nullptr;

    for (auto p : m_playlists){
        if (p->getId() == id_playlist){
            playlistsEncontrada = p;
            break;
        }
    }
    if (playlistsEncontrada == nullptr){
        cout << "\nNo existe ninguna cancion con el ID: " << id_playlist << endl;
        return;
    }else{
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

        cout << "\n--- CANCIONES EN LA PLAYLIST (ID: " << id_playlist << ")" << getNombrePlaylist(id_playlist) << " ---" << endl;
        int i = 1;

        while (sqlite3_step(stmt) == SQLITE_ROW) {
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
        sqlite3_finalize(stmt);
    }
}

void ManagerDB:: EscucharCancion(int i){
    Cancion *cancionEncontrada = nullptr;

    for (auto c : m_canciones){
        if (c->VerId() == i){
            cancionEncontrada = c;
            break;
        }
    }
    if (cancionEncontrada == nullptr){
        cout << "\nNo existe ninguna cancion con el ID: " << i << endl;
        return ;
    }

    cout << " (ID:" << cancionEncontrada->VerId() << ") " 
             << cancionEncontrada->VerNombre() << " - " << cancionEncontrada->VerArtista() 
             << " - " << cancionEncontrada->VerAlbum() 
             << " (" << cancionEncontrada->VerDuracion() << " min)" 
             << " - año: " << cancionEncontrada->VerLanzamiento()<< endl;

    /*string medio = "brave-browser-stable"; // nombre navegador,"firefox","start msedge->microsoft-edge"
    string cod = medio + " --new-tab '" + cancionEncontrada->VerUrl() + "'?autoplay=1&mute=1";
    system(cod.c_str());*/
    string rutaLocal = "../assets/canciones/" + cancionEncontrada->VerNombre() + cancionEncontrada->VerArtista() + ".mp3";

    // Verificar si el archivo existe antes de abrirlo
    FILE* file = fopen(rutaLocal.c_str(), "r");
    if (file) {
        fclose(file);
        string comando = "xdg-open \"" + rutaLocal + "\"";
        system(comando.c_str());
        cout << "[▶] Abriendo reproductor para: " << rutaLocal << endl;
    } else {
        cout << "[!] El archivo " << rutaLocal << " no existe o esta dañado." << endl;
        cout << "    Asegurate de haberlo descargado previamente con la opcion 2." << endl;
    }
}

bool ManagerDB:: ReadPlaylists(){
    for (auto p : m_playlists){
        delete p;
    } 
    m_playlists.clear();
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

        Playlist* p = new Playlist(id, nombre);
        m_playlists.push_back(p);
        cantPlaylists++;
        cout<<"(ID: "<< id <<") - "<< nombre <<endl;
    }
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
        cerr << "E R R O R:  preparando INSERT en Playlist: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        cerr << "No se logro Insertar la playlist: " << sqlite3_errmsg(m_db) << endl;
        return false;
    }
    cout << "Playlist '"<< name <<"' agregada"<<endl;

    return true;
}

bool ManagerDB:: UpdatePlaylist(int id_playlist){
    Playlist *playlistsEncontrada = nullptr;

    for (auto p : m_playlists){
        if (p->getId() == id_playlist){
            playlistsEncontrada = p;
            break;
        }
    }
    if (playlistsEncontrada == nullptr){
        cout << "\nNo existe ninguna Playlist con el ID: " << id_playlist << endl;
        return false;
    }else{
        const char *selectQuery = "UPDATE Playlists SET nombre = ? WHERE id = ?;";
        sqlite3_stmt *stmt;

        int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
        if (rc != SQLITE_OK){
            cerr << "E R R O R:  preparando UPDATE: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }
        string name = "";
        cout<<" Ingrese nombre nuevo: ";
        getline(cin, name);

        sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, id_playlist);
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        if (rc != SQLITE_DONE) {
            cerr << "No se logro Actualizar la playlist: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        cout << "\nPlaylist "<< playlistsEncontrada->getNombre() << "con id " << id_playlist << " Actualizada correctamente"<< endl;
    }
    return true;
}

bool ManagerDB:: DeletePlaylist(int del){
   Playlist *playlistsEncontrada = nullptr;

    for (auto p : m_playlists){
        if (p->getId() == del){
            playlistsEncontrada = p;
            break;
        }
    }
    if (playlistsEncontrada == nullptr){
        cout << "\nNo existe ninguna Playlist con el ID: " << del << endl;
        return false;
    }else{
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
            cerr << "No se logro Eliminar playlist" << sqlite3_errmsg(m_db) << endl;
            return false;
        }
        cout << "\nPlaylist " << playlistsEncontrada->getNombre() << ", con id " << del << " Eliminada correctamente\n" << endl;
    }
    return true;
}

bool ManagerDB:: AddCancionPlaylist(int id_cancion, int id_playlist){
    Cancion *cancionEncontrada = nullptr;
    for (auto c : m_canciones){
        if (c->VerId() == id_cancion){
            cancionEncontrada = c;
            break;
        }
    }

    Playlist *playlistsEncontrada = nullptr;

    for (auto p : m_playlists){
        if (p->getId() == id_playlist){
            playlistsEncontrada = p;
            break;
        }
    }
    if (playlistsEncontrada == nullptr or cancionEncontrada == nullptr){
        cout<< "\nNo existe Playlist con el ID: " << id_playlist << " o Cancion con el ID: " << id_cancion <<endl;
        return false;
    }else{
        const char* insertQuery = 
            "INSERT OR IGNORE INTO Playlists_Canciones (playlist_id, cancion_id) "
            "VALUES (?, ?);";

        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(m_db, insertQuery, -1, &stmt, 0);
        
        if (rc != SQLITE_OK) {
            cerr << "E R R O R:  preparando INSERT: " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        sqlite3_bind_int(stmt, 1, id_playlist);
        sqlite3_bind_int(stmt, 2, id_cancion);

        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        if (rc != SQLITE_DONE) {
            cerr << "No se logro Insertar Cancion en Playlist " << sqlite3_errmsg(m_db) << endl;
            return false;
        }

        cout << "Cancion agregada con ID: " << id_cancion << ", en Playlist: "<< id_playlist << endl;
    }
    return true;
}

bool ManagerDB:: DeleteCancionPlaylist(int id_cancion, int id_playlist){
    Cancion *cancionEncontrada = nullptr;
    for (auto c : m_canciones){
        if (c->VerId() == id_cancion){
            cancionEncontrada = c;
            break;
        }
    }

    Playlist *playlistsEncontrada = nullptr;

    for (auto p : m_playlists){
        if (p->getId() == id_playlist){
            playlistsEncontrada = p;
            break;
        }
    }

    if (playlistsEncontrada == nullptr or cancionEncontrada == nullptr){
        cout<< "\nNo existe Playlist con el ID: " << id_playlist << " o Cancion con el ID: " << id_cancion <<endl;
        return false;
    }else{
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
    }
    return true;
}