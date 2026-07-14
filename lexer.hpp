#ifndef LEXER_HPP
#define LEXER_HPP

#include <string>
#include <vector>

// ============================================================================
// TOKENS - Unidades léxicas do código fonte
// ============================================================================

enum class TokenType {
    // Literais
    NUMBER,
    IDENTIFIER,
    TRUE,
    FALSE,
    
    // Palavras reservadas
    VAR,
    FUNC,
    RETURN,
    IF,
    ELSE,
    FOR,
    PRINT,
    
    // Tipos
    INT_TYPE,
    BOOL_TYPE,
    
    // Operadores aritméticos
    PLUS,           // +
    MINUS,          // -
    MULTIPLY,       // *
    DIVIDE,         // /
    
    // Operadores de comparação
    EQUAL,          // ==
    NOT_EQUAL,      // !=
    LESS,           // <
    GREATER,        // >
    LESS_EQUAL,     // <=
    GREATER_EQUAL,  // >=
    NOT,            // !
    
    // Atribuição
    ASSIGN,         // =
    DECLARE_ASSIGN, // :=
    
    // Delimitadores
    LPAREN,         // (
    RPAREN,         // )
    LBRACE,         // {
    RBRACE,         // }
    COMMA,          // ,
    COLON,          // :
    NEWLINE,        // \n
    
    // Controle
    END_OF_FILE,
    UNKNOWN
};

// Estrutura que representa um token
struct Token {
    TokenType type;
    std::string value;
    
    Token(TokenType t, const std::string& v) : type(t), value(v) {}
};

// ============================================================================
// LEXER - Analisador Léxico
// ============================================================================

class Lexer {
private:
    std::string source;     // código fonte
    size_t position;        // posição atual no código
    
    char advance();         // consome e retorna próximo caractere
    char peek() const;      // olha próximo caractere sem consumir
    void skip_whitespace(); // pula espaços em branco
    bool skip_comment();    // pula comentários de linha // (retorna true se pulou)
    Token read_number();    // lê número literal
    Token read_identifier();// lê identificador ou palavra reservada
    
public:
    Lexer(const std::string& src);
    Token next_token();                 // obtém próximo token
    std::vector<Token> tokenize();      // tokeniza todo o código
};

#endif // LEXER_HPP
