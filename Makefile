# ============================================================================
# Makefile para o interpretador MiniGo
# ============================================================================

# Compilador e flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Nome do executável
TARGET = minigo

# Arquivos fonte
SOURCES = main.cpp lexer.cpp parser.cpp interpreter.cpp

# Arquivos objeto (gerados a partir dos .cpp)
OBJECTS = $(SOURCES:.cpp=.o)

# Headers
HEADERS = lexer.hpp parser.hpp ast.hpp interpreter.hpp environment.hpp

# ============================================================================
# Regras
# ============================================================================

# Regra padrão: compila o executável
all: $(TARGET)

# Compila o executável a partir dos objetos
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build successful! Executable: $(TARGET)"

# Compila arquivos .cpp em .o
%.o: %.cpp $(HEADERS)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpa arquivos compilados
clean:
	@echo "Cleaning build files..."
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete!"

# Recompila tudo do zero
rebuild: clean all

# Executa um programa de exemplo
run: $(TARGET)
	./$(TARGET) examples/01_variables.go

# Mostra informações sobre o projeto
info:
	@echo "MiniGo Interpreter"
	@echo "=================="
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Sources: $(SOURCES)"
	@echo "Target: $(TARGET)"

# Indica que estas regras não geram arquivos
.PHONY: all clean rebuild run info
