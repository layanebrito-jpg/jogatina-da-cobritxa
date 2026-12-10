
// movimentacao da cobra, verificacao de colisao com as paredes e encerramento da jogatina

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

int linhaMaca;
int colunaMaca;

int linhaCobra = 4;
int colunaCobra = 4;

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
    while (telaJogo[linhaMaca][colunaMaca] != ' ');
}

void desenharMaca()
{
    telaJogo[linhaMaca][colunaMaca] = '@';
}

void desenharCobra()
{
    telaJogo[linhaCobra][colunaCobra] = 'O';
}

int moverCobra(char comando)
{
    int novaLinha = linhaCobra;
    int novaColuna = colunaCobra;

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
            return 1;
    }

    if (novaLinha <= 0 || novaLinha >= 9 ||
        novaColuna <= 0 || novaColuna >= 9)
    {
        return 0;
    }

    linhaCobra = novaLinha;
    colunaCobra = novaColuna;

    return 1;
}

void mostrarTela()
{
    printf("=== JOGATINA DA COBRITXA ===\n\n");

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%c", telaJogo[i][j]);
        }

        printf("\n");
    }
}

void gameOver()
{
    printf("\n================================\n");
    printf("      OPA, FIM DA JOGATINA!\n");
    printf("================================\n\n");

    printf("Eita, tinha uma parede ali...\n");
    printf("Muito obrigada por ter jogaado <3\n");
}

int main()
{
    char comando;
    int colidiu = 0;

    srand(time(NULL));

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

        if (moverCobra(comando) == 0)
        {
            colidiu = 1;
            break;
        }

        copiarLabirinto();
        desenharMaca();
        desenharCobra();
        mostrarTela();
    }

    if (colidiu == 1)
    {
        gameOver();
    }
    else
    {
        printf("\nXauzinhooo, volte sempre <3\n");
    }

    return 0;
}
