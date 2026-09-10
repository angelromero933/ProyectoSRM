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
    Playlist m_miLista; // Requiere que Playlist.h esté incluido arriba
public:
    ManagerDB(const string &direccion);
    ~ManagerDB();

    bool Init();
    bool Add(Cancion &m_cancion);
    bool Read();
    bool Update(int upd);
    bool Delete(int del);

    // Funciones Auxiliares
    void limpiarBuffer();
    void ListarCanciones();
    void ListarPlaylist();
    int ValidarEntero(int i);
    int ValidarRango(int i, int r1, int r2);
    Cancion* GetCancion(int i){ return m_canciones[i]; }
};
#endif