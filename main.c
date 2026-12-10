
// jogo da cobra com duas cabecas, frutas, pontuacao e telas personalizadas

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

int cabecaNoInicio = 1;
int linhaMaca, colunaMaca;
int linhaEspecial, colunaEspecial;
int especialAtiva = 0;
int contadorEspecial;
int pontos = 0;
int tamanhoCobra = 0;

const char *mensagem = "Booooa sorte <3";
const char *mensagemEspecial = "";

void limparTela()
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

No *obterCabeca()
{
    if (cabecaNoInicio)
        return inicio;

    return fim;
}

int inserirCabeca(int linha, int coluna)
{
    No *novo = malloc(sizeof(No));

    if (novo == NULL)
        return 0;

    novo->linha = linha;
    novo->coluna = coluna;
    novo->anterior = NULL;
    novo->proximo = NULL;

    if (inicio == NULL)
    {
        inicio = novo;
        fim = novo;
    }
    else if (cabecaNoInicio)
    {
        novo->proximo = inicio;
        inicio->anterior = novo;
        inicio = novo;
    }
    else
    {
        novo->anterior = fim;
        fim->proximo = novo;
        fim = novo;
    }

    tamanhoCobra++;
    return 1;
}

void removerCauda()
{
    if (inicio == NULL)
        return;

    No *removido;

    if (cabecaNoInicio)
    {
        removido = fim;
        fim = fim->anterior;

        if (fim != NULL)
            fim->proximo = NULL;
        else
            inicio = NULL;
    }
    else
    {
        removido = inicio;
        inicio = inicio->proximo;

        if (inicio != NULL)
            inicio->anterior = NULL;
        else
            fim = NULL;
    }

    free(removido);
    tamanhoCobra--;
}

int criarCobra()
{
    cabecaNoInicio = 1;

    return inserirCabeca(4, 3) &&
           inserirCabeca(4, 4);
}

void liberarCobra()
{
    while (inicio != NULL)
        removerCauda();
}

void copiarLabirinto()
{
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            telaJogo[i][j] = labirinto[i][j];
}

void sortearMaca()
{
    do
    {
        linhaMaca = 1 + rand() % 8;
        colunaMaca = 1 + rand() % 8;
    }
    while (telaJogo[linhaMaca][colunaMaca] != ' ' ||
           (especialAtiva && linhaMaca == linhaEspecial &&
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
        telaJogo[linhaEspecial][colunaEspecial] = '$';
}

void atualizarEspecial()
{
    contadorEspecial--;

    if (contadorEspecial > 0)
        return;

    if (especialAtiva)
    {
        especialAtiva = 0;
        reiniciarContadorEspecial();
        mensagemEspecial = "Ih, a frutinha especial sumiu!";
    }
    else if (tamanhoCobra < 63)
    {
        sortearEspecial();
        mensagemEspecial = "Opa, apareceu uma frutinha especial!";
    }
    else
        reiniciarContadorEspecial();
}

void desenharCobra()
{
    No *atual = inicio;
    No *cabeca = obterCabeca();

    while (atual != NULL)
    {
        char simbolo = 'o';

        if (atual == cabeca)
            simbolo = 'O';
        else if (atual == inicio || atual == fim)
            simbolo = 'x';

        telaJogo[atual->linha][atual->coluna] = simbolo;
        atual = atual->proximo;
    }
}

int colidiuCorpo(int linha, int coluna)
{
    No *atual = inicio;

    while (atual != NULL)
    {
        if (atual->linha == linha && atual->coluna == coluna)
            return 1;

        atual = atual->proximo;
    }

    return 0;
}

int moverCobra(char comando)
{
    No *cabeca = obterCabeca();
    No *vizinho;

    if (cabecaNoInicio)
        vizinho = cabeca->proximo;
    else
        vizinho = cabeca->anterior;

    int novaLinha = cabeca->linha;
    int novaColuna = cabeca->coluna;

    switch (comando)
    {
        case 'w': novaLinha--; break;
        case 's': novaLinha++; break;
        case 'a': novaColuna--; break;
        case 'd': novaColuna++; break;

        default:
            mensagem = "Oxe, comando invalido!";
            return 5;
    }

    if (vizinho != NULL && novaLinha == vizinho->linha &&
        novaColuna == vizinho->coluna)
    {
        mensagem = "Oxe, por ai nao pode!";
        return 5;
    }

    if (novaLinha <= 0 || novaLinha >= 9 ||
        novaColuna <= 0 || novaColuna >= 9)
    {
        mensagem = "Eita, tinha uma parede ali...";
        return 0;
    }

    if (colidiuCorpo(novaLinha, novaColuna))
    {
        mensagem = "A cobritxa se enrolou todinha!";
        return 0;
    }

    int comeuMaca = novaLinha == linhaMaca &&
                    novaColuna == colunaMaca;

    int comeuEspecial = especialAtiva &&
                        novaLinha == linhaEspecial &&
                        novaColuna == colunaEspecial;

    if (!inserirCabeca(novaLinha, novaColuna))
        return -1;

    if (comeuMaca)
    {
        pontos++;
        mensagem = "Nhac! A cobritxa cresceu!";
        return 2;
    }

    removerCauda();

    if (comeuEspecial)
    {
        especialAtiva = 0;
        reiniciarContadorEspecial();
        cabecaNoInicio = !cabecaNoInicio;
        mensagem = "Eita, a cobritxa trocou de cabeca!";
        return 4;
    }

    return 1;
}

void mostrarTela()
{
    limparTela();

    printf("========================================\n");
    printf("         JOGATINA DA COBRITXA\n");
    printf("========================================\n\n");

    for (int i = 0; i < 10; i++)
    {
        printf("               ");

        for (int j = 0; j < 10; j++)
            printf("%c", telaJogo[i][j]);

        printf("\n");
    }

    printf("\n----------------------------------------\n");
    printf("  Score: %d | Tamanho da cobritxa: %d\n", pontos, tamanhoCobra);
    printf("----------------------------------------\n\n");

    if (mensagem[0] != '\0')
        printf("  %s\n", mensagem);

    if (mensagemEspecial[0] != '\0')
        printf("  %s\n", mensagemEspecial);

    if (especialAtiva)
        printf("  Movimentos restantes: %d\n", contadorEspecial);

    printf("\n  W - Cima       S - Baixo\n");
    printf("  A - Esquerda   D - Direita\n");
    printf("  E - Sair\n\n");
}

void gameOver()
{
    limparTela();

    printf("========================================\n");
    printf("         OPA, FIM DA JOGATINA!\n");
    printf("========================================\n\n");

    printf("               /^\\/^\\\n");
    printf("             _|  x  x|\n");
    printf("    \\/      /  \\_____/\n");
    printf("     \\_____/         \\\n");
    printf("           \\_________/\n\n");

    printf("  %s\n\n", mensagem);
    printf("  Foi de arrasta a nossa cobritxa :(\n\n");

    printf("----------------------------------------\n");
    printf("  Chega ca q vou te dizer o teu\n");
    printf("  excelentissimo (ou nao) score:\n\n");
    printf("            SCORE: %d\n\n", pontos);
    printf("  Tamanho final da cobritxa: %d\n", tamanhoCobra);
    printf("----------------------------------------\n\n");

    printf("  Muito obrigada por ter jogaado <3\n");
    printf("  Espero que tenha se divertido!\n\n");
    printf("========================================\n");
}

void telaInicial()
{
    limparTela();

    printf("========================================\n");
    printf("         JOGATINA DA COBRITXA\n");
    printf("========================================\n\n");

    printf("               /^\\/^\\\n");
    printf("             _|  o  o|\n");
    printf("    \\/      /  \\_____/\n");
    printf("     \\_____/         \\\n");
    printf("           \\_________/\n\n");

    printf("  Oieee, seja bem-vinda(o) a jogatina!\n\n");
    printf("  Duas cabecas e um unico objetivo:\n");
    printf("  comer sem bater em absolutamente nada.\n\n");
    printf("  COMO JOGAR:\n\n");

    printf("           W - Cima\n");
    printf("  A - Esquerda    D - Direita\n");
    printf("           S - Baixo\n\n");

    printf("  @  Maca: cresce e ganha um pontinho.\n");
    printf("  $  Frutinha: troca a cabeca ativa.\n");
    printf("  #  Parede: fim da jogatina.\n\n");

    printf("  O  Cabeca ativa\n");
    printf("  x  Cabeca inativa\n");
    printf("  o  Corpinho da cobritxa\n\n");

    printf("  E + Enter para sair do jogo.\n\n");

    printf("========================================\n");
    printf("  Aperte ENTER pra comecar a jogatina!\n");
    printf("========================================\n");

    int tecla;

    do
    {
        tecla = getchar();
    }
    while (tecla != '\n' && tecla != EOF);
}

int main()
{
    char comando;
    int resultado = 1;

    telaInicial();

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
        printf("  Pra onde vamos? ");

        if (scanf(" %c", &comando) != 1 || comando == 'e')
            break;

        mensagem = "";
        mensagemEspecial = "";

        resultado = moverCobra(comando);

        if (resultado == 0 || resultado == -1)
            break;

        if (resultado == 5)
        {
            mostrarTela();
            continue;
        }

        copiarLabirinto();
        desenharCobra();

        int especialRetirada = 0;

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
                especialRetirada = 1;
            }

            sortearMaca();
        }

        desenharMaca();

        if (resultado != 4 && !especialRetirada)
            atualizarEspecial();

        desenharEspecial();
        mostrarTela();
    }

    if (resultado == 0)
        gameOver();
    else if (resultado == -1)
        printf("Nao foi possivel alocar memoria.\n");
    else if (resultado == 3)
    {
        printf("\nARRASOU! A cobritxa dominou o tabuleiro!\n");
        printf("Pontuacao final: %d\n", pontos);
        printf("Muito obrigada por ter jogaado <3\n");
    }
    else
        printf("\nXauzinhooo, volte sempre <3\n");

    liberarCobra();

    return resultado == -1 ? 1 : 0;
}
