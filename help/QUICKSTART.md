# Guia Rápido - MiniGo Interpreter

## Compilação Rápida

```bash
make           # Compila o projeto
make clean     # Remove arquivos compilados
make rebuild   # Recompila do zero
```

## Executar Programa

```bash
./minigo seu_programa.go
```

## Sintaxe Básica

### 1. Declaração de Variáveis

```go
// Com tipo explícito
var x int = 10
var ativo bool = true

// Declaração curta (tipo inferido)
y := 20
```

### 2. Operações Aritméticas

```go
var a int = 10
var b int = 5

var soma int = a + b           // 15
var diferenca int = a - b      // 5
var produto int = a * b        // 50
var divisao int = a / b        // 2
```

### 3. Comparações

```go
var x int = 10
var y int = 20

if x < y {        // menor que
    print(1)
}

if x == y {       // igual
    print(0)
} else {
    print(1)
}

if x != y {       // diferente
    print(1)
}

if x >= 5 {       // maior ou igual
    print(1)
}
```

### 4. Condicionais

```go
if condicao {
    // código
} else {
    // código alternativo
}

// If aninhado
if x > 0 {
    if x < 10 {
        print(x)
    }
}
```

### 5. Loops

```go
// Loop while (não há while explícito, usa for)
var i int = 0
for i < 10 {
    print(i)
    i = i + 1
}

// Contagem regressiva
var contador int = 5
for contador > 0 {
    print(contador)
    contador = contador - 1
}
```

### 6. Funções

```go
// Função com retorno
func soma(a int, b int) int {
    return a + b
}

// Função sem retorno
func imprime(n int) {
    print(n)
}

// Chamando funções
var resultado int = soma(5, 3)
print(resultado)

imprime(100)
```

### 7. Print

```go
print(42)              // Imprime número
print(variavel)        // Imprime valor de variável
print(5 + 3)          // Imprime resultado de expressão
print(true)           // Imprime booleano
```

## Exemplos Completos

### Exemplo 1: Fatorial

```go
func fatorial(n int) int {
    var resultado int = 1
    var i int = 1
    
    for i <= n {
        resultado = resultado * i
        i = i + 1
    }
    
    return resultado
}

print(fatorial(5))    // 120
print(fatorial(6))    // 720
```

### Exemplo 2: Número Par

```go
func ehPar(n int) bool {
    var resto int = n / 2
    resto = resto * 2
    return resto == n
}

if ehPar(10) {
    print(1)    // é par
} else {
    print(0)
}
```

### Exemplo 3: Máximo de Dois Números

```go
func max(a int, b int) int {
    if a > b {
        return a
    } else {
        return b
    }
}

var maior int = max(15, 8)
print(maior)    // 15
```

### Exemplo 4: Soma de 1 a N

```go
func somaAteN(n int) int {
    var soma int = 0
    var i int = 1
    
    for i <= n {
        soma = soma + i
        i = i + 1
    }
    
    return soma
}

print(somaAteN(10))    // 55
```

## Tipos de Dados

### int
- Números inteiros
- Valor padrão: 0

### bool
- Valores booleanos: `true` ou `false`
- Valor padrão: false

## Operadores

### Aritméticos
- `+` adição
- `-` subtração
- `*` multiplicação
- `/` divisão inteira

### Comparação
- `==` igual
- `!=` diferente
- `<` menor
- `>` maior
- `<=` menor ou igual
- `>=` maior ou igual

### Lógicos
- `!` negação (NOT)

## Palavras Reservadas

```
var      - declaração de variável
func     - declaração de função
return   - retorno de função
if       - condicional
else     - alternativa
for      - loop
print    - impressão
int      - tipo inteiro
bool     - tipo booleano
true     - verdadeiro
false    - falso
```

## Regras Importantes

1. **Comentários**: Use `//` para comentários de linha
2. **Blocos**: Use `{}` para delimitar blocos de código
3. **Ponto e vírgula**: Não é necessário em MiniGo
4. **Escopo**: Variáveis têm escopo local em funções e blocos
5. **Inferência de tipo**: `:=` infere tipo como `int` automaticamente

## Erros Comuns

### ❌ Erro: Variável não definida
```go
print(x)  // x não foi declarada
```

**Solução:**
```go
var x int = 10
print(x)
```

### ❌ Erro: Divisão por zero
```go
var resultado int = 10 / 0
```

**Solução:** Verificar antes de dividir
```go
if divisor != 0 {
    var resultado int = 10 / divisor
    print(resultado)
}
```

### ❌ Erro: Número errado de argumentos
```go
func soma(a int, b int) int {
    return a + b
}

var x int = soma(5)  // Falta um argumento
```

**Solução:**
```go
var x int = soma(5, 3)  // Correto
```

## Limitações

- ❌ Sem strings
- ❌ Sem arrays ou slices
- ❌ Sem structs
- ❌ Sem ponteiros
- ❌ Sem goroutines
- ❌ Sem packages/imports
- ✅ Apenas `int` e `bool`

## Dicas

1. **Use nomes descritivos** para variáveis e funções
2. **Comente seu código** para facilitar entendimento
3. **Teste incrementalmente** - adicione funcionalidades aos poucos
4. **Use print para debug** - imprima valores para entender o fluxo

## Executar Exemplos Incluídos

```bash
./minigo examples/01_variables.go      # Variáveis básicas
./minigo examples/02_conditionals.go   # If-else
./minigo examples/03_loops.go          # Loops
./minigo examples/04_functions.go      # Funções
./minigo examples/05_factorial.go      # Fatorial
./minigo examples/06_fibonacci.go      # Fibonacci
```

---

**MiniGo** - Interpretador educacional de Go em C++
Aprenda sobre compiladores de forma prática! 🚀
