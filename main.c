
// criacao da cobra com lista duplamente encadeada, movimentacao e controle da memoria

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
}

int criarCobra()
{
    return inserirInicio(4, 2) &&
           inserirInicio(4, 3) &&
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
    while (telaJogo[linhaMaca][colunaMaca] != ' ');
}

void desenharMaca()
{
    telaJogo[linhaMaca][colunaMaca] = '@';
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
            return 1;
    }

    if (inicio->proximo != NULL &&
        novaLinha == inicio->proximo->linha &&
        novaColuna == inicio->proximo->coluna)
    {
        printf("Oxe, por ai nao pode!\n");
        return 1;
    }

    if (novaLinha <= 0 || novaLinha >= 9 ||
        novaColuna <= 0 || novaColuna >= 9)
    {
        return 0;
    }

    if (!inserirInicio(novaLinha, novaColuna))
    {
        return -1;
    }

    removerFim();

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
    int resultado = 1;

    srand(time(NULL));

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

        if (resultado != 1)
        {
            break;
        }

        copiarLabirinto();
        desenharMaca();
        desenharCobra();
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
    else
    {
        printf("\nXauzinhooo, volte sempre <3\n");
    }

    liberarCobra();

    return resultado == -1 ? 1 : 0;
}
