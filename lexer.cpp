#include "lexer.hpp"
#include <cctype>

// ============================================================================
// LEXER - Analisador Léxico
// Converte o código fonte Go em uma sequência de tokens
// ============================================================================

Lexer::Lexer(const std::string& src) : source(src), position(0) {}

// Avança para o próximo caractere
char Lexer::advance() {
    if (position >= source.length()) {
        return '\0';
    }
    return source[position++];
}

// Olha o caractere atual sem consumir
char Lexer::peek() const {
    if (position >= source.length()) {
        return '\0';
    }
    return source[position];
}

// Pula espaços em branco
void Lexer::skip_whitespace() {
    while (std::isspace(peek())) {
        advance();
    }
}

// Pula comentários de linha (// ...)
bool Lexer::skip_comment() {
    if (peek() == '/' && position + 1 < source.length() && source[position + 1] == '/') {
        advance(); // primeiro /
        advance(); // segundo /
        while (peek() != '\n' && peek() != '\0') {
            advance();
        }
        return true;
    }
    return false;
}

// Lê um número (apenas inteiros)
Token Lexer::read_number() {
    std::string num;
    while (std::isdigit(peek())) {
        num += advance();
    }
    return Token(TokenType::NUMBER, num);
}

// Lê um identificador ou palavra reservada
Token Lexer::read_identifier() {
    std::string id;
    while (std::isalnum(peek()) || peek() == '_') {
        id += advance();
    }
    
    // Verificar se é palavra reservada
    if (id == "var") return Token(TokenType::VAR, id);
    if (id == "func") return Token(TokenType::FUNC, id);
    if (id == "return") return Token(TokenType::RETURN, id);
    if (id == "if") return Token(TokenType::IF, id);
    if (id == "else") return Token(TokenType::ELSE, id);
    if (id == "for") return Token(TokenType::FOR, id);
    if (id == "true") return Token(TokenType::TRUE, id);
    if (id == "false") return Token(TokenType::FALSE, id);
    if (id == "print") return Token(TokenType::PRINT, id);
    if (id == "int") return Token(TokenType::INT_TYPE, id);
    if (id == "bool") return Token(TokenType::BOOL_TYPE, id);
    
    // Se não for palavra reservada, é um identificador
    return Token(TokenType::IDENTIFIER, id);
}

// Obtém o próximo token
Token Lexer::next_token() {
    skip_whitespace();
    
    // Verificar comentários antes de processar '/'
    while (skip_comment()) {
        skip_whitespace();
    }
    
    char current = peek();
    
    // Fim do arquivo
    if (current == '\0') {
        return Token(TokenType::END_OF_FILE, "");
    }
    
    // Números
    if (std::isdigit(current)) {
        return read_number();
    }
    
    // Identificadores e palavras reservadas
    if (std::isalpha(current) || current == '_') {
        return read_identifier();
    }
    
    // Verificar novamente se é comentário (antes de consumir '/')
    if (current == '/' && position + 1 < source.length() && source[position + 1] == '/') {
        skip_comment();
        return next_token();  // recursão para pegar o próximo token válido
    }
    
    // Operadores e delimitadores
    advance(); // consome o caractere
    
    switch (current) {
        case '+': return Token(TokenType::PLUS, "+");
        case '-': return Token(TokenType::MINUS, "-");
        case '*': return Token(TokenType::MULTIPLY, "*");
        case '/': return Token(TokenType::DIVIDE, "/");
        case '(': return Token(TokenType::LPAREN, "(");
        case ')': return Token(TokenType::RPAREN, ")");
        case '{': return Token(TokenType::LBRACE, "{");
        case '}': return Token(TokenType::RBRACE, "}");
        case ',': return Token(TokenType::COMMA, ",");
        case '\n': return Token(TokenType::NEWLINE, "\\n");
        
        // Operadores de comparação e atribuição
        case '=':
            if (peek() == '=') {
                advance();
                return Token(TokenType::EQUAL, "==");
            }
            return Token(TokenType::ASSIGN, "=");
            
        case '!':
            if (peek() == '=') {
                advance();
                return Token(TokenType::NOT_EQUAL, "!=");
            }
            return Token(TokenType::NOT, "!");
            
        case '<':
            if (peek() == '=') {
                advance();
                return Token(TokenType::LESS_EQUAL, "<=");
            }
            return Token(TokenType::LESS, "<");
            
        case '>':
            if (peek() == '=') {
                advance();
                return Token(TokenType::GREATER_EQUAL, ">=");
            }
            return Token(TokenType::GREATER, ">");
            
        case ':':
            if (peek() == '=') {
                advance();
                return Token(TokenType::DECLARE_ASSIGN, ":=");
            }
            return Token(TokenType::COLON, ":");
            
        default:
            return Token(TokenType::UNKNOWN, std::string(1, current));
    }
}

// Tokeniza todo o código fonte
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    Token token = next_token();
    
    while (token.type != TokenType::END_OF_FILE) {
        // Ignorar newlines para simplificar o parser
        if (token.type != TokenType::NEWLINE) {
            tokens.push_back(token);
        }
        token = next_token();
    }
    
    tokens.push_back(token); // adiciona EOF
    return tokens;
}
