// Nome: Yago Leandro Costa
// Matrícula: 26.2.4126

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define NOVO 'N'
#define CARREGAR 'C'
#define RANKING 'R'
#define SALVAR 'S'
#define INSTRUCOES 'A'
#define SAIR 'X'

typedef struct
{
    char nome[51];
    int nivel;
    int movimentos;
    int numFrascos;
    int **frascos;
} jogo;

typedef struct
{
    char nome[51];
    int nivel;
    int movimentos;
} Ranking;

// Receba uma letra e devolve a versão maíuscula dela
char converteMaiusculo(char c)
{
    if (c >= 'a' && c <= 'z')
    {
        c = c - 32;
    }
    return c;
}

int **AlocaJogos(int numFrascos)
{
    int **m;
    m = malloc(numFrascos * sizeof(int *));
    int i;
    for (i = 0; i < numFrascos; i++)
    {
        m[i] = calloc(4, sizeof(int));
    }
    return m;
}

void LiberaJogos(int **m, int numFrascos)
{
    int i;
    for (i = 0; i < numFrascos; i++)
    {
        free(m[i]);
    }
    free(m);
}

void PrencheFrascos(int **m, int numFrascos)
{
    int cheios = numFrascos - 2;
    int i, j;
    for (i = 0; i < cheios; i++)
    {
        for (j = 0; j < 4; j++)
        {
            m[i][j] = i + 1;
        }
    }
    int k, f1, p1, f2, p2, aux;
    for (k = 0; k < 500; k++)
    {
        f1 = rand() % cheios;
        p1 = rand() % 4;
        f2 = rand() % cheios;
        p2 = rand() % 4;
        aux = m[f1][p1];
        m[f1][p1] = m[f2][p2];
        m[f2][p2] = aux;
    }
}

void MostraFrascos(int **m, int numFrascos)
{
    int i, j;
    for (i = 0; i < numFrascos; i++)
    {
        printf("F%d ", i + 1);
    }
    printf("\n");
    for (j = 3; j >= 0; j--)
    {
        for (i = 0; i < numFrascos; i++)
        {
            printf(" %d ", m[i][j]);
        }
        printf("\n");
    }
}

int TopoFrasco(int *f)
{
    int k = 3;
    while (k >= 0 && f[k] == 0)
    {
        k--;
    }
    return k;
}

int Venceu(int **m, int numFrascos)
{
    int i, k;
    for (i = 0; i < numFrascos; i++)
    {
        if (m[i][0] != 0)
        {
            for (k = 1; k < 4; k++)
            {
                if (m[i][k] != m[i][0])
                {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int CarregaRanking(Ranking lista[])
{
    int total = 0;
    FILE *arq = fopen("ranking.rnk", "rb");
    if (arq != NULL)
    {
        total = fread(lista, sizeof(Ranking), 10, arq);
        fclose(arq);
    }
    return total;
}

void MostraRanking(Ranking lista[], int total)
{
    int i;
    char letras[] = "FMD";
    if (total == 0)
    {
        printf("O ranking ainda está vazio.\n");
    }
    else
    {
        for (i = 0; i < total; i++)
        {
            printf("%d. %s - nível %c - %d movimentos\n", i + 1, lista[i].nome, letras[lista[i].nivel - 1], lista[i].movimentos);
        }
    }
}

int InsereRanking(Ranking lista[], int *total, Ranking novo)
{
    int pos = 0;
    int i;
    while (pos < *total && (lista[pos].movimentos < novo.movimentos || (lista[pos].movimentos == novo.movimentos && lista[pos].nivel >= novo.nivel)))
    {
        pos++;
    }
    if (pos >= 10)
    {
        return 0;
    }
    if (*total < 10)
    {
        (*total)++;
    }
    for (i = *total - 1; i > pos; i--)
    {
        lista[i] = lista[i - 1];
    }
    lista[pos] = novo;
    return pos + 1;
}

void SalvaRanking(Ranking lista[], int total)
{
    FILE *arq = fopen("ranking.rnk", "wb");
    if (arq != NULL)
    {
        fwrite(lista, sizeof(Ranking), total, arq);
        fclose(arq);
    }
}

void RegistraVitoria(jogo *p)
{
    Ranking lista[10];
    Ranking novo;
    int total;
    int pos;

    strcpy(novo.nome, p->nome);
    novo.nivel = p->nivel;
    novo.movimentos = p->movimentos;
    total = CarregaRanking(lista);
    pos = InsereRanking(lista, &total, novo);
    if (pos > 0)
    {
        printf("Você ficou na posição %d do ranking!\n", pos);
        SalvaRanking(lista, total);
    }
    else
    {
        printf("Você não entrou no top 10 do ranking.\n");
    }
}

void LimpadorBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}
int Jogar(jogo *p)
{
    int origem, destino, topoO, topoD;
    char resposta;
    int voltarMenu = 0;
    int venceu = 0;

    do
    {
        printf("Digite a movimentação dos frascos(Digite 0 para voltar ao menu)\n");
        printf("Digite os frascos de origem e o destino: ");
        if (scanf("%d", &origem) != 1)
        {
            printf("Entrada inválida! Digite número.\n");
            LimpadorBuffer();
        }
        else if (origem == 0)
        {
            printf("   Deseja voltar ao menu principal (S/N): ");
            scanf(" %c", &resposta);
            resposta = converteMaiusculo(resposta);
            if (resposta == 'S')
            {
                voltarMenu = 1;
            }
        }
        else
        {
            printf("Frascos de Destino: ");
            if (scanf("%d", &destino) != 1)
            {
                printf("Entrada inválida! Digite número.\n");
                LimpadorBuffer();
            }
            else if (origem < 1 || origem > p->numFrascos || destino < 1 || destino > p->numFrascos || origem == destino)
            {
                printf("Jogada inválida! Frascos inexistentes ou iguais.\n");
            }
            else if (p->frascos[origem - 1][0] == 0)
            {
                printf("Jogada inválida! Frasco de origem vazio.\n");
            }
            else
            {
                topoO = TopoFrasco(p->frascos[origem - 1]);
                topoD = TopoFrasco(p->frascos[destino - 1]);
                if (topoD == 3)
                {
                    printf("Jogada inválida! Frasco de destino cheio.\n");
                }
                else if (topoD != -1 && p->frascos[origem - 1][topoO] != p->frascos[destino - 1][topoD])
                {
                    printf("Jogada inválida! O topo do destino tem cor diferente.\n");
                }
                else
                {
                    p->frascos[destino - 1][topoD + 1] = p->frascos[origem - 1][topoO];
                    p->frascos[origem - 1][topoO] = 0;
                    p->movimentos++;
                    MostraFrascos(p->frascos, p->numFrascos);
                    if (Venceu(p->frascos, p->numFrascos))
                    {
                        printf("Parabéns! Você ajudou o Alquimista! Você fez %d movimentos\n", p->movimentos);
                        venceu = 1;
                        voltarMenu = 1;
                    }
                }
            }
        }
    } while (voltarMenu == 0);

    return venceu;
}

void SalvaPartida(jogo *p)
{
    char arquivo[60];
    char letras[] = "FMD";
    FILE *f;
    int i, j;

    printf("Digite o nome do arquivo (sem extensão): ");
    scanf(" %50s", arquivo);
    strcat(arquivo, ".POTION");
    f = fopen(arquivo, "w");
    if (f == NULL)
    {
        printf("Não foi possível criar o arquivo.\n");
    }
    else
    {
        fprintf(f, "%s.\n", p->nome);
        fprintf(f, "%c\n", letras[p->nivel - 1]);
        fprintf(f, "%d\n", p->movimentos);
        for (i = 0; i < p->numFrascos; i++)
        {
            for (j = 0; j < 4; j++)
            {
                fprintf(f, "%d", p->frascos[i][j]);
                if (j < 3)
                {
                    fprintf(f, " ");
                }
            }
            fprintf(f, "\n");
        }
        fclose(f);
        printf("Jogo salvo em %s\n", arquivo);
    }
}
int main()
{
    char opcao;
    int i, j;
    int jogoAtivo = 0;
    char arquivo[60];
    FILE *f;
    char linha[60];
    char letra;
    srand(time(NULL));
    jogo partida;
    partida.movimentos = 0;
    Ranking lista[10];
    int total;
    char resposta;
    do
    {
        printf("=====================================\n");
        printf("POTION SORT - EM C\n");
        printf("=====================================\n");
        printf("N - Novo jogo\n");
        printf("C - Carregar jogo salvo\n");
        printf("R - Visualizar ranking\n");
        printf("S - Salvar\n");
        printf("A - Instruções\n");
        printf("X - Sair\n");
        printf("Escolha uma opção:\n");

        scanf(" %c", &opcao);
        LimpadorBuffer();
        opcao = converteMaiusculo(opcao);
        // Escolhe o que fazer de acordo com a opção digitada no menu
        switch (opcao)
        {
        case NOVO:
            if (jogoAtivo)

            {
                LiberaJogos(partida.frascos, partida.numFrascos);
                jogoAtivo = 0;
            }
            printf("Digite seu nome: ");
            scanf(" %50[^\n]", partida.nome);
            printf("Olá, %s!\n", partida.nome);
            do
            {
                printf("Escolha o nível (1-Fácil, 2-Médio, 3-Difícil): ");
                if (scanf("%d", &partida.nivel) != 1)
                {
                    partida.nivel = 0;
                    LimpadorBuffer();
                }
                if (partida.nivel < 1 || partida.nivel > 3)

                {
                    printf("Nível inválido! Digite 1, 2 ou 3.\n");
                }
            } while (partida.nivel < 1 || partida.nivel > 3);
            if (partida.nivel == 1)
            {
                partida.numFrascos = 5;
            }
            else if (partida.nivel == 2)
            {
                partida.numFrascos = 7;
            }
            else if (partida.nivel == 3)
            {
                partida.numFrascos = 9;
            }
            partida.frascos = AlocaJogos(partida.numFrascos);
            jogoAtivo = 1;
            PrencheFrascos(partida.frascos, partida.numFrascos);
            MostraFrascos(partida.frascos, partida.numFrascos);
            partida.movimentos = 0;
            if (Jogar(&partida))
            {
                RegistraVitoria(&partida);
                LiberaJogos(partida.frascos, partida.numFrascos);
                jogoAtivo = 0;
            }
            break;

        case CARREGAR:
            printf("Digite o nome do arquivo (sem extensão): ");
            scanf(" %50s", arquivo);
            strcat(arquivo, ".POTION");
            f = fopen(arquivo, "r");
            if (f == NULL)
            {
                printf("Arquivo não encontrado.\n");
            }
            else
            {
                if (jogoAtivo)
                {
                    LiberaJogos(partida.frascos, partida.numFrascos);
                    jogoAtivo = 0;
                }

                fgets(linha, 60, f);
                linha[strcspn(linha, "\n")] = '\0';
                linha[strlen(linha) - 1] = '\0';
                strcpy(partida.nome, linha);
                fscanf(f, " %c", &letra);
                fscanf(f, "%d", &partida.movimentos);
                if (letra == 'F')
                {
                    partida.nivel = 1;
                    partida.numFrascos = 5;
                }
                else if (letra == 'M')
                {
                    partida.nivel = 2;
                    partida.numFrascos = 7;
                }
                else
                {
                    partida.nivel = 3;
                    partida.numFrascos = 9;
                }
                partida.frascos = AlocaJogos(partida.numFrascos);
                jogoAtivo = 1;
                for (i = 0; i < partida.numFrascos; i++)
                {
                    for (j = 0; j < 4; j++)
                    {

                        fscanf(f, "%d", &partida.frascos[i][j]);
                    }
                }
                MostraFrascos(partida.frascos, partida.numFrascos);
                fclose(f);
                if (Jogar(&partida))
                {
                    RegistraVitoria(&partida);
                    LiberaJogos(partida.frascos, partida.numFrascos);
                    jogoAtivo = 0;
                }
                if (Jogar(&partida))
                {
                    RegistraVitoria(&partida);
                    LiberaJogos(partida.frascos, partida.numFrascos);
                    jogoAtivo = 0;
                }
            }
            break;
        case RANKING:
            total = CarregaRanking(lista);
            MostraRanking(lista, total);
            break;
        case SALVAR:
            if (!jogoAtivo)
            {
                printf("Não há jogo em andamento para salvar.\n");
            }
            else
            {
                SalvaPartida(&partida);
            }
            break;
        case INSTRUCOES:
            printf("\n===== INSTRUCOES =====\n");

            printf("Objetivo: deixar cada frasco vazio ou cheio com 4 unidades da mesma cor.\n\n");

            printf("Como jogar:\n");
            printf("1. A cada jogada, digite o frasco de origem e o de destino. (ex.: 1 4).\n");
            printf("2. Cada jogada move uma unidade: a do topo da origem vai para o topo do destino.\n");
            printf("3. Se a jogada for inválida, nada muda e o movimento não é contado.\n");
            printf("4. Para voltar ao menu, digite 0 e confirme com S.\n\n");

            printf("Regras de uma jogada válida:\n");
            printf("1. Os dois frascos devem existir e ser diferentes.\n");
            printf("2. O frasco de origem não pode estar vazio.\n");
            printf("3. O frasco de destino não pode estar cheio.\n");
            printf("4. O destino deve estar vazio ou ter a mesma cor no topo.\n\n");

            printf("Menu: N novo, C carregar, R ranking, S salvar, A instruções, X sair.\n");
            printf("======================\n\n");
            break;
        case SAIR:
            if (jogoAtivo)
            {
                do
                {
                    printf("Há um jogo em andamento. Deseja salvar antes de sair (S/N)? ");
                    scanf(" %c", &resposta);
                    resposta = converteMaiusculo(resposta);
                } while (resposta != 'S' && resposta != 'N');
                if (resposta == 'S')
                {
                    SalvaPartida(&partida);
                }
                LiberaJogos(partida.frascos, partida.numFrascos);
                jogoAtivo = 0;
            }
            printf("Até logo!\n");
            break;
        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 'X');

    return 0;
}
