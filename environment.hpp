#ifndef ENVIRONMENT_HPP
#define ENVIRONMENT_HPP

#include <string>
#include <unordered_map>
#include <memory>
#include <stdexcept>

// ============================================================================
// VALUE - Representa valores em tempo de execução
// ============================================================================

enum class ValueType {
    INT,
    BOOL,
    VOID
};

struct Value {
    ValueType type;
    int int_value;
    bool bool_value;
    
    // Construtores
    Value() : type(ValueType::VOID), int_value(0), bool_value(false) {}
    
    Value(int val) : type(ValueType::INT), int_value(val), bool_value(false) {}
    
    Value(bool val) : type(ValueType::BOOL), int_value(0), bool_value(val) {}
    
    // Conversão para bool (para condicionais)
    bool to_bool() const {
        if (type == ValueType::BOOL) {
            return bool_value;
        } else if (type == ValueType::INT) {
            return int_value != 0;
        }
        return false;
    }
    
    // Conversão para string (para print)
    std::string to_string() const {
        if (type == ValueType::INT) {
            return std::to_string(int_value);
        } else if (type == ValueType::BOOL) {
            return bool_value ? "true" : "false";
        }
        return "void";
    }
};

// ============================================================================
// ENVIRONMENT - Tabela de símbolos para variáveis
// Suporta escopo aninhado (global + local de função)
// ============================================================================

class Environment {
private:
    std::unordered_map<std::string, Value> variables;
    std::shared_ptr<Environment> parent;  // escopo pai (nullptr para global)
    
public:
    // Construtor para escopo global
    Environment() : parent(nullptr) {}
    
    // Construtor para escopo local (com pai)
    Environment(std::shared_ptr<Environment> p) : parent(p) {}
    
    // Define uma variável no escopo atual
    void define(const std::string& name, const Value& value) {
        variables[name] = value;
    }
    
    // Obtém o valor de uma variável
    Value get(const std::string& name) const {
        // Procurar no escopo atual
        auto it = variables.find(name);
        if (it != variables.end()) {
            return it->second;
        }
        
        // Se não encontrou, procurar no escopo pai
        if (parent != nullptr) {
            return parent->get(name);
        }
        
        // Variável não encontrada
        throw std::runtime_error("Undefined variable: " + name);
    }
    
    // Atribui um valor a uma variável existente
    void assign(const std::string& name, const Value& value) {
        // Procurar no escopo atual
        auto it = variables.find(name);
        if (it != variables.end()) {
            it->second = value;
            return;
        }
        
        // Se não encontrou, procurar no escopo pai
        if (parent != nullptr) {
            parent->assign(name, value);
            return;
        }
        
        // Variável não encontrada
        throw std::runtime_error("Undefined variable: " + name);
    }
    
    // Verifica se uma variável existe
    bool exists(const std::string& name) const {
        if (variables.find(name) != variables.end()) {
            return true;
        }
        if (parent != nullptr) {
            return parent->exists(name);
        }
        return false;
    }
};

#endif // ENVIRONMENT_HPP
