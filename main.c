//aq eu criei a matriz pro labirinto originaal
//copiei a matriz pro telajogo
//mostrei cada caractere da matriz na tela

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

int main()
{
    
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            telaJogo[i][j] = labirinto[i][j];
        }
    }

    
    printf("=== JOGATINA DA COBRITXA ===\n\n");

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%c", telaJogo[i][j]);
        }
        printf("\n");
    }

    printf("\nPontuacao: 0\n");
    printf("Recorde: 0\n");

    return 0;
}