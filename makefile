CXX = g++
CXXFLAGS = -std=c++11 -O2 -DDEBUG
LIBS = -lGL -lGLU -lglut -lm

# Arquivos fonte
SRC = main.cpp boid.cpp camera.cpp world.cpp graphics.cpp

# Diretório para objetos
BINDIR = bin
OBJ = $(SRC:%.cpp=$(BINDIR)/%.o)
TARGET = $(BINDIR)/boids

$(shell mkdir -p $(BINDIR))

# Regra principal
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ) $(LIBS)
	@echo "Compilação concluída: $(TARGET)"

# Objetos
$(BINDIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "Compilado: $<"

clean:
	rm -rf $(BINDIR)
	@echo "Arquivos de compilação removidos"

rebuild: clean $(TARGET)

.PHONY: clean rebuild