#include "interpreter.hpp"
#include <iostream>
#include <stdexcept>

// ============================================================================
// INTERPRETER - Executa a AST
// Percorre a árvore e executa os nós
// ============================================================================

Interpreter::Interpreter() {
    global_env = std::make_shared<Environment>();
    current_env = global_env;
    should_return = false;
}

// Executa o programa
void Interpreter::execute(ProgramNode* program) {
    // Primeiro, registrar todas as funções
    for (const auto& stmt : program->statements) {
        if (stmt->type == NodeType::FUNCTION) {
            auto func = static_cast<FunctionNode*>(stmt.get());
            functions[func->name] = func;
        }
    }
    
    // Depois, executar os statements globais
    for (const auto& stmt : program->statements) {
        if (stmt->type != NodeType::FUNCTION) {
            execute_statement(stmt.get());
        }
    }
}

// ============================================================================
// EXECUÇÃO DE STATEMENTS
// ============================================================================

void Interpreter::execute_statement(ASTNode* node) {
    if (should_return) {
        return; // já retornou, não executar mais nada
    }
    
    switch (node->type) {
        case NodeType::VAR_DECL:
            execute_var_decl(static_cast<VarDeclNode*>(node));
            break;
            
        case NodeType::ASSIGNMENT:
            execute_assignment(static_cast<AssignmentNode*>(node));
            break;
            
        case NodeType::PRINT:
            execute_print(static_cast<PrintNode*>(node));
            break;
            
        case NodeType::RETURN:
            execute_return(static_cast<ReturnNode*>(node));
            break;
            
        case NodeType::IF:
            execute_if(static_cast<IfNode*>(node));
            break;
            
        case NodeType::FOR:
            execute_for(static_cast<ForNode*>(node));
            break;
            
        case NodeType::BLOCK:
            execute_block(static_cast<BlockNode*>(node));
            break;
            
        case NodeType::EXPR_STMT:
            evaluate_expression(static_cast<ExprStmtNode*>(node)->expression.get());
            break;
            
        default:
            throw std::runtime_error("Unknown statement type");
    }
}

// Executa declaração de variável
void Interpreter::execute_var_decl(VarDeclNode* node) {
    Value value;
    
    if (node->initializer) {
        value = evaluate_expression(node->initializer.get());
    } else {
        // Valor padrão baseado no tipo
        if (node->var_type == "int") {
            value = Value(0);
        } else if (node->var_type == "bool") {
            value = Value(false);
        }
    }
    
    current_env->define(node->name, value);
}

// Executa atribuição
void Interpreter::execute_assignment(AssignmentNode* node) {
    Value value = evaluate_expression(node->value.get());
    current_env->assign(node->name, value);
}

// Executa print
void Interpreter::execute_print(PrintNode* node) {
    Value value = evaluate_expression(node->expression.get());
    std::cout << value.to_string() << std::endl;
}

// Executa return
void Interpreter::execute_return(ReturnNode* node) {
    if (node->value) {
        return_value = evaluate_expression(node->value.get());
    } else {
        return_value = Value();  // void
    }
    should_return = true;
}

// Executa if
void Interpreter::execute_if(IfNode* node) {
    Value condition = evaluate_expression(node->condition.get());
    
    if (condition.to_bool()) {
        execute_statement(node->then_block.get());
    } else if (node->else_block) {
        execute_statement(node->else_block.get());
    }
}

// Executa for
void Interpreter::execute_for(ForNode* node) {
    while (true) {
        Value condition = evaluate_expression(node->condition.get());
        
        if (!condition.to_bool()) {
            break;
        }
        
        execute_statement(node->body.get());
        
        if (should_return) {
            break;
        }
    }
}

// Executa bloco
void Interpreter::execute_block(BlockNode* node) {
    // Criar novo escopo
    auto previous = current_env;
    current_env = std::make_shared<Environment>(current_env);
    
    // Executar statements
    for (const auto& stmt : node->statements) {
        execute_statement(stmt.get());
        if (should_return) {
            break;
        }
    }
    
    // Restaurar escopo anterior
    current_env = previous;
}

// ============================================================================
// AVALIAÇÃO DE EXPRESSÕES
// ============================================================================

Value Interpreter::evaluate_expression(ASTNode* node) {
    switch (node->type) {
        case NodeType::NUMBER:
            return evaluate_number(static_cast<NumberNode*>(node));
            
        case NodeType::BOOLEAN:
            return evaluate_boolean(static_cast<BooleanNode*>(node));
            
        case NodeType::IDENTIFIER:
            return evaluate_identifier(static_cast<IdentifierNode*>(node));
            
        case NodeType::BINARY_OP:
            return evaluate_binary_op(static_cast<BinaryOpNode*>(node));
            
        case NodeType::UNARY_OP:
            return evaluate_unary_op(static_cast<UnaryOpNode*>(node));
            
        case NodeType::CALL:
            return evaluate_call(static_cast<CallNode*>(node));
            
        default:
            throw std::runtime_error("Unknown expression type");
    }
}

// Avalia número literal
Value Interpreter::evaluate_number(NumberNode* node) {
    return Value(node->value);
}

// Avalia booleano literal
Value Interpreter::evaluate_boolean(BooleanNode* node) {
    return Value(node->value);
}

// Avalia identificador
Value Interpreter::evaluate_identifier(IdentifierNode* node) {
    return current_env->get(node->name);
}

// Avalia operação binária
Value Interpreter::evaluate_binary_op(BinaryOpNode* node) {
    Value left = evaluate_expression(node->left.get());
    Value right = evaluate_expression(node->right.get());
    
    // Operadores aritméticos
    if (node->op == "+") {
        return Value(left.int_value + right.int_value);
    }
    if (node->op == "-") {
        return Value(left.int_value - right.int_value);
    }
    if (node->op == "*") {
        return Value(left.int_value * right.int_value);
    }
    if (node->op == "/") {
        if (right.int_value == 0) {
            throw std::runtime_error("Division by zero");
        }
        return Value(left.int_value / right.int_value);
    }
    
    // Operadores de comparação
    if (node->op == "==") {
        if (left.type == ValueType::INT && right.type == ValueType::INT) {
            return Value(left.int_value == right.int_value);
        } else if (left.type == ValueType::BOOL && right.type == ValueType::BOOL) {
            return Value(left.bool_value == right.bool_value);
        }
    }
    if (node->op == "!=") {
        if (left.type == ValueType::INT && right.type == ValueType::INT) {
            return Value(left.int_value != right.int_value);
        } else if (left.type == ValueType::BOOL && right.type == ValueType::BOOL) {
            return Value(left.bool_value != right.bool_value);
        }
    }
    if (node->op == "<") {
        return Value(left.int_value < right.int_value);
    }
    if (node->op == ">") {
        return Value(left.int_value > right.int_value);
    }
    if (node->op == "<=") {
        return Value(left.int_value <= right.int_value);
    }
    if (node->op == ">=") {
        return Value(left.int_value >= right.int_value);
    }
    
    throw std::runtime_error("Unknown binary operator: " + node->op);
}

// Avalia operação unária
Value Interpreter::evaluate_unary_op(UnaryOpNode* node) {
    Value operand = evaluate_expression(node->operand.get());
    
    if (node->op == "-") {
        return Value(-operand.int_value);
    }
    if (node->op == "!") {
        return Value(!operand.to_bool());
    }
    
    throw std::runtime_error("Unknown unary operator: " + node->op);
}

// Avalia chamada de função
Value Interpreter::evaluate_call(CallNode* node) {
    // Procurar a função
    auto it = functions.find(node->function_name);
    if (it == functions.end()) {
        throw std::runtime_error("Undefined function: " + node->function_name);
    }
    
    FunctionNode* func = it->second;
    
    // Verificar número de argumentos
    if (node->arguments.size() != func->parameters.size()) {
        throw std::runtime_error("Wrong number of arguments for function " + 
                                 node->function_name);
    }
    
    // Avaliar argumentos
    std::vector<Value> arg_values;
    for (const auto& arg : node->arguments) {
        arg_values.push_back(evaluate_expression(arg.get()));
    }
    
    // Criar novo escopo para a função
    auto previous = current_env;
    current_env = std::make_shared<Environment>(global_env);
    
    // Definir parâmetros no novo escopo
    for (size_t i = 0; i < func->parameters.size(); i++) {
        current_env->define(func->parameters[i].name, arg_values[i]);
    }
    
    // Executar corpo da função
    bool prev_should_return = should_return;
    should_return = false;
    Value prev_return_value = return_value;
    
    execute_statement(func->body.get());
    
    Value result = return_value;
    
    // Restaurar estado
    should_return = prev_should_return;
    return_value = prev_return_value;
    current_env = previous;
    
    return result;
}
