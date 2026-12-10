
# 🐍 Jogatina da Cobritxa

Oieee, seja bem-vinda(o) à jogatina! ♡

A Jogatina da Cobritxa é uma versão do clássico jogo da cobrinha, desenvolvida em linguagem C, com uma mecânica diferente: uma cobra de duas cabeças.

O projeto foi desenvolvido para a disciplina de Estrutura de Dados, do curso de Engenharia de Computação do Instituto Federal da Paraíba (IFPB) - Campus Campina Grande.

## Sobre o jogo

A cobritxa começa com dois segmentos e precisa comer maçãs para crescer e aumentar sua pontuação, evitando colisões com as paredes e com o próprio corpo.

Durante a partida, uma fruta especial aparece aleatoriamente. Ao consumi-la, a cabeça ativa da cobra é trocada, fazendo com que ela passe a se movimentar pela extremidade oposta.

## Funcionalidades

- Tabuleiro de 10 x 10.
- Movimentação pelo teclado.
- Cobra representada por uma lista duplamente encadeada.
- Crescimento e pontuação ao consumir maçãs.
- Fruta especial com duração limitada.
- Alternância entre as duas cabeças.
- Detecção de colisões.
- Tela inicial e Game Over personalizados em ASCII.
- Recorde de pontuação armazenado em arquivo.
- Possibilidade de jogar novamente.

## Como jogar

Utilize as seguintes teclas, seguidas de Enter:

| Tecla | Movimento |
|-------|-----------|
| W | Cima |
| A | Esquerda |
| S | Baixo |
| D | Direita |
| E | Sair do jogo |

### Elementos do tabuleiro

| Símbolo | Significado |
|---------|-------------|
| O | Cabeça ativa |
| x | Cabeça inativa |
| o | Corpo da cobra |
| @ | Maçã normal |
| $ | Fruta especial |
| # | Parede |

A maçã normal aumenta o tamanho da cobra em um segmento e acrescenta um ponto ao score.

A fruta especial aparece após um intervalo aleatório de 5 a 10 movimentos e permanece disponível por até 10 movimentos. Seu consumo inverte a cabeça ativa, sem alterar o tamanho ou a pontuação.

## Como compilar e executar

É necessário ter um compilador GCC instalado.

No terminal, dentro da pasta do projeto, execute:

```bash
gcc -Wall -Wextra main.c -o cobrinha.exe
```

No Windows (PowerShell), execute:

```powershell
.\cobrinha.exe
```

No Linux, execute:

```bash
./cobrinha.exe
```

Pressione Enter na tela inicial para começar a jogatina.

## Estrutura de dados

O corpo da cobra é representado por uma lista duplamente encadeada.

Cada nó armazena:

- Linha do segmento.
- Coluna do segmento.
- Ponteiro para o nó anterior.
- Ponteiro para o próximo nó.

A lista possui dois ponteiros, inicio e fim, além de uma variável de controle chamada cabecaNoInicio, responsável por indicar qual extremidade está ativa.

A movimentação acontece por meio da inserção de um novo nó na cabeça ativa e da remoção de um nó na extremidade oposta.

Quando uma maçã é consumida, a extremidade oposta não é removida, permitindo o crescimento da cobra.

A inversão das cabeças é realizada alterando a variável de controle, sem a necessidade de inverter todos os ponteiros da lista.

A memória é alocada dinamicamente com malloc() e liberada com free().

## Complexidade das operações

Considerando n como a quantidade de segmentos da cobra:

| Operação | Complexidade |
|----------|--------------|
| Acesso à cabeça ativa | O(1) |
| Inserção na cabeça | O(1) |
| Remoção da cauda | O(1) |
| Inversão da cabeça ativa | O(1) |
| Verificação de colisão com o corpo | O(n) |
| Percurso da lista | O(n) |
| Liberação da lista | O(n) |

## Tecnologias utilizadas

- Linguagem C
- GCC
- Visual Studio Code
- Git
- GitHub

## Contexto acadêmico

- Instituição: IFPB - Campus Campina Grande
- Curso: Engenharia de Computação
- Disciplina: Estrutura de Dados
- Professor: Victor André Pinho de Oliveira
- Projeto final: Jogo da Cobrinha de Duas Cabeças
- Semestre: 2026.2

---

Muito obrigada por ter jogaado! ♡
