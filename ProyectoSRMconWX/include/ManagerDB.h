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
    vector<Cancion*> m_cancionesPlaylist;                       // Vector de canciones de la playlist seleccionada
    vector<Playlist*> m_playlists;                              //Vector de nombres de playlists
public:
    ManagerDB(const string &direccion);
    ~ManagerDB();

    bool Init();
    bool Add(Cancion &m_cancion);
    bool Read();
    bool Update(Cancion &m_cancion);
    bool Delete(int del);

    bool AddPlaylist(const string &name);                       //crea una playlist
    bool ReadPlaylists();                                       //lista las playlists existentes
    bool DeletePlaylist(int del);                               //elimina playlist
    bool UpdatePlaylist(const string &name, int id_playlist);   //actualiza nombre de playlist

    bool AddCancionPlaylist(int id_cancion, int id_playlist);   //Añade una cancion a una Playlist
    bool DeleteCancionPlaylist(int id_cancion, int id_playlist);//remueve cancion de playlist
    
    // Funciones Auxiliares
    int GetTamanio() const { return m_canciones.size(); }
    int GetTamanioPlaylists() const { return m_playlists.size(); }
    int GetTamanioCancionesPlaylist() const { return m_cancionesPlaylist.size(); }
    int GetIdPlaylist(int index) const {
        if (index >= 0 && index < m_playlists.size()) {
            return m_playlists[index]->getId();
        }
        return -1;
    }
    void ListarCancionesDePlaylist(int id);                     //Listar las canciones de una playlist
    Cancion* GetCancion(int i){
        if (i >= 0 && i < (int)m_canciones.size()) {
            return m_canciones[i];                              // Retorna el puntero de la canción en esa posición
        }
        return nullptr;
    }
    Cancion* GetCancionPlaylist(int i){
        if (i >= 0 && i < (int)m_cancionesPlaylist.size()) {
            return m_cancionesPlaylist[i];                      // Retorna el puntero de la canción en esa posición
        }
        return nullptr;
    }
    Playlist* GetPlaylistPorIndice(int index);
    string getNombrePlaylist(int id_playlist);
};
#endif