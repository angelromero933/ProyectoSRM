#ifndef MANAGERDB_H
#define MANAGERDB_H

#include <iostream>
#include <vector>
#include <string>
#include <sqlite3.h>
#include "manager.h"

using namespace std;

class ManagerDB {
private:
    string m_direccion;
    sqlite3* m_db;
    bool m_conectado;
    vector<Cancion*> m_canciones;
    Playlist m_miLista;

    int cantPlaylists;      //Cantidad de playlists (las cuento cuando las leo)
    vector<Playlist*> m_playlists;
public:
    ManagerDB(const string &direccion);
    ~ManagerDB();

    bool Init();
    bool Add(Cancion &m_cancion);
    bool Read();
    bool Update(int upd);
    bool Delete(int del);

    bool AddPlaylist(const string &name);   //crea una playlist
    bool ReadPlaylists();                   //lista las playlists existentes
    bool DeletePlaylist(int del);           //elimina playlist
    bool UpdatePlaylist(int id_playlist);

    bool AddCancionPlaylist(int id_cancion, int id_playlist);              //Añade una cancion a una Playlist
    bool DeleteCancionPlaylist(int id_cancion, int id_playlist);    //remueve cancion de playlist
    
    // Funciones Auxiliares
    void ListarCanciones();
    void ListarPlaylist();
    void ListarCancionesDePlaylist(int id);           //Listar las canciones de una playlist
    Cancion* GetCancion(int i){
        for (auto c : m_canciones) {
            if (c->VerId() == i) {
                return c; // Retorna el puntero exacto si el ID coincide
            }
        }
        return nullptr;
    }
    
    string getNombrePlaylist(int id_playlist){
        const char* selectQuery = "SELECT nombre FROM Playlists WHERE id = ?;";
        sqlite3_stmt* stmt;
        string nombre = "";
        int rc = sqlite3_prepare_v2(m_db, selectQuery, -1, &stmt, 0);
        if (rc != SQLITE_OK) {
            cerr << "E R R O R:  preparando SELECT: " << sqlite3_errmsg(m_db) << endl;
            exit(0) ;
        }
        sqlite3_bind_int(stmt, 1, id_playlist);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            nombre = (char*)sqlite3_column_text(stmt, 0);
        }else {
            nombre = "Playlist Desconocida"; // Valor por defecto si el ID no existe
        }
        return nombre;
        sqlite3_finalize(stmt);
    }
    void EscucharCancion(int i);
};
#endif