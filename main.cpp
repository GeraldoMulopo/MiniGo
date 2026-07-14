#include "lexer.hpp"
#include "parser.hpp"
#include "interpreter.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

// ============================================================================
// MAIN - Ponto de entrada do interpretador MiniGo
// ============================================================================

// Lê o conteúdo de um arquivo
std::string read_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    // Verificar argumentos
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename.go>" << std::endl;
        std::cerr << "Example: " << argv[0] << " program.go" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    
    try {
        // 1. Ler o código fonte
        std::string source = read_file(filename);
        
        std::cout << "=== MiniGo Interpreter ===" << std::endl;
        std::cout << "Reading file: " << filename << std::endl;
        std::cout << std::endl;
        
        // 2. Análise léxica (Lexer)
        Lexer lexer(source);
        std::vector<Token> tokens = lexer.tokenize();
        
        std::cout << "Lexer: " << tokens.size() << " tokens generated" << std::endl;
        
        // 3. Análise sintática (Parser)
        Parser parser(tokens);
        std::unique_ptr<ProgramNode> ast = parser.parse();
        
        std::cout << "Parser: AST constructed successfully" << std::endl;
        std::cout << std::endl;
        
        // 4. Execução (Interpreter)
        std::cout << "=== Program Output ===" << std::endl;
        Interpreter interpreter;
        interpreter.execute(ast.get());
        
        std::cout << std::endl;
        std::cout << "=== Execution completed ===" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << std::endl;
        std::cerr << "ERROR: " << e.what() << std::endl;
        return 1;
    }
}
