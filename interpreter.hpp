#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include "ast.hpp"
#include "environment.hpp"
#include <memory>
#include <unordered_map>

// ============================================================================
// INTERPRETER - Executa a AST
// Mantém estado global (funções, variáveis globais)
// Gerencia escopo de execução
// ============================================================================

class Interpreter {
private:
    // Ambiente de execução
    std::shared_ptr<Environment> global_env;
    std::shared_ptr<Environment> current_env;
    
    // Funções definidas
    std::unordered_map<std::string, FunctionNode*> functions;
    
    // Estado de retorno
    bool should_return;
    Value return_value;
    
    // Execução de statements
    void execute_statement(ASTNode* node);
    void execute_var_decl(VarDeclNode* node);
    void execute_assignment(AssignmentNode* node);
    void execute_print(PrintNode* node);
    void execute_return(ReturnNode* node);
    void execute_if(IfNode* node);
    void execute_for(ForNode* node);
    void execute_block(BlockNode* node);
    
    // Avaliação de expressões
    Value evaluate_expression(ASTNode* node);
    Value evaluate_number(NumberNode* node);
    Value evaluate_boolean(BooleanNode* node);
    Value evaluate_identifier(IdentifierNode* node);
    Value evaluate_binary_op(BinaryOpNode* node);
    Value evaluate_unary_op(UnaryOpNode* node);
    Value evaluate_call(CallNode* node);
    
public:
    Interpreter();
    void execute(ProgramNode* program);
};

#endif // INTERPRETER_HPP
