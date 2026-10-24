#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <iostream>
#include <string>
#include <cctype>
#include <regex>

using namespace std;

/*PATRoN REGEX en urls:
    ^                                           : Inicio de la cadena.
    (https?:\/\/)?                              : Protocolo http:// o https:// (opcional).
    (www\.)?                                    : Subdominio www. (opcional).
    ([a-zA-Z0-9-]+\.)+                          : Nombre del dominio y subdominios secundarios (letras, números o guiones) seguidos de un punto (obligatorio).
    [a-zA-Z]{2,}                                : Extensión del dominio (TLD) de mínimo 2 letras (ej. .com, .org, .es) (obligatorio).
    (\/[a-zA-Z0-9-._~:/?#\[\]@!$&'()*+,;=]*)?   : Ruta, puertos (:8080), consultas (?id=1) o fragmentos (#inicio) (opcional).
    $                                           : Fin de la cadena.
    basicamente que tenga algo antes del '.' y algo despues mayor a 2 caracteres sin nros*/

static const regex patron(R"(^(https?:\/\/)?(www\.)?([a-zA-Z0-9-]+\.)+[a-zA-Z]{2,}(\/[a-zA-Z0-9-._~:/?#\[\]@!$&'()*+,;=]*)?$)");

inline void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//uso de "\33[1A\33[2K\r" , codigo ansi o ascii para borrar la linea del cursor y vovler a escribir 
inline int ValidarEntero() {
    string valor;
    bool esValido;

    do {
        getline(cin, valor);
        esValido = true;
        if (valor.empty()) {
            esValido = false;
        } else {
            for (size_t j = 0; j < valor.length(); j++) {
                if (!isdigit(valor[j])) {
                    esValido = false;
                    break;
                }
            }
        }
        if (!esValido) {
            cerr << "   \33[1A\33[2K\rError, ingrese de nuevo: ";
        }
    } while (!esValido);
    return stoi(valor);
}

inline int ValidarRango(int numero, int minimo, int maximo){
    while(numero < minimo || numero > maximo){
        cout << "   \33[1A\33[2K\rOpcion fuera de rango. Ingrese un nro valido (" << minimo << "-" << maximo << "): ";
        numero = ValidarEntero();
    }
    return numero;
}

inline double ValidarDouble() {
    string valor;
    bool esValido;
    do {
        getline(cin, valor);
        esValido = true;
        if (valor.empty()) {
            esValido = false;
        } else {
            size_t puntos = 0;
             
            for (size_t j = 0; j < valor.length(); j++) {
                if(valor[0] == '.'){
                    esValido = false;
                    break;  
                }
                if (valor[j] == '.') {
                    puntos++;
                    if (puntos > 1) { // No puede haber más de un punto
                        esValido = false;
                        break;
                    }
                } 
                else if (!isdigit(valor[j])) { // Si no es un punto ni un dígito, no es válido
                    esValido = false;
                    break;
                }
            }
        }
        if (!esValido) {
            cerr << " \33[1A\33[2K\rError, ingrese de nuevo: ";
        }
    } while (!esValido);
    return stod(valor); // Usamos stod para convertir string a double
}

inline double ValidarRangoDouble(double numero, double minimo, double maximo){
    while(numero < minimo or numero > maximo){
        cout << "   \33[1A\33[2K\rOpcion fuera de rango. Ingrese un nro valido (" << minimo << "-" << maximo << "): ";
        numero = ValidarDouble();
    }
    return numero;
}

inline string validarString(){
    string entrada;
    bool esValido;
    do {
        getline(cin, entrada);
        esValido = true;

        if (entrada.empty()) { //si esta vacio repite el bucle de ingresar
            esValido = false;
            cerr << "   \33[1A\33[2K\rError entrada vacia, ingrese de nuevo: ";
        }
    } while (!esValido);

    return entrada;
}

inline string ValidarUrl(){
    string entrada;
    bool esValido;
    do {
        getline(cin, entrada);
        esValido = true;

        if (entrada.empty() or !regex_match(entrada, patron)) { //si esta vacio o no cumple el regex repite el bucle de ingresar
            esValido = false;
            cerr << "   \33[1A\33[2K\rError, ingrese de nuevo: ";
        }
    } while (!esValido);

    return entrada;
}

inline bool DescargarCancionYouTube(const std::string& urlYouTube, const std::string& nombreArchivo){
    string rutaYtDlp = "../terceros/yt-dlp";
    // Descarga y convierte el audio directamente a MP3 binario usando ffmpeg
    string comando = rutaYtDlp + " -x --audio-format mp3 -o \"../assets/canciones/" + nombreArchivo + ".%(ext)s\" \"" + urlYouTube + "\"";
    
    cout << "\n[+] Descargando audio desde YouTube..." << endl;
    return (system(comando.c_str()) == 0);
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
        m_nombre = validarString();
    }

    void IngresarNombreAlbum(){
        cout << "Ingrese Nombre del Album: ";
        m_album = validarString();
    }

    void IngresarNombreArtista(){
        cout << "Ingrese Nombre del Artista: ";
        m_artista = validarString();
    }

    void IngresarDuracion(){
        cout << "Ingrese Duracion de la cancion (ejemplo 3.30): ";
        m_duracion = ValidarRangoDouble(ValidarDouble(), 0.30, 10.0);
    }

    void IngresarLanzamiento(){
        cout << "Ingrese Año de lanzamiento: ";
        m_lanzamiento = ValidarRango(ValidarEntero(), 1900,2026);
    }

    void IngresarUrl(){
        cout << "Ingrese URL de la cancion: ";
        m_url  = ValidarUrl();
    }

    void ListarCancion(){
        cout << " (ID:" << this->VerId() << ") " 
                << this->VerNombre() << " - " << this->VerArtista() 
                << " - " << this->VerAlbum() 
                << " (" << this->VerDuracion() << " min)" 
                << " - anio: " << this->VerLanzamiento() << endl;
    }

    void setId(int i)                   { m_id = i; }
    void setNombre(string _nombre)      { m_nombre = _nombre; }
    void setAlbum(string _album)        { m_album = _album; }
    void setArtista(string _artista)    { m_artista = _artista; }
    void setDuracion(double _duracion)  { m_duracion = _duracion; }
    void setLanzamiento(int _lanzamiento) { m_lanzamiento = _lanzamiento; }
    void setUrl(string _url)            { m_url = _url; }

    int VerId() const           { return m_id; }
    string VerNombre() const    { return m_nombre; }
    string VerAlbum() const     { return m_album; }
    string VerArtista() const   { return m_artista; }
    double VerDuracion() const  { return m_duracion; }
    int VerLanzamiento() const  { return m_lanzamiento; }
    string VerUrl() const       { return m_url; }

    ~Cancion() {}
};

class Playlist{
private:
    int m_id;
    string m_nombre;
public:
    Playlist(int id, string nombre) : m_id(id), m_nombre(nombre) {}
    Playlist() : m_id(0), m_nombre("") {}
    ~Playlist(){    }

    int getId() const { return m_id; }
    string getNombre() const { return m_nombre; }
    void setId(int id) { m_id = id; }
    void setNombre(string nombre) { m_nombre = nombre; }
};
#endif