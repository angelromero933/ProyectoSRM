#ifndef MANAGERDB_H 
#define MANAGERDB_H  

#include <string>
#include <sqlite3.h>
#include <iostream>
#include "manager.h"

using namespace std;

class ManagerDB {
public:
    ManagerDB(const string &direccion = "../assets/SRM.db");
    ~ManagerDB();

    bool Init();
    bool Add(Cancion &m_cancion);
    bool Read();
    bool Update();
    bool Delete();

private:
    sqlite3* m_db;
    string m_direccion;
    bool m_conectado;
    
    Playlist m_miLista;
};

#endif
