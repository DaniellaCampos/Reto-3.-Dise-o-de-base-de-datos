#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <ctime>

using namespace std;

// ============================================================================
// ESTRUCTURAS DE DATOS (REPRESENTAN LAS TABLAS NORMALIZADAS)
// ============================================================================

/**
 * Estructura que representa la tabla Autor
 * Cumple con 3FN: no hay dependencias transitivas
 */
struct Autor {
    int autor_id;
    string nombre;
    string nacionalidad;
    
    // Constructor por defecto
    Autor() : autor_id(0), nombre(""), nacionalidad("") {}
    
    // Constructor con parámetros
    Autor(int id, const string& nom, const string& nac) 
        : autor_id(id), nombre(nom), nacionalidad(nac) {}
};

/**
 * Estructura que representa la tabla Libro
 * Cumple con 3FN: autor_id es FK, no hay dependencias transitivas
 */
struct Libro {
    int libro_id;
    string titulo;
    string isbn;
    int anio_publicacion;
    int autor_id;
    
    // Constructor por defecto
    Libro() : libro_id(0), titulo(""), isbn(""), anio_publicacion(0), autor_id(0) {}
    
    // Constructor con parámetros
    Libro(int id, const string& tit, const string& isb, int anio, int aut_id) 
        : libro_id(id), titulo(tit), isbn(isb), anio_publicacion(anio), autor_id(aut_id) {}
};

/**
 * Estructura que representa la tabla Estudiante
 * Cumple con 3FN: todos los atributos dependen de la clave primaria
 */
struct Estudiante {
    int estudiante_id;
    string nombre;
    string grado;
    
    // Constructor por defecto
    Estudiante() : estudiante_id(0), nombre(""), grado("") {}
    
    // Constructor con parámetros
    Estudiante(int id, const string& nom, const string& grad) 
        : estudiante_id(id), nombre(nom), grado(grad) {}
};

/**
 * Estructura que representa la tabla Prestamo
 * Tabla de unión para relación muchos a muchos entre Libro y Estudiante
 * fecha_devolucion puede ser nula (libro aún prestado)
 */
struct Prestamo {
    int prestamo_id;
    int libro_id;
    int estudiante_id;
    string fecha_prestamo;
    string fecha_devolucion; // Vacío si el libro aún está prestado
    
    // Constructor por defecto
    Prestamo() : prestamo_id(0), libro_id(0), estudiante_id(0), 
                fecha_prestamo(""), fecha_devolucion("") {}
    
    // Constructor con parámetros
    Prestamo(int id, int lib_id, int est_id, const string& fecha_prest, const string& fecha_dev = "") 
        : prestamo_id(id), libro_id(lib_id), estudiante_id(est_id), 
          fecha_prestamo(fecha_prest), fecha_devolucion(fecha_dev) {}
};

// ============================================================================
// CLASE PRINCIPAL DEL SISTEMA DE GESTIÓN DE BIBLIOTECA
// ============================================================================

class SistemaBiblioteca {
private:
    // Vectores que actúan como tablas en memoria
    vector<Autor> autores;
    vector<Libro> libros;
    vector<Estudiante> estudiantes;
    vector<Prestamo> prestamos;
    
    // Contadores para generar IDs únicos
    int next_autor_id = 1;
    int next_libro_id = 1;
    int next_estudiante_id = 1;
    int next_prestamo_id = 1;
    
    // Nombres de archivos para persistencia
    const string ARCHIVO_AUTORES = "autores.txt";
    const string ARCHIVO_LIBROS = "libros.txt";
    const string ARCHIVO_ESTUDIANTES = "estudiantes.txt";
    const string ARCHIVO_PRESTAMOS = "prestamos.txt";

public:
    // Constructor
    SistemaBiblioteca() {
        cargarDatos();
        // Si no hay datos, cargar ejemplos
        if (autores.empty() && libros.empty() && estudiantes.empty()) {
            cargarDatosEjemplo();
        }
    }
    
    // Destructor - guarda datos al salir
    ~SistemaBiblioteca() {
        guardarDatos();
    }

    // ========================================================================
    // FUNCIONES DE PERSISTENCIA (LECTURA Y ESCRITURA DE ARCHIVOS)
    // ========================================================================
    
    /**
     * Carga datos de ejemplo si no hay datos en el sistema
     */
    void cargarDatosEjemplo() {
        cout << "Cargando datos de ejemplo..." << endl;
        
        // Agregar autores clásicos
        autores.push_back(Autor(1, "Gabriel Garcia Marquez", "Colombiana"));
        autores.push_back(Autor(2, "Miguel de Cervantes", "Espanola"));
        autores.push_back(Autor(3, "George Orwell", "Britanica"));
        autores.push_back(Autor(4, "Antoine de Saint-Exupery", "Francesa"));
        autores.push_back(Autor(5, "Jorge Luis Borges", "Argentina"));
        
        // Actualizar contadores
        next_autor_id = 6;
        
        // Agregar libros clásicos
        libros.push_back(Libro(1, "Cien anos de soledad", "978-84-376-0494-7", 1967, 1));
        libros.push_back(Libro(2, "Don Quijote de la Mancha", "978-84-376-0495-4", 1605, 2));
        libros.push_back(Libro(3, "1984", "978-84-376-0496-1", 1949, 3));
        libros.push_back(Libro(4, "El Principito", "978-84-376-0497-8", 1943, 4));
        libros.push_back(Libro(5, "Ficciones", "978-84-376-0498-5", 1944, 5));
        libros.push_back(Libro(6, "El amor en los tiempos del colera", "978-84-376-0499-2", 1985, 1));
        
        // Actualizar contadores
        next_libro_id = 7;
        
        // Agregar estudiantes de ejemplo
        estudiantes.push_back(Estudiante(1, "Maria Gonzalez", "10mo grado"));
        estudiantes.push_back(Estudiante(2, "Carlos Rodriguez", "11mo grado"));
        estudiantes.push_back(Estudiante(3, "Ana Martinez", "9no grado"));
        
        // Actualizar contadores
        next_estudiante_id = 4;
        
        cout << "✓ Datos de ejemplo cargados: " << autores.size() << " autores, " 
             << libros.size() << " libros, " << estudiantes.size() << " estudiantes." << endl;
    }
    
    /**
     * Carga todos los datos desde archivos .txt al iniciar el programa
     */
    void cargarDatos() {
        cargarAutores();
        cargarLibros();
        cargarEstudiantes();
        cargarPrestamos();
        cout << "✓ Datos cargados exitosamente desde archivos." << endl;
    }
    
    /**
     * Guarda todos los datos a archivos .txt
     */
    void guardarDatos() {
        guardarAutores();
        guardarLibros();
        guardarEstudiantes();
        guardarPrestamos();
        cout << "✓ Datos guardados exitosamente en archivos." << endl;
    }
    
    /**
     * Carga autores desde archivo CSV
     */
    void cargarAutores() {
        ifstream archivo(ARCHIVO_AUTORES);
        if (!archivo.is_open()) return;
        
        string linea;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            
            stringstream ss(linea);
            string id_str, nombre, nacionalidad;
            
            getline(ss, id_str, ',');
            getline(ss, nombre, ',');
            getline(ss, nacionalidad, ',');
            
            int id = stoi(id_str);
            autores.push_back(Autor(id, nombre, nacionalidad));
            next_autor_id = max(next_autor_id, id + 1);
        }
        archivo.close();
    }
    
    /**
     * Guarda autores a archivo CSV
     */
    void guardarAutores() {
        ofstream archivo(ARCHIVO_AUTORES);
        for (const auto& autor : autores) {
            archivo << autor.autor_id << "," << autor.nombre << "," << autor.nacionalidad << endl;
        }
        archivo.close();
    }
    
    /**
     * Carga libros desde archivo CSV
     */
    void cargarLibros() {
        ifstream archivo(ARCHIVO_LIBROS);
        if (!archivo.is_open()) return;
        
        string linea;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            
            stringstream ss(linea);
            string id_str, titulo, isbn, anio_str, autor_id_str;
            
            getline(ss, id_str, ',');
            getline(ss, titulo, ',');
            getline(ss, isbn, ',');
            getline(ss, anio_str, ',');
            getline(ss, autor_id_str, ',');
            
            int id = stoi(id_str);
            int anio = stoi(anio_str);
            int autor_id = stoi(autor_id_str);
            
            libros.push_back(Libro(id, titulo, isbn, anio, autor_id));
            next_libro_id = max(next_libro_id, id + 1);
        }
        archivo.close();
    }
    
    /**
     * Guarda libros a archivo CSV
     */
    void guardarLibros() {
        ofstream archivo(ARCHIVO_LIBROS);
        for (const auto& libro : libros) {
            archivo << libro.libro_id << "," << libro.titulo << "," 
                   << libro.isbn << "," << libro.anio_publicacion << "," 
                   << libro.autor_id << endl;
        }
        archivo.close();
    }
    
    /**
     * Carga estudiantes desde archivo CSV
     */
    void cargarEstudiantes() {
        ifstream archivo(ARCHIVO_ESTUDIANTES);
        if (!archivo.is_open()) return;
        
        string linea;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            
            stringstream ss(linea);
            string id_str, nombre, grado;
            
            getline(ss, id_str, ',');
            getline(ss, nombre, ',');
            getline(ss, grado, ',');
            
            int id = stoi(id_str);
            estudiantes.push_back(Estudiante(id, nombre, grado));
            next_estudiante_id = max(next_estudiante_id, id + 1);
        }
        archivo.close();
    }
    
    /**
     * Guarda estudiantes a archivo CSV
     */
    void guardarEstudiantes() {
        ofstream archivo(ARCHIVO_ESTUDIANTES);
        for (const auto& estudiante : estudiantes) {
            archivo << estudiante.estudiante_id << "," << estudiante.nombre << "," 
                   << estudiante.grado << endl;
        }
        archivo.close();
    }
    
    /**
     * Carga préstamos desde archivo CSV
     */
    void cargarPrestamos() {
        ifstream archivo(ARCHIVO_PRESTAMOS);
        if (!archivo.is_open()) return;
        
        string linea;
        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            
            stringstream ss(linea);
            string id_str, libro_id_str, estudiante_id_str, fecha_prestamo, fecha_devolucion;
            
            getline(ss, id_str, ',');
            getline(ss, libro_id_str, ',');
            getline(ss, estudiante_id_str, ',');
            getline(ss, fecha_prestamo, ',');
            getline(ss, fecha_devolucion, ',');
            
            int id = stoi(id_str);
            int libro_id = stoi(libro_id_str);
            int estudiante_id = stoi(estudiante_id_str);
            
            prestamos.push_back(Prestamo(id, libro_id, estudiante_id, fecha_prestamo, fecha_devolucion));
            next_prestamo_id = max(next_prestamo_id, id + 1);
        }
        archivo.close();
    }
    
    /**
     * Guarda préstamos a archivo CSV
     */
    void guardarPrestamos() {
        ofstream archivo(ARCHIVO_PRESTAMOS);
        for (const auto& prestamo : prestamos) {
            archivo << prestamo.prestamo_id << "," << prestamo.libro_id << "," 
                   << prestamo.estudiante_id << "," << prestamo.fecha_prestamo << "," 
                   << prestamo.fecha_devolucion << endl;
        }
        archivo.close();
    }

    // ========================================================================
    // FUNCIONES CRUD PARA AUTORES
    // ========================================================================
    
    /**
     * Agrega un nuevo autor al sistema
     */
    void agregarAutor() {
        cout << "\n=== AGREGAR NUEVO AUTOR ===" << endl;
        
        string nombre, nacionalidad;
        cout << "Nombre del autor: ";
        cin.ignore();
        getline(cin, nombre);
        
        cout << "Nacionalidad: ";
        getline(cin, nacionalidad);
        
        // Validar que el nombre no esté vacío
        if (nombre.empty()) {
            cout << "❌ Error: El nombre del autor no puede estar vacío." << endl;
            return;
        }
        
        // Crear y agregar el autor
        Autor nuevoAutor(next_autor_id++, nombre, nacionalidad);
        autores.push_back(nuevoAutor);
        
        cout << "✅ Autor agregado exitosamente con ID: " << nuevoAutor.autor_id << endl;
    }
    
    /**
     * Lista todos los autores
     */
    void listarAutores() {
        cout << "\n=== LISTA DE AUTORES ===" << endl;
        if (autores.empty()) {
            cout << "No hay autores registrados." << endl;
            return;
        }
        
        cout << left << setw(5) << "ID" << setw(30) << "Nombre" << setw(20) << "Nacionalidad" << endl;
        cout << string(55, '-') << endl;
        
        for (const auto& autor : autores) {
            cout << left << setw(5) << autor.autor_id 
                 << setw(30) << autor.nombre 
                 << setw(20) << autor.nacionalidad << endl;
        }
    }

    // ========================================================================
    // FUNCIONES CRUD PARA LIBROS
    // ========================================================================
    
    /**
     * Agrega un nuevo libro al sistema
     */
    void agregarLibro() {
        cout << "\n=== AGREGAR NUEVO LIBRO ===" << endl;
        
        // Mostrar autores disponibles
        if (autores.empty()) {
            cout << "❌ Error: No hay autores registrados. Debe agregar al menos un autor primero." << endl;
            return;
        }
        
        cout << "Autores disponibles:" << endl;
        listarAutores();
        
        string titulo, isbn;
        int anio_publicacion, autor_id;
        
        cout << "\nTítulo del libro: ";
        cin.ignore();
        getline(cin, titulo);
        
        cout << "ISBN: ";
        getline(cin, isbn);
        
        cout << "Ano de publicacion (1000-2024): ";
        while (!(cin >> anio_publicacion) || anio_publicacion < 1000 || anio_publicacion > 2024) {
            cout << "❌ Error: Ingrese un ano valido entre 1000 y 2024: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        
        cout << "ID del autor: ";
        while (!(cin >> autor_id)) {
            cout << "❌ Error: Ingrese un numero valido para el ID del autor: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        
        // Validaciones
        if (titulo.empty()) {
            cout << "❌ Error: El título no puede estar vacío." << endl;
            return;
        }
        
        if (isbn.empty()) {
            cout << "❌ Error: El ISBN no puede estar vacío." << endl;
            return;
        }
        
        // Verificar que el ISBN no esté duplicado
        if (verificarISBNDuplicado(isbn)) {
            cout << "❌ Error: Ya existe un libro con este ISBN: " << isbn << endl;
            cout << "   Por favor, ingrese un ISBN diferente." << endl;
            return;
        }
        
        // Verificar que el autor existe
        if (!verificarAutorExiste(autor_id)) {
            cout << "❌ Error: El autor con ID " << autor_id << " no existe." << endl;
            return;
        }
        
        // Crear y agregar el libro
        Libro nuevoLibro(next_libro_id++, titulo, isbn, anio_publicacion, autor_id);
        libros.push_back(nuevoLibro);
        
        cout << "✅ Libro agregado exitosamente con ID: " << nuevoLibro.libro_id << endl;
    }
    
    /**
     * Lista todos los libros con información del autor
     */
    void listarLibros() {
        cout << "\n=== LISTA DE LIBROS ===" << endl;
        if (libros.empty()) {
            cout << "No hay libros registrados." << endl;
            return;
        }
        
        cout << left << setw(5) << "ID" << setw(40) << "Título" << setw(15) << "ISBN" 
             << setw(8) << "Año" << setw(30) << "Autor" << endl;
        cout << string(88, '-') << endl;
        
        for (const auto& libro : libros) {
            string nombreAutor = obtenerNombreAutor(libro.autor_id);
            cout << left << setw(5) << libro.libro_id 
                 << setw(40) << libro.titulo 
                 << setw(15) << libro.isbn 
                 << setw(8) << libro.anio_publicacion 
                 << setw(30) << nombreAutor << endl;
        }
    }
    
    /**
     * Verifica si un ISBN ya existe en el sistema
     */
    bool verificarISBNDuplicado(const string& isbn) {
        for (const auto& libro : libros) {
            if (libro.isbn == isbn) {
                return true;
            }
        }
        return false;
    }
    
    /**
     * Verifica si un autor existe
     */
    bool verificarAutorExiste(int autor_id) {
        for (const auto& autor : autores) {
            if (autor.autor_id == autor_id) {
                return true;
            }
        }
        return false;
    }
    
    /**
     * Obtiene el nombre de un autor por su ID
     */
    string obtenerNombreAutor(int autor_id) {
        for (const auto& autor : autores) {
            if (autor.autor_id == autor_id) {
                return autor.nombre;
            }
        }
        return "Autor no encontrado";
    }

    // ========================================================================
    // FUNCIONES CRUD PARA ESTUDIANTES
    // ========================================================================
    
    /**
     * Agrega un nuevo estudiante al sistema
     */
    void agregarEstudiante() {
        cout << "\n=== AGREGAR NUEVO ESTUDIANTE ===" << endl;
        
        string nombre, grado;
        cout << "Nombre del estudiante: ";
        cin.ignore();
        getline(cin, nombre);
        
        cout << "Grado: ";
        getline(cin, grado);
        
        // Validar que el nombre no esté vacío
        if (nombre.empty()) {
            cout << "❌ Error: El nombre del estudiante no puede estar vacío." << endl;
            return;
        }
        
        // Crear y agregar el estudiante
        Estudiante nuevoEstudiante(next_estudiante_id++, nombre, grado);
        estudiantes.push_back(nuevoEstudiante);
        
        cout << "✅ Estudiante agregado exitosamente con ID: " << nuevoEstudiante.estudiante_id << endl;
    }
    
    /**
     * Lista todos los estudiantes
     */
    void listarEstudiantes() {
        cout << "\n=== LISTA DE ESTUDIANTES ===" << endl;
        if (estudiantes.empty()) {
            cout << "No hay estudiantes registrados." << endl;
            return;
        }
        
        cout << left << setw(5) << "ID" << setw(30) << "Nombre" << setw(20) << "Grado" << endl;
        cout << string(55, '-') << endl;
        
        for (const auto& estudiante : estudiantes) {
            cout << left << setw(5) << estudiante.estudiante_id 
                 << setw(30) << estudiante.nombre 
                 << setw(20) << estudiante.grado << endl;
        }
    }

    // ========================================================================
    // FUNCIONES CRUD PARA PRÉSTAMOS
    // ========================================================================
    
    /**
     * Agrega un nuevo préstamo al sistema
     */
    void agregarPrestamo() {
        cout << "\n=== AGREGAR NUEVO PRÉSTAMO ===" << endl;
        
        // Verificar que hay libros y estudiantes
        if (libros.empty()) {
            cout << "❌ Error: No hay libros registrados." << endl;
            return;
        }
        
        if (estudiantes.empty()) {
            cout << "❌ Error: No hay estudiantes registrados." << endl;
            return;
        }
        
        // Mostrar libros disponibles
        cout << "Libros disponibles:" << endl;
        listarLibros();
        
        // Mostrar estudiantes disponibles
        cout << "\nEstudiantes disponibles:" << endl;
        listarEstudiantes();
        
        int libro_id, estudiante_id;
        cout << "\nID del libro a prestar: ";
        while (!(cin >> libro_id)) {
            cout << "❌ Error: Ingrese un numero valido para el ID del libro: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        
        cout << "ID del estudiante: ";
        while (!(cin >> estudiante_id)) {
            cout << "❌ Error: Ingrese un numero valido para el ID del estudiante: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        
        // Validar que el libro existe
        if (!verificarLibroExiste(libro_id)) {
            cout << "❌ Error: El libro con ID " << libro_id << " no existe." << endl;
            return;
        }
        
        // Validar que el estudiante existe
        if (!verificarEstudianteExiste(estudiante_id)) {
            cout << "❌ Error: El estudiante con ID " << estudiante_id << " no existe." << endl;
            return;
        }
        
        // Verificar que el libro está disponible
        if (!verificarLibroDisponible(libro_id)) {
            cout << "❌ Error: El libro no está disponible (ya está prestado)." << endl;
            return;
        }
        
        // Obtener fecha actual
        string fecha_actual = obtenerFechaActual();
        
        // Crear y agregar el préstamo
        Prestamo nuevoPrestamo(next_prestamo_id++, libro_id, estudiante_id, fecha_actual);
        prestamos.push_back(nuevoPrestamo);
        
        cout << "✅ Prestamo registrado exitosamente con ID: " << nuevoPrestamo.prestamo_id << endl;
        cout << "Fecha de prestamo: " << fecha_actual << endl;
    }
    
    /**
     * Busca préstamos por estudiante
     */
    void buscarPrestamosPorEstudiante() {
        cout << "\n=== BUSQUEDA DE PRESTAMOS POR ESTUDIANTE ===" << endl;
        
        if (estudiantes.empty()) {
            cout << "No hay estudiantes registrados." << endl;
            return;
        }
        
        // Mostrar estudiantes disponibles
        listarEstudiantes();
        
        int estudiante_id;
        cout << "\nID del estudiante: ";
        while (!(cin >> estudiante_id)) {
            cout << "❌ Error: Ingrese un numero valido para el ID del estudiante: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        
        // Verificar que el estudiante existe
        if (!verificarEstudianteExiste(estudiante_id)) {
            cout << "❌ Error: El estudiante con ID " << estudiante_id << " no existe." << endl;
            return;
        }
        
        // Buscar préstamos del estudiante
        vector<Prestamo> prestamosEstudiante;
        for (const auto& prestamo : prestamos) {
            if (prestamo.estudiante_id == estudiante_id) {
                prestamosEstudiante.push_back(prestamo);
            }
        }
        
        if (prestamosEstudiante.empty()) {
            cout << "El estudiante no tiene préstamos registrados." << endl;
            return;
        }
        
        // Mostrar información del estudiante
        string nombreEstudiante = obtenerNombreEstudiante(estudiante_id);
        cout << "\nPrestamos del estudiante: " << nombreEstudiante << endl;
        cout << left << setw(5) << "ID" << setw(40) << "Libro" << setw(15) << "Fecha Prestamo" 
             << setw(15) << "Fecha Devolucion" << setw(10) << "Estado" << endl;
        cout << string(85, '-') << endl;
        
        for (const auto& prestamo : prestamosEstudiante) {
            string tituloLibro = obtenerTituloLibro(prestamo.libro_id);
            string estado = prestamo.fecha_devolucion.empty() ? "Prestado" : "Devuelto";
            
            cout << left << setw(5) << prestamo.prestamo_id 
                 << setw(40) << tituloLibro 
                 << setw(15) << prestamo.fecha_prestamo 
                 << setw(15) << (prestamo.fecha_devolucion.empty() ? "N/A" : prestamo.fecha_devolucion)
                 << setw(10) << estado << endl;
        }
    }
    
    /**
     * Devuelve un libro (actualiza fecha de devolución)
     */
    void devolverLibro() {
        cout << "\n=== DEVOLVER LIBRO ===" << endl;
        
        int prestamo_id;
        cout << "ID del prestamo a devolver: ";
        while (!(cin >> prestamo_id)) {
            cout << "❌ Error: Ingrese un numero valido para el ID del prestamo: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        
        // Buscar el préstamo
        for (auto& prestamo : prestamos) {
            if (prestamo.prestamo_id == prestamo_id) {
                if (prestamo.fecha_devolucion.empty()) {
                    prestamo.fecha_devolucion = obtenerFechaActual();
        cout << "✅ Libro devuelto exitosamente." << endl;
        cout << "Fecha de devolucion: " << prestamo.fecha_devolucion << endl;
                } else {
                    cout << "❌ Error: Este libro ya fue devuelto anteriormente." << endl;
                }
                return;
            }
        }
        
        cout << "❌ Error: No se encontro el prestamo con ID " << prestamo_id << endl;
    }
    
    /**
     * Verifica si un libro existe
     */
    bool verificarLibroExiste(int libro_id) {
        for (const auto& libro : libros) {
            if (libro.libro_id == libro_id) {
                return true;
            }
        }
        return false;
    }
    
    /**
     * Verifica si un estudiante existe
     */
    bool verificarEstudianteExiste(int estudiante_id) {
        for (const auto& estudiante : estudiantes) {
            if (estudiante.estudiante_id == estudiante_id) {
                return true;
            }
        }
        return false;
    }
    
    /**
     * Verifica si un libro está disponible para préstamo
     */
    bool verificarLibroDisponible(int libro_id) {
        for (const auto& prestamo : prestamos) {
            if (prestamo.libro_id == libro_id && prestamo.fecha_devolucion.empty()) {
                return false; // El libro está prestado
            }
        }
        return true; // El libro está disponible
    }
    
    /**
     * Obtiene el nombre de un estudiante por su ID
     */
    string obtenerNombreEstudiante(int estudiante_id) {
        for (const auto& estudiante : estudiantes) {
            if (estudiante.estudiante_id == estudiante_id) {
                return estudiante.nombre;
            }
        }
        return "Estudiante no encontrado";
    }
    
    /**
     * Obtiene el título de un libro por su ID
     */
    string obtenerTituloLibro(int libro_id) {
        for (const auto& libro : libros) {
            if (libro.libro_id == libro_id) {
                return libro.titulo;
            }
        }
        return "Libro no encontrado";
    }
    
    /**
     * Obtiene la fecha actual en formato YYYY-MM-DD
     */
    string obtenerFechaActual() {
        time_t ahora = time(0);
        tm* ltm = localtime(&ahora);
        
        stringstream ss;
        ss << (1900 + ltm->tm_year) << "-" 
           << setfill('0') << setw(2) << (1 + ltm->tm_mon) << "-" 
           << setfill('0') << setw(2) << ltm->tm_mday;
        
        return ss.str();
    }

    // ========================================================================
    // FUNCIONES DE ESTADÍSTICAS Y REPORTES
    // ========================================================================
    
    /**
     * Muestra estadísticas generales del sistema
     */
    void mostrarEstadisticas() {
        cout << "\n=== ESTADISTICAS DEL SISTEMA ===" << endl;
        cout << "Total de autores: " << autores.size() << endl;
        cout << "Total de libros: " << libros.size() << endl;
        cout << "Total de estudiantes: " << estudiantes.size() << endl;
        cout << "Total de prestamos: " << prestamos.size() << endl;
        
        // Contar libros prestados actualmente
        int librosPrestados = 0;
        for (const auto& prestamo : prestamos) {
            if (prestamo.fecha_devolucion.empty()) {
                librosPrestados++;
            }
        }
        cout << "Libros actualmente prestados: " << librosPrestados << endl;
        cout << "Libros disponibles: " << (libros.size() - librosPrestados) << endl;
    }

    // ========================================================================
    // MENÚ PRINCIPAL DEL SISTEMA
    // ========================================================================
    
    /**
     * Muestra el menú principal y maneja la navegación
     */
    void mostrarMenu() {
        int opcion;
        
        do {
    cout << "\n" << string(60, '=') << endl;
    cout << "    SISTEMA DE GESTION DE BIBLIOTECA ESCOLAR" << endl;
    cout << string(60, '=') << endl;
    cout << "1.  Agregar autor" << endl;
    cout << "2.  Listar autores" << endl;
    cout << "3.  Agregar libro" << endl;
    cout << "4.  Listar libros" << endl;
    cout << "5.  Agregar estudiante" << endl;
    cout << "6.  Listar estudiantes" << endl;
    cout << "7.  Agregar prestamo" << endl;
    cout << "8.  Buscar prestamos por estudiante" << endl;
    cout << "9.  Devolver libro" << endl;
    cout << "10. Mostrar estadisticas" << endl;
    cout << "11. Guardar datos" << endl;
    cout << "12. Cargar datos" << endl;
    cout << "0.  Salir" << endl;
    cout << string(60, '=') << endl;
        cout << "Seleccione una opcion: ";
            
        while (!(cin >> opcion)) {
            cout << "❌ Error: Ingrese un numero valido (0-12): ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
            
            switch (opcion) {
                case 1:
                    agregarAutor();
                    break;
                case 2:
                    listarAutores();
                    break;
                case 3:
                    agregarLibro();
                    break;
                case 4:
                    listarLibros();
                    break;
                case 5:
                    agregarEstudiante();
                    break;
                case 6:
                    listarEstudiantes();
                    break;
                case 7:
                    agregarPrestamo();
                    break;
                case 8:
                    buscarPrestamosPorEstudiante();
                    break;
                case 9:
                    devolverLibro();
                    break;
                case 10:
                    mostrarEstadisticas();
                    break;
                case 11:
                    guardarDatos();
                    break;
                case 12:
                    cargarDatos();
                    break;
                case 0:
                    cout << "\n¡Gracias por usar el Sistema de Gestion de Biblioteca!" << endl;
                    cout << "Los datos se guardaran automaticamente al salir." << endl;
                    break;
                default:
                    cout << "❌ Opcion invalida. Por favor, seleccione una opcion entre 0 y 12." << endl;
            }
            
            if (opcion != 0) {
                cout << "\nPresione Enter para continuar...";
                cin.ignore();
                cin.get();
            }
            
        } while (opcion != 0);
    }
};

// ============================================================================
// FUNCIÓN PRINCIPAL DEL PROGRAMA
// ============================================================================

int main() {
    cout << "Bienvenido al Sistema de Gestion de Biblioteca Escolar" << endl;
    cout << "Desarrollado con C++ - Estructura normalizada hasta 3FN" << endl;
    
    // Crear instancia del sistema
    SistemaBiblioteca sistema;
    
    // Mostrar menú principal
    sistema.mostrarMenu();
    
    return 0;
}
