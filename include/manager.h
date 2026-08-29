#pragma once
#include <iostream>
#include <string>
#include <limits>  // ✅ Para numeric_limits

using namespace std;

class Cancion {
public:
    int m_id;
    string m_nombre;
    string m_album;
    string m_artista;
    double m_duracion;
    int m_lanzamiento;
    string m_url;
    
    // Constructor parametrizado
    Cancion(int _id, string _nombre, string _album, string _artista, 
            double _duracion, int _lanzamiento, string _url) {
        m_id = _id;
        m_nombre = _nombre;
        m_album = _album;
        m_artista = _artista;
        m_duracion = _duracion;
        m_lanzamiento = _lanzamiento;
        m_url = _url;
    }

    Cancion() {
        m_id = 0;
        m_nombre = "";
        m_album = "";
        m_artista = "";
        m_duracion = 0;
        m_lanzamiento = 0;
        m_url = "";
    }
    
    // Función auxiliar para limpiar buffer
    void limpiarBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
   
    void IngresarNombre() {
        cout << "Ingrese Nombre de la Cancion: ";
        limpiarBuffer();
        getline(cin, m_nombre);
    }
    
    void IngresarNombreAlbum() {
        cout << "Ingrese Nombre del Album: ";
        getline(cin, m_album);
    }
    
    void IngresarNombreArtista() {
        cout << "Ingrese Nombre del Artista: ";
        getline(cin, m_artista);
    }

    void IngresarDuracion() {
        cout << "Ingrese Duracion de la cancion (minutos): ";
        string entrada;
        getline(cin, entrada);
        try {
            m_duracion = stod(entrada);
        } catch (...) {
            cout << "Entrada inválida, usando 0" << endl;
            m_duracion = 0;
        }
    }

    void IngresarLanzamiento() {
        cout << "Ingrese Año de lanzamiento: ";
        string entrada;
        getline(cin, entrada);
        try {
            m_lanzamiento = stoi(entrada);
        } catch (...) {
            cout << "Entrada inválida, usando 0" << endl;
            m_lanzamiento = 0;
        }
    }

    void IngresarUrl() {
        cout << "Ingrese URL de la cancion: ";
        getline(cin, m_url);
    }


    int VerId() { return m_id; }
    string VerNombre() { return m_nombre; }
    string VerAlbum() { return m_album; }
    string VerArtista() { return m_artista; }
    double VerDuracion() { return m_duracion; }
    int VerLanzamiento() { return m_lanzamiento; } 
    string VerUrl() { return m_url; }

    ~Cancion() {}
};

// Clase Nodo (Lista Doblemente Enlazada)
class Nodo_cancion {
public:
    Cancion dato;
    Nodo_cancion* siguiente;
    Nodo_cancion* atras;
    
    // Constructor
    Nodo_cancion(Cancion &c) {
        dato = c;
        siguiente = nullptr;
        atras = nullptr;
    }
};

// Clase Playlist
class Playlist {
public:
    Nodo_cancion* cabeza = nullptr; // Donde comienza la lista
    Nodo_cancion* cola = nullptr;   // Donde termina
    Nodo_cancion* actual = nullptr; // La canción actual
    
    void Agregar_cancion(Cancion c) {
        auto* nuevo = new Nodo_cancion(c);
        
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
            actual = nuevo;
        } else {
            cola->siguiente = nuevo;
            nuevo->atras = cola;
            cola = nuevo;
        }
    }
    
    void Siguiente_cancion() {
        if (actual != nullptr && actual->siguiente != nullptr) {
            actual = actual->siguiente;
        }
    }
    
    void Anterior_cancion() {
        if (actual != nullptr && actual->atras != nullptr) {
            actual = actual->atras;
        }
    }
    
    void Mostrar_lista() {
        Nodo_cancion* temporal = cabeza;
        int contador = 1;
        
        if (temporal == nullptr) {
            cout << "No hay canciones en la lista" << endl;
            return;
        }
        
        while (temporal != nullptr) {
            cout << contador << ". " << temporal->dato.m_nombre 
                 << " - " << temporal->dato.m_artista 
                 << " (" << temporal->dato.m_duracion << " min)" << endl;
            temporal = temporal->siguiente;
            contador++;
        }
    }
    
    Cancion* ObtenerActual() {
        if (actual != nullptr) {
            return &actual->dato;
        }
        return nullptr;
    }
    
    Cancion* ObtenerPorPosicion(int posicion) {
        Nodo_cancion* temporal = cabeza;
        int contador = 1;
        
        while (temporal != nullptr) {
            if (contador == posicion) {
                return &temporal->dato;
            }
            temporal = temporal->siguiente;
            contador++;
        }
        return nullptr;
    }
    
    int ObtenerCantidad() {
        Nodo_cancion* temporal = cabeza;
        int contador = 0;
        while (temporal != nullptr) {
            contador++;
            temporal = temporal->siguiente;
        }
        return contador;
    }
};