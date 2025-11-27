# Compilador y flags
CXX = g++-11
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS = -lesin

# Archivos fuente
SRCS = main.cpp terminal.cpp contenidor.cpp ubicacio.cpp

# Archivo ejecutable
TARGET = gestterm

# Regla por defecto
all: $(TARGET)

# Regla para compilar el ejecutable
$(TARGET): $(SRCS)
	@# Elimina el ejecutable antiguo (por si acaso)
	@rm -f $(TARGET)
	@# Intenta compilar
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS)

# Limpieza
clean:
	rm -f $(TARGET)

.PHONY: all clean
