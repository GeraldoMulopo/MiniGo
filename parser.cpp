#include "parser.hpp"
#include <iostream>
#include <stdexcept>

// ============================================================================
// PARSER - Analisador Sintático
// Constrói uma AST a partir dos tokens
// Usa análise recursiva descendente
// ============================================================================

Parser::Parser(const std::vector<Token>& toks) : tokens(toks), current(0) {}

// Olha o token atual sem consumir
Token Parser::peek() const {
    if (current >= tokens.size()) {
        return Token(TokenType::END_OF_FILE, "");
    }
    return tokens[current];
}

// Consome e retorna o token atual
Token Parser::advance() {
    if (current >= tokens.size()) {
        return Token(TokenType::END_OF_FILE, "");
    }
    return tokens[current++];
}

// Verifica se o token atual é do tipo esperado
bool Parser::check(TokenType type) const {
    return peek().type == type;
}

// Consome token se for do tipo esperado, senão lança erro
Token Parser::expect(TokenType type, const std::string& message) {
    if (!check(type)) {
        throw std::runtime_error("Parse error: " + message + 
                                 " (got '" + peek().value + "')");
    }
    return advance();
}

// ============================================================================
// PARSING DE PROGRAMA E DECLARAÇÕES
// ============================================================================

// Faz o parsing do programa completo
std::unique_ptr<ProgramNode> Parser::parse() {
    auto program = std::make_unique<ProgramNode>();
    
    while (!check(TokenType::END_OF_FILE)) {
        program->statements.push_back(parse_declaration());
    }
    
    return program;
}

// Parsing de declarações (funções ou statements)
std::unique_ptr<ASTNode> Parser::parse_declaration() {
    if (check(TokenType::FUNC)) {
        return parse_function();
    }
    return parse_statement();
}

// Parsing de função: func add(a int, b int) int { ... }
std::unique_ptr<ASTNode> Parser::parse_function() {
    expect(TokenType::FUNC, "Expected 'func'");
    
    Token name = expect(TokenType::IDENTIFIER, "Expected function name");
    expect(TokenType::LPAREN, "Expected '(' after function name");
    
    auto func = std::make_unique<FunctionNode>(name.value, "");
    
    // Parsing dos parâmetros
    if (!check(TokenType::RPAREN)) {
        do {
            Token param_name = expect(TokenType::IDENTIFIER, "Expected parameter name");
            
            std::string param_type;
            if (check(TokenType::INT_TYPE)) {
                param_type = advance().value;
            } else if (check(TokenType::BOOL_TYPE)) {
                param_type = advance().value;
            } else {
                throw std::runtime_error("Expected parameter type");
            }
            
            func->parameters.push_back(Parameter(param_name.value, param_type));
            
            if (check(TokenType::COMMA)) {
                advance();
            } else {
                break;
            }
        } while (true);
    }
    
    expect(TokenType::RPAREN, "Expected ')' after parameters");
    
    // Tipo de retorno (opcional)
    if (check(TokenType::INT_TYPE) || check(TokenType::BOOL_TYPE)) {
        func->return_type = advance().value;
    }
    
    // Corpo da função
    func->body = parse_block();
    
    return func;
}

// ============================================================================
// PARSING DE STATEMENTS
// ============================================================================

std::unique_ptr<ASTNode> Parser::parse_statement() {
    if (check(TokenType::VAR)) {
        return parse_var_decl();
    }
    if (check(TokenType::RETURN)) {
        return parse_return();
    }
    if (check(TokenType::IF)) {
        return parse_if();
    }
    if (check(TokenType::FOR)) {
        return parse_for();
    }
    if (check(TokenType::PRINT)) {
        return parse_print();
    }
    if (check(TokenType::LBRACE)) {
        return parse_block();
    }
    
    // Pode ser atribuição ou expressão
    return parse_assignment_or_expr();
}

// Parsing de declaração de variável: var x int = 10
std::unique_ptr<ASTNode> Parser::parse_var_decl() {
    expect(TokenType::VAR, "Expected 'var'");
    Token name = expect(TokenType::IDENTIFIER, "Expected variable name");
    
    std::string var_type;
    if (check(TokenType::INT_TYPE) || check(TokenType::BOOL_TYPE)) {
        var_type = advance().value;
    } else {
        throw std::runtime_error("Expected type after variable name");
    }
    
    std::unique_ptr<ASTNode> initializer = nullptr;
    if (check(TokenType::ASSIGN)) {
        advance();
        initializer = parse_expression();
    }
    
    return std::make_unique<VarDeclNode>(name.value, var_type, std::move(initializer));
}

// Parsing de atribuição ou expressão: x = 10 ou y := 5
std::unique_ptr<ASTNode> Parser::parse_assignment_or_expr() {
    std::unique_ptr<ASTNode> expr = parse_expression();
    
    // Verificar se é atribuição simples (x = ...)
    if (check(TokenType::ASSIGN)) {
        advance();
        
        // expr deve ser um identificador
        if (expr->type != NodeType::IDENTIFIER) {
            throw std::runtime_error("Invalid assignment target");
        }
        
        auto id = static_cast<IdentifierNode*>(expr.get());
        auto value = parse_expression();
        return std::make_unique<AssignmentNode>(id->name, std::move(value));
    }
    
    // Verificar se é declaração curta (y := ...)
    if (check(TokenType::DECLARE_ASSIGN)) {
        advance();
        
        if (expr->type != NodeType::IDENTIFIER) {
            throw std::runtime_error("Invalid short declaration target");
        }
        
        auto id = static_cast<IdentifierNode*>(expr.get());
        auto value = parse_expression();
        
        // Inferir tipo a partir do valor (simplificado)
        return std::make_unique<VarDeclNode>(id->name, "int", std::move(value));
    }
    
    // É apenas uma expressão
    return std::make_unique<ExprStmtNode>(std::move(expr));
}

// Parsing de return: return x + 1
std::unique_ptr<ASTNode> Parser::parse_return() {
    expect(TokenType::RETURN, "Expected 'return'");
    
    std::unique_ptr<ASTNode> value = nullptr;
    if (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
        value = parse_expression();
    }
    
    return std::make_unique<ReturnNode>(std::move(value));
}

// Parsing de if: if x > 0 { ... } else { ... }
std::unique_ptr<ASTNode> Parser::parse_if() {
    expect(TokenType::IF, "Expected 'if'");
    
    auto condition = parse_expression();
    auto then_block = parse_block();
    
    std::unique_ptr<ASTNode> else_block = nullptr;
    if (check(TokenType::ELSE)) {
        advance();
        if (check(TokenType::IF)) {
            // else if
            else_block = parse_if();
        } else {
            else_block = parse_block();
        }
    }
    
    return std::make_unique<IfNode>(std::move(condition), 
                                     std::move(then_block), 
                                     std::move(else_block));
}

// Parsing de for: for x > 0 { ... }
std::unique_ptr<ASTNode> Parser::parse_for() {
    expect(TokenType::FOR, "Expected 'for'");
    
    auto condition = parse_expression();
    auto body = parse_block();
    
    return std::make_unique<ForNode>(std::move(condition), std::move(body));
}

// Parsing de print: print(x)
std::unique_ptr<ASTNode> Parser::parse_print() {
    expect(TokenType::PRINT, "Expected 'print'");
    expect(TokenType::LPAREN, "Expected '(' after 'print'");
    
    auto expr = parse_expression();
    
    expect(TokenType::RPAREN, "Expected ')' after expression");
    
    return std::make_unique<PrintNode>(std::move(expr));
}

// Parsing de bloco: { ... }
std::unique_ptr<ASTNode> Parser::parse_block() {
    expect(TokenType::LBRACE, "Expected '{'");
    
    auto block = std::make_unique<BlockNode>();
    
    while (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
        block->statements.push_back(parse_statement());
    }
    
    expect(TokenType::RBRACE, "Expected '}'");
    
    return block;
}

// ============================================================================
// PARSING DE EXPRESSÕES
// Precedência: comparação < adição/subtração < multiplicação/divisão < unário < primário
// ============================================================================

std::unique_ptr<ASTNode> Parser::parse_expression() {
    return parse_comparison();
}

// Parsing de comparação: ==, !=, <, >, <=, >=
std::unique_ptr<ASTNode> Parser::parse_comparison() {
    auto left = parse_additive();
    
    while (check(TokenType::EQUAL) || check(TokenType::NOT_EQUAL) ||
           check(TokenType::LESS) || check(TokenType::GREATER) ||
           check(TokenType::LESS_EQUAL) || check(TokenType::GREATER_EQUAL)) {
        Token op = advance();
        auto right = parse_additive();
        left = std::make_unique<BinaryOpNode>(op.value, std::move(left), std::move(right));
    }
    
    return left;
}

// Parsing de adição/subtração: +, -
std::unique_ptr<ASTNode> Parser::parse_additive() {
    auto left = parse_multiplicative();
    
    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        Token op = advance();
        auto right = parse_multiplicative();
        left = std::make_unique<BinaryOpNode>(op.value, std::move(left), std::move(right));
    }
    
    return left;
}

// Parsing de multiplicação/divisão: *, /
std::unique_ptr<ASTNode> Parser::parse_multiplicative() {
    auto left = parse_unary();
    
    while (check(TokenType::MULTIPLY) || check(TokenType::DIVIDE)) {
        Token op = advance();
        auto right = parse_unary();
        left = std::make_unique<BinaryOpNode>(op.value, std::move(left), std::move(right));
    }
    
    return left;
}

// Parsing de operadores unários: -, !
std::unique_ptr<ASTNode> Parser::parse_unary() {
    if (check(TokenType::MINUS) || check(TokenType::NOT)) {
        Token op = advance();
        auto operand = parse_unary();
        return std::make_unique<UnaryOpNode>(op.value, std::move(operand));
    }
    
    return parse_primary();
}

// Parsing de expressões primárias: números, booleanos, identificadores, chamadas, parênteses
std::unique_ptr<ASTNode> Parser::parse_primary() {
    // Número
    if (check(TokenType::NUMBER)) {
        Token num = advance();
        return std::make_unique<NumberNode>(std::stoi(num.value));
    }
    
    // Booleano true
    if (check(TokenType::TRUE)) {
        advance();
        return std::make_unique<BooleanNode>(true);
    }
    
    // Booleano false
    if (check(TokenType::FALSE)) {
        advance();
        return std::make_unique<BooleanNode>(false);
    }
    
    // Identificador ou chamada de função
    if (check(TokenType::IDENTIFIER)) {
        Token id = advance();
        
        // Verificar se é chamada de função
        if (check(TokenType::LPAREN)) {
            advance();
            auto call = std::make_unique<CallNode>(id.value);
            
            // Parsing dos argumentos
            if (!check(TokenType::RPAREN)) {
                do {
                    call->arguments.push_back(parse_expression());
                    
                    if (check(TokenType::COMMA)) {
                        advance();
                    } else {
                        break;
                    }
                } while (true);
            }
            
            expect(TokenType::RPAREN, "Expected ')' after arguments");
            return call;
        }
        
        // É apenas um identificador
        return std::make_unique<IdentifierNode>(id.value);
    }
    
    // Expressão entre parênteses
    if (check(TokenType::LPAREN)) {
        advance();
        auto expr = parse_expression();
        expect(TokenType::RPAREN, "Expected ')' after expression");
        return expr;
    }
    
    throw std::runtime_error("Unexpected token: " + peek().value);
}
