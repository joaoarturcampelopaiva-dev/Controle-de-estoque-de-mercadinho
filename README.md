#include <stdio.h>
#include <stdlib.h>

#define PRODUTOS 5
#define MINIMO 10
#define MAXIMO 99999

int lerNumero(int minimo, int maximo) {
    int numero, resultado, c, valido;
    do {
        resultado = scanf("%6d", &numero);
        if (resultado == EOF) exit(0);
        valido = 1;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ' && c != '\t') valido = 0;
        }
        if (resultado != 1 || !valido) valido = 0;
        else if (numero < minimo || numero > maximo) valido = 0;
        if (!valido) printf("Valor invalido. Digite novamente: ");
    } while (!valido);
    return numero;
}
