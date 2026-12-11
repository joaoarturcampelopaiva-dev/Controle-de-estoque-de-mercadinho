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
void mostrarProduto(int codigo) {
    switch (codigo) {
        case 1: printf("Arroz"); break;
        case 2: printf("Feijao"); break;
        case 3: printf("Macarrao"); break;
        case 4: printf("Leite"); break;
        case 5: printf("Oleo"); break;
    }
}
int adicionar(int saldo, int quantidade) {
    if (saldo + quantidade <= MAXIMO) {
        printf("Entrada registrada!\n");
        return saldo + quantidade;
    } else {
        printf("Limite excedido!\n");
        return saldo;
    }
}
int vender(int saldo, int quantidade) {
    if (quantidade <= saldo) {
        printf("Venda registrada!\n");
        return saldo - quantidade;
    } else {
        printf("Estoque insuficiente!\n");
        return saldo;
    }
}
void classificar(int saldo) {
    if (saldo == 0) printf("SEM ESTOQUE");
    else if (saldo < MINIMO) printf("ESTOQUE BAIXO");
    else printf("ESTOQUE NORMAL");
}
float calcularPercentual(int reposicao, int tipos) {
    return (float) reposicao / tipos * 100;
}
int main(void) {
    int estoque[PRODUTOS];
    int i, opcao, codigo, quantidade, total, reposicao;
    float porcentagem;
    char resposta;
    printf("===== ESTOQUE INICIAL =====\n");
    for (i = 0; i < PRODUTOS; i++) {
        mostrarProduto(i + 1);
        printf(": ");
        estoque[i] = lerNumero(0, MAXIMO);
    }
do {
        printf("\n===== MERCADINHO =====\n");
        printf("1 - Consultar estoque\n");
        printf("2 - Entrada de mercadorias\n");
        printf("3 - Registrar venda\n");
        printf("4 - Relatorio de estoque\n");
        printf("0 - Encerrar programa\n");
        printf("Opcao: ");
        opcao = lerNumero(0, 4);
        switch (opcao) {
            case 1:
                for (i = 0; i < PRODUTOS; i++) {
                    printf("%d - ", i + 1);
                    mostrarProduto(i + 1);
                    printf(": %d unidades\n", estoque[i]);
                }
                break;
            case 2:
                printf("Codigo do produto (1 a 5): ");
                codigo = lerNumero(1, PRODUTOS);
                printf("Quantidade de entrada: ");
                quantidade = lerNumero(1, MAXIMO);
                estoque[codigo - 1] = adicionar(estoque[codigo - 1], quantidade);
                break;
            case 3:
                printf("Codigo do produto (1 a 5): ");
                codigo = lerNumero(1, PRODUTOS);
                printf("Quantidade vendida: ");
                quantidade = lerNumero(1, MAXIMO);
                do {
                    int c, valido = 1;
                    printf("Confirmar venda (S/N)? ");
                    if (scanf(" %c", &resposta) != 1) return 0;
                    while ((c = getchar()) != '\n' && c != EOF) {
                        if (c != ' ' && c != '\t') valido = 0;
                    }
                    if (!valido) resposta = '?';
                } while (resposta != 'S' && resposta != 's' &&
                         resposta != 'N' && resposta != 'n');
                if (resposta == 'S' || resposta == 's') {
                    estoque[codigo - 1] = vender(estoque[codigo - 1], quantidade);
                } else printf("Venda cancelada!\n");
                break;
            case 4:
                total = 0;
                reposicao = 0;
                printf("\n===== RELATORIO =====\n");
                for (i = 0; i < PRODUTOS; i++) {
                    mostrarProduto(i + 1);
                    printf(": %d - ", estoque[i]);
                    classificar(estoque[i]);
                    printf("\n");
                    total += estoque[i];
                    if (estoque[i] < MINIMO) reposicao++;
                }
                porcentagem = calcularPercentual(reposicao, PRODUTOS);
                printf("Total: %d unidades\n", total);
                printf("Produtos para reposicao: %d\n", reposicao);
                printf("Percentual de reposicao: %.2f%%\n", porcentagem);
                break;
            case 0:
                printf("Programa encerrado!\n");
                break;
        }
    } while (opcao != 0);
    return 0;
}
