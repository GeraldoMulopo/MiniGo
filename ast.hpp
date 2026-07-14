#ifndef AST_HPP
#define AST_HPP

#include <string>
#include <vector>
#include <memory>

// ============================================================================
// AST - Árvore de Sintaxe Abstrata
// Define todos os tipos de nós para representar o programa Go
// ============================================================================

// Tipos de nós
enum class NodeType {
    // Expressões
    NUMBER,
    BOOLEAN,
    IDENTIFIER,
    BINARY_OP,
    UNARY_OP,
    CALL,
    
    // Statements
    VAR_DECL,
    ASSIGNMENT,
    PRINT,
    RETURN,
    IF,
    FOR,
    BLOCK,
    EXPR_STMT,
    
    // Funções
    FUNCTION,
    PROGRAM
};

// Classe base para todos os nós da AST
struct ASTNode {
    NodeType type;
    
    ASTNode(NodeType t) : type(t) {}
    virtual ~ASTNode() = default;
};

// ============================================================================
// EXPRESSÕES - Produzem valores
// ============================================================================

// Número literal: 42, 100
struct NumberNode : public ASTNode {
    int value;
    
    NumberNode(int val) : ASTNode(NodeType::NUMBER), value(val) {}
};

// Booleano literal: true, false
struct BooleanNode : public ASTNode {
    bool value;
    
    BooleanNode(bool val) : ASTNode(NodeType::BOOLEAN), value(val) {}
};

// Identificador: nome de variável ou função
struct IdentifierNode : public ASTNode {
    std::string name;
    
    IdentifierNode(const std::string& n) : ASTNode(NodeType::IDENTIFIER), name(n) {}
};

// Operação binária: a + b, x > y
struct BinaryOpNode : public ASTNode {
    std::string op;  // +, -, *, /, ==, !=, <, >, <=, >=
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
    
    BinaryOpNode(const std::string& operation, 
                 std::unique_ptr<ASTNode> l, 
                 std::unique_ptr<ASTNode> r)
        : ASTNode(NodeType::BINARY_OP), op(operation), 
          left(std::move(l)), right(std::move(r)) {}
};

// Operação unária: -x, !condition
struct UnaryOpNode : public ASTNode {
    std::string op;  // -, !
    std::unique_ptr<ASTNode> operand;
    
    UnaryOpNode(const std::string& operation, std::unique_ptr<ASTNode> operand)
        : ASTNode(NodeType::UNARY_OP), op(operation), operand(std::move(operand)) {}
};

// Chamada de função: add(2, 3)
struct CallNode : public ASTNode {
    std::string function_name;
    std::vector<std::unique_ptr<ASTNode>> arguments;
    
    CallNode(const std::string& name) 
        : ASTNode(NodeType::CALL), function_name(name) {}
};

// ============================================================================
// STATEMENTS - Executam ações
// ============================================================================

// Declaração de variável: var x int = 10
struct VarDeclNode : public ASTNode {
    std::string name;
    std::string var_type;  // "int" ou "bool"
    std::unique_ptr<ASTNode> initializer;  // pode ser nullptr
    
    VarDeclNode(const std::string& n, const std::string& t, 
                std::unique_ptr<ASTNode> init = nullptr)
        : ASTNode(NodeType::VAR_DECL), name(n), var_type(t), 
          initializer(std::move(init)) {}
};

// Atribuição: x = 10
struct AssignmentNode : public ASTNode {
    std::string name;
    std::unique_ptr<ASTNode> value;
    
    AssignmentNode(const std::string& n, std::unique_ptr<ASTNode> val)
        : ASTNode(NodeType::ASSIGNMENT), name(n), value(std::move(val)) {}
};

// Print: print(x)
struct PrintNode : public ASTNode {
    std::unique_ptr<ASTNode> expression;
    
    PrintNode(std::unique_ptr<ASTNode> expr)
        : ASTNode(NodeType::PRINT), expression(std::move(expr)) {}
};

// Return: return x + 1
struct ReturnNode : public ASTNode {
    std::unique_ptr<ASTNode> value;  // pode ser nullptr para "return" vazio
    
    ReturnNode(std::unique_ptr<ASTNode> val = nullptr)
        : ASTNode(NodeType::RETURN), value(std::move(val)) {}
};

// Bloco: { ... }
struct BlockNode : public ASTNode {
    std::vector<std::unique_ptr<ASTNode>> statements;
    
    BlockNode() : ASTNode(NodeType::BLOCK) {}
};

// If: if x > 0 { ... } else { ... }
struct IfNode : public ASTNode {
    std::unique_ptr<ASTNode> condition;
    std::unique_ptr<ASTNode> then_block;
    std::unique_ptr<ASTNode> else_block;  // pode ser nullptr
    
    IfNode(std::unique_ptr<ASTNode> cond, 
           std::unique_ptr<ASTNode> then_b,
           std::unique_ptr<ASTNode> else_b = nullptr)
        : ASTNode(NodeType::IF), condition(std::move(cond)), 
          then_block(std::move(then_b)), else_block(std::move(else_b)) {}
};

// For: for x > 0 { ... }
struct ForNode : public ASTNode {
    std::unique_ptr<ASTNode> condition;
    std::unique_ptr<ASTNode> body;
    
    ForNode(std::unique_ptr<ASTNode> cond, std::unique_ptr<ASTNode> b)
        : ASTNode(NodeType::FOR), condition(std::move(cond)), body(std::move(b)) {}
};

// Statement de expressão: uma expressão usada como statement
struct ExprStmtNode : public ASTNode {
    std::unique_ptr<ASTNode> expression;
    
    ExprStmtNode(std::unique_ptr<ASTNode> expr)
        : ASTNode(NodeType::EXPR_STMT), expression(std::move(expr)) {}
};

// ============================================================================
// DEFINIÇÕES DE FUNÇÕES E PROGRAMA
// ============================================================================

// Parâmetro de função
struct Parameter {
    std::string name;
    std::string type;
    
    Parameter(const std::string& n, const std::string& t) : name(n), type(t) {}
};

// Definição de função: func add(a int, b int) int { ... }
struct FunctionNode : public ASTNode {
    std::string name;
    std::vector<Parameter> parameters;
    std::string return_type;  // "int", "bool", ou "" para void
    std::unique_ptr<ASTNode> body;
    
    FunctionNode(const std::string& n, const std::string& ret_type)
        : ASTNode(NodeType::FUNCTION), name(n), return_type(ret_type) {}
};

// Programa completo - raiz da AST
struct ProgramNode : public ASTNode {
    std::vector<std::unique_ptr<ASTNode>> statements;
    
    ProgramNode() : ASTNode(NodeType::PROGRAM) {}
};

#endif // AST_HPP
