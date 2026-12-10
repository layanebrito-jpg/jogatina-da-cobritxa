
// copia e exibicao do labirinto com uma maca em posicao aleatoria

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
    linhaMaca = 1 + rand() % 8;
    colunaMaca = 1 + rand() % 8;
}

void desenharMaca()
{
    telaJogo[linhaMaca][colunaMaca] = '@';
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

int main()
{
    srand(time(NULL));

    copiarLabirinto();
    sortearMaca();
    desenharMaca();
    mostrarTela();

    return 0;
}
