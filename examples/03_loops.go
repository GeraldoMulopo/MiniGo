// Exemplo 3: Loops for

// Contagem regressiva
var contador int = 5

for contador > 0 {
    print(contador)
    contador = contador - 1
}

print(0)

// Soma de números
var i int = 1
var soma int = 0

for i <= 10 {
    soma = soma + i
    i = i + 1
}

print(soma)

// Tabuada do 5
var num int = 1
for num <= 5 {
    var resultado int = 5 * num
    print(resultado)
    num = num + 1
}
