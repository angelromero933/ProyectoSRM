#include <iostream>
#include <sqlite3.h>

using namespace std;

int main() {
    // 1. Abrir la conexión con la base de datos
    sqlite3* db;
    int rc = sqlite3_open("./assets/SRM.db", &db);//aca agregale el punto asi sabe donde esta tu archivo
    
    if (rc != SQLITE_OK) {
        cerr << "Cannot open database: " << sqlite3_errmsg(db) << endl;
        return rc;
    }

    // 2. Crear la tabla 'cancion' con la nueva estructura
    const char* createTableQuery = 
        "CREATE TABLE IF NOT EXISTS cancion ("
        "id INTEGER PRIMARY KEY, "
        "nombre TEXT, "
        "album TEXT, "
        "artista TEXT, "
        "duracion REAL, " // FLOAT se almacena como REAL en SQLite
        "lanzamiento INTEGER, "
        "url TEXT);";
        
    rc = sqlite3_exec(db, createTableQuery, 0, 0, 0);
    if (rc != SQLITE_OK) {
        cerr << "Cannot create table: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return rc;
    }

    // 3. Insertar un dato de ejemplo estructurado
    const char* insertQuery = 
        "INSERT OR IGNORE INTO cancion (id, nombre, album, artista, duracion, lanzamiento, url) VALUES "
        "(1, 'Hell''s Coming with me', 'Sencillo', 'Poor Man''s Poison', 3.56, 2019, 'https://youtu.be/K4dDdhI1OsQ?si=wIC4qOnQ8IxDqcUn'), "
        "(2, 'What Is Love', 'The Album', 'Haddaway', 4.00, 1993, 'https://youtu.be/HEXWRTEbj1I?si=lo7DqNXCJIzk7bC0'), "
        "(3, 'I Love It', 'Icona Pop', 'Charli XCX', 2.59, 2012, 'https://youtu.be/UxxajLWwzqY?si=34qGZ62GnEeeMnUb'), "
        "(4, 'Puto', '¿Donde jugaran las niñas?', 'Molotov', 2.07, 1997, 'https://youtu.be/CzEbm7yup7g?si=4mh72NsNsSjT5Ad8'), "
        "(5, 'Bohemian Rhapsody', 'A Night at the Opera', 'Queen', 5.55, 1975, 'https://www.youtube.com/watch?v=fJ9rUzIMcZQ');";

    rc = sqlite3_exec(db, insertQuery, 0, 0, 0);
    if (rc != SQLITE_OK) {
        cerr << "Cannot insert data: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return rc;
    }

    // 4. Consultar datos de la tabla cancion
    const char* selectQuery = "SELECT * FROM cancion;";
    sqlite3_stmt* stmt;
    rc = sqlite3_prepare_v2(db, selectQuery, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        cerr << "Cannot prepare query: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return rc;
    }

    int row_count = 0; 

    // 5. Iterar a través de las canciones y extraer cada columna por su tipo
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* nombre = sqlite3_column_text(stmt, 1);
        const unsigned char* album = sqlite3_column_text(stmt, 2);
        const unsigned char* artista = sqlite3_column_text(stmt, 3);
        double duracion = sqlite3_column_double(stmt, 4); // Extrae el float/real
        int lanzamiento = sqlite3_column_int(stmt, 5);
        const unsigned char* url = sqlite3_column_text(stmt, 6);
        
        // Mostrar los datos en consola
        cout << "ID: " << id 
             << " | Nombre: " << nombre 
             << " | Álbum: " << album 
             << " | Artista: " << artista 
             << " | Duración: " << duracion << " min"
             << " | Año: " << lanzamiento 
             << " | URL: " << url << endl;
        
        row_count++; 
    }

    cout << "Hay " << row_count << " cancion/es" << endl; 

    // 6. Liberar recursos
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    
    return 0;
}
