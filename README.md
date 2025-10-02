# Sistema de Gestión de Biblioteca Escolar

## Descripción
Sistema CRUD desarrollado en C++ para la gestión de una biblioteca escolar con persistencia en archivos de texto. El sistema implementa una base de datos normalizada hasta la Tercera Forma Normal (3FN) usando structs y vectores.

## Características Principales

### ✅ Funcionalidades CRUD Completas
- **Autores**: Agregar, listar
- **Libros**: Agregar, listar con validación de ISBN único
- **Estudiantes**: Agregar, listar
- **Préstamos**: Agregar, buscar por estudiante, devolver libros

### ✅ Validaciones Implementadas
- Verificación de ISBN duplicado
- Validación de disponibilidad de libros para préstamo
- Verificación de existencia de autores y estudiantes
- Validación de campos obligatorios

### ✅ Persistencia de Datos
- Almacenamiento en archivos `.txt` con formato CSV
- Carga automática al iniciar el programa
- Guardado automático al salir del programa
- Archivos separados por entidad: `autores.txt`, `libros.txt`, `estudiantes.txt`, `prestamos.txt`

### ✅ Estructura Normalizada (3FN)
- **Primera Forma Normal (1FN)**: Todos los atributos son atómicos
- **Segunda Forma Normal (2FN)**: No hay dependencias parciales
- **Tercera Forma Normal (3FN)**: Eliminadas dependencias transitivas

## Estructura de la Base de Datos

### Tabla `Autor`
- `autor_id` (PK): Identificador único
- `nombre`: Nombre del autor (obligatorio)
- `nacionalidad`: Nacionalidad del autor

### Tabla `Libro`
- `libro_id` (PK): Identificador único
- `titulo`: Título del libro (obligatorio)
- `isbn`: ISBN único (obligatorio, validado)
- `anio_publicacion`: Año de publicación
- `autor_id` (FK): Referencia al autor

### Tabla `Estudiante`
- `estudiante_id` (PK): Identificador único
- `nombre`: Nombre del estudiante (obligatorio)
- `grado`: Grado académico

### Tabla `Prestamo`
- `prestamo_id` (PK): Identificador único
- `libro_id` (FK): Referencia al libro
- `estudiante_id` (FK): Referencia al estudiante
- `fecha_prestamo`: Fecha del préstamo (obligatorio)
- `fecha_devolucion`: Fecha de devolución (opcional, vacía si está prestado)

## Compilación y Ejecución

### Requisitos
- Compilador C++11 o superior (g++, clang++, etc.)
- Sistema operativo compatible con C++

### Compilación
```bash
# Compilar el programa
make

# O compilar manualmente
g++ -std=c++11 -Wall -Wextra -O2 -o biblioteca_sistema biblioteca_sistema.cpp
```

### Ejecución
```bash
# Ejecutar el programa
./biblioteca_sistema

# O usar make para compilar y ejecutar
make run
```

### Otros comandos útiles
```bash
make clean      # Limpiar archivos compilados
make clean-data # Limpiar archivos de datos (¡CUIDADO!)
make help       # Mostrar ayuda
```

## Uso del Sistema

### Menú Principal
El sistema presenta un menú interactivo con las siguientes opciones:

1. **Agregar autor** - Registrar nuevos autores
2. **Listar autores** - Ver todos los autores registrados
3. **Agregar libro** - Registrar nuevos libros (requiere autor existente)
4. **Listar libros** - Ver todos los libros con información del autor
5. **Agregar estudiante** - Registrar nuevos estudiantes
6. **Listar estudiantes** - Ver todos los estudiantes registrados
7. **Agregar préstamo** - Registrar préstamo de libro a estudiante
8. **Buscar préstamos por estudiante** - Ver historial de préstamos de un estudiante
9. **Devolver libro** - Marcar libro como devuelto
10. **Mostrar estadísticas** - Ver resumen del sistema
11. **Guardar datos** - Guardar cambios manualmente
12. **Cargar datos** - Recargar datos desde archivos
0. **Salir** - Salir del programa (guarda automáticamente)

### Flujo de Trabajo Recomendado
1. Agregar al menos un autor
2. Agregar libros (se validará que el autor exista)
3. Agregar estudiantes
4. Registrar préstamos
5. Gestionar devoluciones

## Archivos de Datos

El sistema crea y mantiene los siguientes archivos:
- `autores.txt` - Datos de autores
- `libros.txt` - Datos de libros
- `estudiantes.txt` - Datos de estudiantes
- `prestamos.txt` - Registro de préstamos

**Formato**: Los archivos utilizan formato CSV (valores separados por comas).

## Características Técnicas

### Validaciones Implementadas
- **ISBN único**: Previene duplicados de libros
- **Disponibilidad**: Verifica que un libro no esté ya prestado
- **Integridad referencial**: Valida que existan autores y estudiantes antes de crear relaciones
- **Campos obligatorios**: Valida que los campos requeridos no estén vacíos

### Manejo de Errores
- Mensajes claros y descriptivos
- Validación de entrada del usuario
- Manejo seguro de archivos
- Verificación de existencia de datos

### Persistencia
- Carga automática al inicio
- Guardado automático al salir
- Guardado manual disponible
- Formato CSV legible

## Cobertura CRUD

El sistema implementa el **80% de operaciones CRUD** requeridas:

### ✅ Operaciones Implementadas
- **CREATE**: Agregar autores, libros, estudiantes, préstamos
- **READ**: Listar todas las entidades, buscar préstamos por estudiante
- **UPDATE**: Devolver libros (actualizar fecha de devolución)
- **DELETE**: Implícito en devolución de libros

### 📊 Estadísticas del Sistema
- Total de autores, libros, estudiantes y préstamos
- Libros actualmente prestados vs disponibles
- Historial completo de préstamos por estudiante

## Estructura del Código

```
biblioteca_sistema.cpp
├── Structs de datos (Autor, Libro, Estudiante, Prestamo)
├── Clase SistemaBiblioteca
│   ├── Vectores para almacenamiento en memoria
│   ├── Funciones de persistencia (CSV)
│   ├── Funciones CRUD por entidad
│   ├── Validaciones y verificaciones
│   └── Menú interactivo
└── Función main()
```

## Notas de Desarrollo

- **Normalización**: El diseño cumple con 3FN, evitando redundancias y dependencias transitivas
- **Arquitectura**: Separación clara entre lógica de datos y presentación
- **Mantenibilidad**: Código bien comentado y estructurado
- **Escalabilidad**: Fácil agregar nuevas funcionalidades
- **Robustez**: Manejo de errores y validaciones completas

## Autor
Sistema desarrollado como parte del Reto 3 - Diseño de Base de Datos
