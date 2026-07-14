# MiniGo - Interpretador de Go em C++

Interpretador educacional de um subconjunto da linguagem Go, implementado inteiramente em C++.

## 📋 Descrição

Este é um projeto educacional que implementa um interpretador funcional para um subconjunto simplificado da linguagem Go. O foco é em clareza, simplicidade e aprendizagem, não em performance ou compatibilidade total com Go.

## 🎯 Objetivo

Construir um interpretador capaz de:
- Ler código estilo Go
- Gerar uma Árvore de Sintaxe Abstrata (AST)
- Executar o programa interpretando a AST

## ✨ Funcionalidades Suportadas

### Tipos de Dados
- `int` - Números inteiros
- `bool` - Valores booleanos (true/false)

### Declaração de Variáveis
```go
var x int = 10          // Declaração com tipo e inicialização
var y bool              // Declaração sem inicialização (valor padrão)
z := 5                  // Declaração curta com inferência de tipo
```

### Operadores

**Aritméticos:**
- `+` adição
- `-` subtração
- `*` multiplicação
- `/` divisão

**Comparação:**
- `==` igual
- `!=` diferente
- `<` menor que
- `>` maior que
- `<=` menor ou igual
- `>=` maior ou igual

**Lógicos:**
- `!` negação

### Print
```go
print(x)          // Imprime valor de variável
print(10 + 5)     // Imprime resultado de expressão
```

### Condicionais
```go
if x > 0 {
    print(x)
} else {
    print(0)
}
```

### Loops
```go
for x > 0 {
    print(x)
    x = x - 1
}
```

### Funções
```go
func add(a int, b int) int {
    return a + b
}

var resultado int = add(2, 3)
print(resultado)
```

## 🚫 Não Implementado

- packages / imports
- goroutines / channels
- interfaces / structs
- pointers / métodos
- arrays / slices / maps
- strings (apenas int e bool)
- exceções / defer / panic
- reflection
- bibliotecas padrão Go

## 📁 Estrutura do Projeto

```
minigo/
├── ast.hpp              # Definição da AST (Árvore de Sintaxe Abstrata)
├── lexer.hpp           # Interface do analisador léxico
├── lexer.cpp           # Implementação do lexer (tokenização)
├── parser.hpp          # Interface do analisador sintático
├── parser.cpp          # Implementação do parser (construção da AST)
├── environment.hpp     # Gerenciamento de escopo e variáveis
├── interpreter.hpp     # Interface do interpretador
├── interpreter.cpp     # Implementação do interpretador (execução)
├── main.cpp            # Ponto de entrada do programa
├── Makefile            # Script de compilação
└── examples/           # Programas de exemplo
    ├── 01_variables.go
    ├── 02_conditionals.go
    ├── 03_loops.go
    ├── 04_functions.go
    ├── 05_factorial.go
    └── 06_fibonacci.go
```

## 🔧 Compilação

### Requisitos
- g++ com suporte a C++17 ou superior
- make

### Compilar
```bash
make
```

Isso gera o executável `minigo`.

### Limpar arquivos compilados
```bash
make clean
```

### Recompilar do zero
```bash
make rebuild
```

## 🚀 Uso

### Executar um programa
```bash
./minigo programa.go
```

### Exemplos incluídos
```bash
./minigo examples/01_variables.go      # Variáveis e operações básicas
./minigo examples/02_conditionals.go   # Condicionais if-else
./minigo examples/03_loops.go          # Loops for
./minigo examples/04_functions.go      # Funções
./minigo examples/05_factorial.go      # Programa completo (fatorial)
./minigo examples/06_fibonacci.go      # Fibonacci
```

## 📚 Arquitetura

### 1. Lexer (Análise Léxica)
- **Arquivo:** `lexer.cpp`
- **Função:** Converte o código fonte em tokens
- **Processo:**
  - Lê caractere por caractere
  - Identifica palavras-chave, identificadores, números, operadores
  - Pula comentários e espaços em branco
  - Gera lista de tokens

### 2. Parser (Análise Sintática)
- **Arquivo:** `parser.cpp`
- **Função:** Constrói a AST a partir dos tokens
- **Método:** Análise recursiva descendente
- **Processo:**
  - Consome tokens seguindo a gramática
  - Cria nós da AST
  - Valida sintaxe
  - Gera árvore hierárquica

### 3. AST (Árvore de Sintaxe Abstrata)
- **Arquivo:** `ast.hpp`
- **Função:** Representa a estrutura do programa
- **Tipos de nós:**
  - Expressões (números, operadores, chamadas)
  - Statements (declarações, atribuições, controle de fluxo)
  - Funções e programa

### 4. Environment (Gerenciamento de Escopo)
- **Arquivo:** `environment.hpp`
- **Função:** Gerencia variáveis e escopo
- **Características:**
  - Escopo global e local
  - Tabela de símbolos
  - Resolução de nomes

### 5. Interpreter (Interpretação)
- **Arquivo:** `interpreter.cpp`
- **Função:** Executa a AST
- **Processo:**
  - Percorre a árvore
  - Avalia expressões
  - Executa statements
  - Gerencia chamadas de função

## 🎓 Exemplo de Fluxo de Execução

Para o código:
```go
var x int = 5
print(x + 3)
```

**1. Lexer produz tokens:**
```
VAR, IDENTIFIER(x), INT_TYPE, ASSIGN, NUMBER(5)
PRINT, LPAREN, IDENTIFIER(x), PLUS, NUMBER(3), RPAREN
```

**2. Parser constrói AST:**
```
Program
├── VarDecl(x, int, Number(5))
└── Print(BinaryOp(+, Identifier(x), Number(3)))
```

**3. Interpreter executa:**
- Define variável x = 5
- Avalia x + 3 = 8
- Imprime 8

## 💡 Exemplo Completo

```go
// Calcula fatorial de 5
func fatorial(n int) int {
    var resultado int = 1
    var i int = 1
    
    for i <= n {
        resultado = resultado * i
        i = i + 1
    }
    
    return resultado
}

var f5 int = fatorial(5)
print(f5)  // Output: 120
```

## 🐛 Tratamento de Erros

O interpretador detecta e reporta:
- Erros léxicos (caracteres inválidos)
- Erros sintáticos (sintaxe incorreta)
- Erros de execução (divisão por zero, variável não definida)
- Erros de tipo (operações inválidas)

## 📖 Palavras Reservadas

- `var` - declaração de variável
- `func` - declaração de função
- `return` - retorno de função
- `if` - condicional
- `else` - alternativa condicional
- `for` - loop
- `true` - booleano verdadeiro
- `false` - booleano falso
- `print` - impressão
- `int` - tipo inteiro
- `bool` - tipo booleano

## 🔍 Detalhes de Implementação

### Precedência de Operadores
1. Primário (literais, identificadores, parênteses)
2. Unário (-, !)
3. Multiplicativo (*, /)
4. Aditivo (+, -)
5. Comparação (==, !=, <, >, <=, >=)

### Escopo
- Escopo global para funções e variáveis globais
- Escopo local criado para cada chamada de função
- Escopo local criado para cada bloco

### Limitações Conhecidas
- Não suporta recursão profunda (pode causar stack overflow)
- Apenas tipos int e bool
- Sem strings ou arrays
- Sem tratamento de exceções
- Sem otimizações de performance

## 🎯 Propósito Educacional

Este projeto é ideal para:
- Aprender sobre interpretadores e compiladores
- Entender análise léxica e sintática
- Estudar AST e árvores de sintaxe
- Praticar C++ moderno (C++17)
- Compreender escopo e ambientes de execução

## 📝 Licença

Projeto educacional de código aberto.

## 👨‍💻 Autor

Geraldo da Silva Mulopo. Estudante do curso de Informática.
Desenvolvido como projeto educacional para ensino de interpretadores.

---

**MiniGo** - Um interpretador simples para aprender sobre linguagens de programação! 🚀
