#pragma once
#include <iostream>
#include <string>

using namespace std;

inline void limpiarBuffer(){
    cin.clear();
    cin.ignore(10000, '\n');
}

inline int ValidarEntero(int i){
    string cadena = to_string(i);
    bool esValido;
    bool primeraVez = true;

    do{
        if (!primeraVez){
            limpiarBuffer();
            cout << "   Ingrese un valor valido: ";
            getline(cin, cadena);
        }

        esValido = true;
        if (cadena.empty()){
            esValido = false;
        }else{
            for (auto c : cadena){
                if (c >= '0' && c <= '9'){
                    continue;
                }
                esValido = false; // Falla si encuentra puntos, letras o espacios
                break;
            }
        }
        primeraVez = false;
    } while (!esValido);

    return stoi(cadena);
}

inline int ValidarRango(int i, int r1, int r2){
    if (i >= r1 && i <= r2){
        limpiarBuffer();
        return i;
    }else{
        do{
            if (cin.fail()){
                limpiarBuffer();
            }
            cout << " Ingrese un nro valido: ";
            cin >> i;
        } while (!(i >= r1 && i <= r2) || cin.fail());
    }
    limpiarBuffer();
    return i;
}

inline double ValidarRangoDouble(double i, double r1, double r2){
    if (i >= r1 && i <= r2){
        limpiarBuffer();
        return i;
    }else{
        do{
            if (cin.fail()){
                cin.clear();
                cin.ignore(10000, '\n');
            }
            cout << " Ingrese un nro valido: ";
            cin >> i;
        } while (!(i >= r1 && i <= r2) || cin.fail());
    }
    limpiarBuffer();
    return i;
}

class Cancion{
private:
    int m_id;
    string m_nombre;
    string m_album;
    string m_artista;
    double m_duracion;
    int m_lanzamiento;
    string m_url;

public:
    Cancion(int _id, string _nombre, string _album, string _artista, double _duracion, int _lanzamiento, string _url)
        : m_id(_id), m_nombre(_nombre), m_album(_album), m_artista(_artista), m_duracion(_duracion), m_lanzamiento(_lanzamiento), m_url(_url) {}

    Cancion() : m_id(0), m_nombre(""), m_album(""), m_artista(""), m_duracion(0.0), m_lanzamiento(0), m_url("") {}

    void IngresarNombre(){
        cout << "Ingrese Nombre de la Cancion: ";
        getline(cin, m_nombre);
    }

    void IngresarNombreAlbum(){
        cout << "Ingrese Nombre del Album: ";
        getline(cin, m_album);
    }

    void IngresarNombreArtista(){
        cout << "Ingrese Nombre del Artista: ";
        getline(cin, m_artista);
    }

    void IngresarDuracion(){
        cout << "Ingrese Duracion de la cancion (ejemplo 3.30): ";
        double entrada;
        if (cin >> entrada){
            m_duracion = ValidarRangoDouble(entrada, 0.30, 10.0);
        }else{
            m_duracion = ValidarRangoDouble(-1.0, 0.30, 10.0);
        }
    }

    void IngresarLanzamiento(){
        cout << "Ingrese Año de lanzamiento: ";
        int entrada;
        if (cin >> entrada)
        {
            m_lanzamiento = ValidarRango(ValidarEntero(entrada), 1900, 2026);
        }
        else
        {
            m_lanzamiento = ValidarRango(-1, 1900, 2026);
        }
    }

    void IngresarUrl(){
        cout << "Ingrese URL de la cancion: ";
        getline(cin, m_url);
    }

    void setId(int i) { m_id = i; }
    void setNombre(string _nombre) { m_nombre = _nombre; }
    void setAlbum(string _album) { m_album = _album; }
    void setArtista(string _artista) { m_artista = _artista; }
    void setDuracion(double _duracion) { m_duracion = _duracion; }
    void setLanzamiento(int _lanzamiento) { m_lanzamiento = _lanzamiento; }
    void setUrl(string _url) { m_url = _url; }

    int VerId() const { return m_id; }
    string VerNombre() const { return m_nombre; }
    string VerAlbum() const { return m_album; }
    string VerArtista() const { return m_artista; }
    double VerDuracion() const { return m_duracion; }
    int VerLanzamiento() const { return m_lanzamiento; }
    string VerUrl() const { return m_url; }

    ~Cancion() {}
};

class Nodo_cancion{
public:
    Cancion dato;
    Nodo_cancion *siguiente;
    Nodo_cancion *atras;

    Nodo_cancion(Cancion &c)
    {
        dato = c;
        siguiente = nullptr;
        atras = nullptr;
    }
    ~Nodo_cancion() {}
};

class Playlist{
    private:
    int m_id;
    string m_nombre;
public:
    Nodo_cancion *cabeza = nullptr; // Donde comienza la lista
    Nodo_cancion *cola = nullptr;   // Donde termina
    Nodo_cancion *actual = nullptr; // La canción actual
    Playlist(int id, string nombre) : cabeza(nullptr), cola(nullptr), actual(nullptr), m_id(id), m_nombre(nombre) {}
    Playlist() : cabeza(nullptr), cola(nullptr), actual(nullptr), m_id(0), m_nombre("") {}
    ~Playlist(){
        Limpiar_lista();
    }
    int getId() const { return m_id; }
    string getNombre() const { return m_nombre; }
    void setId(int id) { m_id = id; }
    void setNombre(string nombre) { m_nombre = nombre; }
    void Agregar_cancion(Cancion c){
        auto *nuevo = new Nodo_cancion(c);

        if (cabeza == nullptr)
        {
            cabeza = nuevo;
            cola = nuevo;
            actual = nuevo;
        }
        else
        {
            cola->siguiente = nuevo;
            nuevo->atras = cola;
            cola = nuevo;
        }
    }

    void Siguiente_cancion(){
        if (actual != nullptr && actual->siguiente != nullptr)
        {
            actual = actual->siguiente;
        }
    }

    void Anterior_cancion(){
        if (actual != nullptr && actual->atras != nullptr)
        {
            actual = actual->atras;
        }
    }

    void Mostrar_lista(){
        Nodo_cancion *temporal = cabeza;
        int contador = 1;

        if (temporal == nullptr)
        {
            cout << "No hay canciones en la lista" << endl;
            return;
        }

        while (temporal != nullptr)
        {
            cout << contador << ". " << temporal->dato.VerNombre()
                 << " - " << temporal->dato.VerArtista()
                 << " (" << temporal->dato.VerDuracion() << " min)" << endl;
            temporal = temporal->siguiente;
            contador++;
        }
    }

    void Limpiar_lista(){
        Nodo_cancion *actual_nodo = cabeza;

        // Si la lista ya está vacía, no hacemos nada
        if (cabeza == nullptr){
            return;
        }

        // Si tu lista es circular, rompemos el ciclo para que no sea infinita
        if (cola != nullptr){
            cola->siguiente = nullptr;
        }

        // Recorremos la lista para borrar cada nodo
        while (actual_nodo != nullptr){
            Nodo_cancion *siguiente_nodo = actual_nodo->siguiente; // Guardamos el que sigue
            delete actual_nodo;                                    // Borramos el actual
            actual_nodo = siguiente_nodo;                          // Avanzamos al siguiente
        }

        // Dejamos todos los punteros en el inicio (vacíos)
        cabeza = nullptr;
        cola = nullptr;
        actual = nullptr;
    }

    Cancion *ObtenerActual(){
        if (actual != nullptr)
        {
            return &actual->dato;
        }
        return nullptr;
    }

    Cancion *ObtenerPorPosicion(int posicion){
        Nodo_cancion *temporal = cabeza;
        int contador = 1;

        while (temporal != nullptr)
        {
            if (contador == posicion)
            {
                return &temporal->dato;
            }
            temporal = temporal->siguiente;
            contador++;
        }
        return nullptr;
    }

    int ObtenerCantidad(){
        Nodo_cancion *temporal = cabeza;
        int contador = 0;
        while (temporal != nullptr)
        {
            contador++;
            temporal = temporal->siguiente;
        }
        return contador;
    }
};