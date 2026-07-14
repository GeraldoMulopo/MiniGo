// Exemplo 4: Funções

// Função que soma dois números
func add(a int, b int) int {
    return a + b
}

// Função que multiplica
func multiply(x int, y int) int {
    return x * y
}

// Função sem retorno (apenas imprime)
func printNumber(n int) {
    print(n)
}

// Testando as funções
var resultado1 int = add(10, 20)
print(resultado1)

var resultado2 int = multiply(5, 6)
print(resultado2)

printNumber(100)

// Função que usa outra função
func calcular(a int, b int) int {
    var soma int = add(a, b)
    var produto int = multiply(a, b)
    return soma + produto
}

var resultado3 int = calcular(3, 4)
print(resultado3)

// Função com lógica condicional
func max(a int, b int) int {
    if a > b {
        return a
    } else {
        return b
    }
}

var maior int = max(15, 8)
print(maior)
