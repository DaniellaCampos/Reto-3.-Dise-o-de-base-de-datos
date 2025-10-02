# Makefile para el Sistema de Gestión de Biblioteca Escolar
# Compilador: g++
# Estándar: C++11

# Variables
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = biblioteca_sistema
SOURCE = biblioteca_sistema.cpp

# Regla principal
all: $(TARGET)

# Compilar el programa
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# Limpiar archivos generados
clean:
	rm -f $(TARGET) *.o

# Limpiar archivos de datos (¡CUIDADO! Esto elimina todos los datos)
clean-data:
	rm -f autores.txt libros.txt estudiantes.txt prestamos.txt

# Limpiar todo
clean-all: clean clean-data

# Ejecutar el programa
run: $(TARGET)
	./$(TARGET)

# Instalar dependencias (si es necesario)
install:
	@echo "No se requieren dependencias externas para este proyecto."

# Mostrar ayuda
help:
	@echo "Comandos disponibles:"
	@echo "  make          - Compilar el programa"
	@echo "  make run      - Compilar y ejecutar"
	@echo "  make clean    - Limpiar archivos compilados"
	@echo "  make clean-data - Limpiar archivos de datos"
	@echo "  make clean-all - Limpiar todo"
	@echo "  make help     - Mostrar esta ayuda"

# Marcar como phony (no son archivos)
.PHONY: all clean clean-data clean-all run install help
