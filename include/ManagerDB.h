#ifndef MANAGERDB_H 
#define MANAGERDB_H  

#include <string>
#include <sqlite3.h>
#include <iostream>
#include <vector>
#include "manager.h"
using namespace std;

class ManagerDB {
public:
    ManagerDB(const string &direccion = "../assets/SRM.db");
    ~ManagerDB();

    bool Init();
    bool Add(Cancion &m_cancion);
    bool Read();
    bool Update(int upd);
    bool Delete(int del);
    void limpiarBuffer();
    void ListarCanciones()const{
        int i = 1;
        if (m_canciones.empty()) {
        cout << "   No hay canciones" << endl;
        } else {
            for(auto c : m_canciones){
                cout << i++ << " (ID:" << c->VerId() <<")" << ". " << c->VerNombre() 
                    << " - " << c->VerArtista() << " - " << c->VerAlbum() 
                    << " (" <<c->VerDuracion() << " min)" << endl;
            }
        }
    }
    
    vector<Cancion*> m_canciones;
private:
    sqlite3* m_db;
    string m_direccion;
    bool m_conectado;
    Playlist m_miLista;
};

#endif
