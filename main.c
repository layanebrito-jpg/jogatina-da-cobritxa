
// organizacao da copia do labirinto e da exibicao da tela em funcoes

#include <stdio.h>
#include <stdlib.h>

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
    copiarLabirinto();
    mostrarTela();

    return 0;
}
