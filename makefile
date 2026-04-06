#	Nombre del ejecutable final
TARGET = programa

#   Directorios de código fuente (.cpp) y cabeceras (.hpp)
SRC_DIR = src
INC_DIR = include

#	Compilador a utilizar, ej, gcc, clang, gfortran, o en este caso, g++
CXX = g++

#	Banderas del compilador:
#   -g: Información de depuración
#   -Wall: Muestra advertencias
#   -std=c++23: Compila usando C++23
#   -I: Indica dónde buscar los archivos .h/.hpp (directorio actual e include)
CXXFLAGS = -g -std=c++23 -I$(INC_DIR) -I.

#	Bibliotecas externas (usar si se requieren flags como -lm para mates)
# LIBS = 

#   Palabras que usa el makefile que podrian ser el nombre de un programa
.PHONY: default all clean cleanall run

#   Compilacion por defecto
default: $(TARGET)
all: default

#	Busca automáticamente los archivos fuente (.cpp) en el directorio raíz
#   y en las subcarpetas de 'src'.
SOURCES = $(wildcard *.cpp) $(wildcard $(SRC_DIR)/*.cpp)

#   Genera la lista de archivos objeto (.o)
OBJECTS = $(patsubst %.cpp, %.o, $(SOURCES))

#	Incluye archivos de cabecera para detectar cambios y recompilar si es necesario.
HEADERS = $(wildcard *.h *.hpp) $(wildcard $(INC_DIR)/*.hpp)

#	Compila archivos .cpp que hayan sido modificados
#	$< : El archivo fuente
#	$@ : El archivo de salida
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

#	Preserva archivos intermedios
.PRECIOUS: $(TARGET) $(OBJECTS)

#	Enlaza los objetos y crea el ejecutable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LIBS) -o $@

#	Borra archivos objeto en la raíz y en los subdirectorios
clean:
	-rm -f *.o $(SRC_DIR)/**/*.o core

#	Borra archivos .o y el ejecutable
cleanall: clean
	-rm -f $(TARGET)

run: default
	./$(TARGET)