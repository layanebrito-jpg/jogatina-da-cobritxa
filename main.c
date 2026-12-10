
// movimentacao, crescimento, pontuacao e geracao aleatoria da fruta especial

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char telaJogo[10][10];

char labirinto[10][10] =
{
    "##########",
    "#        #",
    "#        #",
    "#        #",
    "#        #",
    "#        #",
    "#        #",
    "#        #",
    "#        #",
    "##########"
};

typedef struct No
{
    int linha;
    int coluna;
    struct No *anterior;
    struct No *proximo;
} No;

No *inicio = NULL;
No *fim = NULL;

int linhaMaca;
int colunaMaca;

int linhaEspecial;
int colunaEspecial;
int especialAtiva = 0;
int contadorEspecial;

int pontos = 0;
int tamanhoCobra = 0;

int inserirInicio(int linha, int coluna)
{
    No *novo = malloc(sizeof(No));

    if (novo == NULL)
    {
        return 0;
    }

    novo->linha = linha;
    novo->coluna = coluna;
    novo->anterior = NULL;
    novo->proximo = inicio;

    if (inicio != NULL)
    {
        inicio->anterior = novo;
    }
    else
    {
        fim = novo;
    }

    inicio = novo;
    tamanhoCobra++;

    return 1;
}

void removerFim()
{
    if (fim == NULL)
    {
        return;
    }

    No *removido = fim;

    fim = fim->anterior;

    if (fim != NULL)
    {
        fim->proximo = NULL;
    }
    else
    {
        inicio = NULL;
    }

    free(removido);
    tamanhoCobra--;
}

int criarCobra()
{
    return inserirInicio(4, 3) &&
           inserirInicio(4, 4);
}

void liberarCobra()
{
    while (fim != NULL)
    {
        removerFim();
    }
}

void copiarLabirinto()
{
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            telaJogo[i][j] = labirinto[i][j];
        }
    }
}

void sortearMaca()
{
    do
    {
        linhaMaca = 1 + rand() % 8;
        colunaMaca = 1 + rand() % 8;
    }
    while (telaJogo[linhaMaca][colunaMaca] != ' ' ||
          (especialAtiva &&
           linhaMaca == linhaEspecial &&
           colunaMaca == colunaEspecial));
}

void desenharMaca()
{
    telaJogo[linhaMaca][colunaMaca] = '@';
}

void reiniciarContadorEspecial()
{
    contadorEspecial = 5 + rand() % 6;
}

void sortearEspecial()
{
    do
    {
        linhaEspecial = 1 + rand() % 8;
        colunaEspecial = 1 + rand() % 8;
    }
    while (telaJogo[linhaEspecial][colunaEspecial] != ' ');

    especialAtiva = 1;
    contadorEspecial = 10;
}

void desenharEspecial()
{
    if (especialAtiva)
    {
        telaJogo[linhaEspecial][colunaEspecial] = '$';
    }
}

void atualizarEspecial()
{
    contadorEspecial--;

    if (contadorEspecial > 0)
    {
        return;
    }

    if (especialAtiva)
    {
        especialAtiva = 0;
        reiniciarContadorEspecial();

        printf("\nIh, a frutinha especial sumiu!\n");
    }
    else
    {
        if (tamanhoCobra < 63)
        {
            sortearEspecial();

            printf("\nOpa, apareceu uma frutinha especial!\n");
        }
        else
        {
            reiniciarContadorEspecial();
        }
    }
}

void desenharCobra()
{
    No *atual = inicio;

    while (atual != NULL)
    {
        char simbolo = 'o';

        if (atual == inicio)
        {
            simbolo = 'O';
        }
        else if (atual == fim)
        {
            simbolo = 'x';
        }

        telaJogo[atual->linha][atual->coluna] = simbolo;

        atual = atual->proximo;
    }
}

int colidiuCorpo(int linha, int coluna)
{
    No *atual = inicio;

    while (atual != NULL)
    {
        if (atual->linha == linha &&
            atual->coluna == coluna)
        {
            return 1;
        }

        atual = atual->proximo;
    }

    return 0;
}

int moverCobra(char comando)
{
    int novaLinha = inicio->linha;
    int novaColuna = inicio->coluna;

    switch (comando)
    {
        case 'w':
            novaLinha--;
            break;

        case 's':
            novaLinha++;
            break;

        case 'a':
            novaColuna--;
            break;

        case 'd':
            novaColuna++;
            break;

        default:
            printf("Oxe, comando invalido!\n");
            return 5;
    }

    if (inicio->proximo != NULL &&
        novaLinha == inicio->proximo->linha &&
        novaColuna == inicio->proximo->coluna)
    {
        printf("Oxe, por ai nao pode!\n");
        return 5;
    }

    if (novaLinha <= 0 || novaLinha >= 9 ||
        novaColuna <= 0 || novaColuna >= 9)
    {
        printf("\nEita, tinha uma parede ali...\n");
        return 0;
    }

    if (colidiuCorpo(novaLinha, novaColuna))
    {
        printf("\nA cobritxa se enrolou todinha!\n");
        return 0;
    }

    int comeuMaca = novaLinha == linhaMaca &&
                    novaColuna == colunaMaca;

    int comeuEspecial = especialAtiva &&
                        novaLinha == linhaEspecial &&
                        novaColuna == colunaEspecial;

    if (!inserirInicio(novaLinha, novaColuna))
    {
        return -1;
    }

    if (comeuMaca)
    {
        pontos++;
        printf("\nNhac! A cobritxa cresceu!\n");
        return 2;
    }

    removerFim();

    if (comeuEspecial)
    {
        especialAtiva = 0;
        reiniciarContadorEspecial();

        printf("\nEita, comeu a frutinha especial!\n");

        return 4;
    }

    return 1;
}

void mostrarTela()
{
    printf("\n=== JOGATINA DA COBRITXA ===\n\n");

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%c", telaJogo[i][j]);
        }

        printf("\n");
    }

    printf("\nPontuacao: %d\n", pontos);
    printf("Tamanho da cobritxa: %d\n", tamanhoCobra);

    if (especialAtiva)
    {
        printf("Frutinha especial disponivel!\n");
        printf("Movimentos restantes: %d\n", contadorEspecial);
    }
}

void gameOver()
{
    printf("\n================================\n");
    printf("      OPA, FIM DA JOGATINA!\n");
    printf("================================\n\n");

    printf("Chega ca q vou te dizer o teu\n");
    printf("excelentissimo (ou nao) score:\n\n");

    printf("Pontuacao final: %d\n\n", pontos);

    printf("Muito obrigada por ter jogaado <3\n");
    printf("Espero que tenha se divertido!\n");
}

int main()
{
    char comando;
    int resultado = 1;

    srand(time(NULL));

    reiniciarContadorEspecial();

    if (!criarCobra())
    {
        liberarCobra();
        printf("Nao foi possivel criar a cobra.\n");
        return 1;
    }

    copiarLabirinto();
    desenharCobra();
    sortearMaca();
    desenharMaca();
    mostrarTela();

    while (1)
    {
        printf("\nDigite uma direcao (w, a, s, d) ou e para sair: ");

        if (scanf(" %c", &comando) != 1)
        {
            break;
        }

        if (comando == 'e')
        {
            break;
        }

        resultado = moverCobra(comando);

        if (resultado == 0 || resultado == -1)
        {
            break;
        }

        if (resultado == 5)
        {
            continue;
        }

        copiarLabirinto();
        desenharCobra();

        if (resultado == 2)
        {
            if (tamanhoCobra == 64)
            {
                mostrarTela();
                resultado = 3;
                break;
            }

            if (tamanhoCobra == 63 && especialAtiva)
            {
                especialAtiva = 0;
                reiniciarContadorEspecial();
            }

            sortearMaca();
        }

        desenharMaca();

        if (resultado != 4)
        {
            atualizarEspecial();
        }

        desenharEspecial();
        mostrarTela();
    }

    if (resultado == 0)
    {
        gameOver();
    }
    else if (resultado == -1)
    {
        printf("Nao foi possivel alocar memoria.\n");
    }
    else if (resultado == 3)
    {
        printf("\nARRASOU! A cobritxa dominou o tabuleiro!\n");
        printf("Pontuacao final: %d\n", pontos);
        printf("Muito obrigada por ter jogaado <3\n");
    }
    else
    {
        printf("\nXauzinhooo, volte sempre <3\n");
    }

    liberarCobra();

    return resultado == -1 ? 1 : 0;
}
