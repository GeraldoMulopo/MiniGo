// Exemplo 5: Programa completo - Fatorial

// Função que calcula fatorial de forma iterativa
func fatorial(n int) int {
    var resultado int = 1
    var i int = 1
    
    for i <= n {
        resultado = resultado * i
        i = i + 1
    }
    
    return resultado
}

// Calcular fatoriais
print(fatorial(5))
print(fatorial(6))
print(fatorial(7))

// Função que verifica se número é par
func isPar(n int) bool {
    var resto int = n / 2
    resto = resto * 2
    return resto == n
}

// Testar função booleana
if isPar(10) {
    print(1)
} else {
    print(0)
}

if isPar(7) {
    print(0)
} else {
    print(1)
}
