# Compilador i flags
CXX = g++-11
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS = -lesin

# Arxius del projecte (comuns)
SRCS_COMMON = terminal.cpp contenidor.cpp ubicacio.cpp

# --- TRIA EL MAIN AQUÍ ---
# Opcions:
#   MAIN = driver_gestterm.cpp   # per provar amb jocs de prova
#   MAIN = main.cpp              # per provar amb el teu main
MAIN = main.cpp

# Executable de sortida
TARGET = gestterm

# Regla per compilar
$(TARGET): $(MAIN) $(SRCS_COMMON)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(MAIN) $(SRCS_COMMON) $(LDFLAGS)

# Regles per canviar fàcilment el main
.PHONY: driver mytest clean

driver:
	$(MAKE) MAIN=driver_gestterm.cpp

mytest:
	$(MAKE) MAIN=main.cpp

# Neteja
clean:
	rm -f $(TARGET)

