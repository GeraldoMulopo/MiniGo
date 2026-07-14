// Exemplo 6: Fibonacci
// Calcula a sequência de Fibonacci até ao 10º termo

func fibonacci(n int) int {
    if n <= 1 {
        return n
    }
    var a int = 0
    var b int = 1
    var i int = 2
    for i <= n {
        var temp int = a + b
        a = b
        b = temp
        i = i + 1
    }
    return b
}

var i int = 0
for i <= 10 {
    print(fibonacci(i))
    i = i + 1
}
