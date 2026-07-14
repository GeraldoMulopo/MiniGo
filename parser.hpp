#ifndef PARSER_HPP
#define PARSER_HPP

#include "lexer.hpp"
#include "ast.hpp"
#include <vector>
#include <memory>

// ============================================================================
// PARSER - Analisador Sintático
// Usa análise recursiva descendente para construir a AST
// ============================================================================

class Parser {
private:
    std::vector<Token> tokens;
    size_t current;
    
    // Métodos auxiliares
    Token peek() const;
    Token advance();
    bool check(TokenType type) const;
    Token expect(TokenType type, const std::string& message);
    
    // Parsing de declarações
    std::unique_ptr<ASTNode> parse_declaration();
    std::unique_ptr<ASTNode> parse_function();
    
    // Parsing de statements
    std::unique_ptr<ASTNode> parse_statement();
    std::unique_ptr<ASTNode> parse_var_decl();
    std::unique_ptr<ASTNode> parse_assignment_or_expr();
    std::unique_ptr<ASTNode> parse_return();
    std::unique_ptr<ASTNode> parse_if();
    std::unique_ptr<ASTNode> parse_for();
    std::unique_ptr<ASTNode> parse_print();
    std::unique_ptr<ASTNode> parse_block();
    
    // Parsing de expressões (em ordem de precedência)
    std::unique_ptr<ASTNode> parse_expression();
    std::unique_ptr<ASTNode> parse_comparison();
    std::unique_ptr<ASTNode> parse_additive();
    std::unique_ptr<ASTNode> parse_multiplicative();
    std::unique_ptr<ASTNode> parse_unary();
    std::unique_ptr<ASTNode> parse_primary();
    
public:
    Parser(const std::vector<Token>& toks);
    std::unique_ptr<ProgramNode> parse();
};

#endif // PARSER_HPP
