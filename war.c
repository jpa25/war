#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- AJUSTE FEITO AQUI ---
#define MAX_TERRITORIOS 5

// --- ESTRUTURAS ---
typedef struct
{
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// --- PROTÓTIPOS ---
void cadastrarTerritorios(Territorio *mapa, int n);
void exibirTerritorios(Territorio *mapa, int n);
void liberarMemoria(Territorio *mapa, char *missao);
void atacar(Territorio *atacante, Territorio *defensor);
void atribuirMissao(char *destino, char *missoes[], int totalMissoes);
int verificarMissao(char *missao, Territorio *mapa, int n, char *corDoJogador);

// --- FUNÇÃO PRINCIPAL ---
int main()
{
    Territorio *mapa;
    char *missaoDoJogador;
    int n;
    int opcao = -1;
    char corDoJogador[10];
    int jogoAcabou = 0;

    // Lista de missões
    char *listaDeMissoes[] = {
        "Destruir o exercito Verde",
        "Destruir o exercito Azul",
        "Destruir o exercito Vermelho",
        "Conquistar 3 territorios", // Em um mapa de 5, isso é dominar 60% do mundo!
        "Ter um territorio com 10 tropas"};
    int totalDeMissoesPossiveis = 5;

    srand(time(NULL));

    printf("===============================\n");
    printf("WAR ESTRUTURADO - NIVEL MESTRE\n");
    printf("===============================\n");

    // 1. Configuração Inicial
    printf("Digite o numero total de territorios (Maximo %d): ", MAX_TERRITORIOS);
    scanf("%d", &n);

    // Proteção rigorosa para manter no máximo 5
    if (n > MAX_TERRITORIOS)
    {
        printf("Aviso: O maximo permitido sao %d territorios. Ajustando para %d.\n", MAX_TERRITORIOS, MAX_TERRITORIOS);
        n = MAX_TERRITORIOS;
    }
    else if (n < 2)
    {
        printf("Aviso: Precisa de pelo menos 2 territorios para haver jogo. Ajustando para 2.\n");
        n = 2;
    }

    // Alocação
    mapa = (Territorio *)calloc(n, sizeof(Territorio));
    missaoDoJogador = (char *)malloc(100 * sizeof(char));

    if (mapa == NULL || missaoDoJogador == NULL)
    {
        printf("Erro fatal de memoria.\n");
        return 1;
    }

    // Cadastro 
    printf("\n--- ATENCAO AS CORES ---\n");
    printf("Use: Verde, Azul, Vermelho, Amarelo, Branco...\n");
    cadastrarTerritorios(mapa, n);

    printf("\nCom qual cor voce vai jogar? (Digite igual cadastrou): ");
    scanf(" %[^\n]", corDoJogador);

    // 2. Sorteio da Missão
    atribuirMissao(missaoDoJogador, listaDeMissoes, totalDeMissoesPossiveis);

    // --- LOOP DO JOGO ---
    while (opcao != 0 && jogoAcabou == 0)
    {

        printf("\n======= MAPA DO MUNDO =======\n");
        exibirTerritorios(mapa, n);

        printf("\n--- SUA MISSAO SECRETA (Exercito %s) ---\n", corDoJogador);
        printf("OBJETIVO: %s\n", missaoDoJogador);

        printf("\n--- MENU DE ACOES ---\n");
        printf("1 - Atacar\n");
        printf("2 - Verificar se Cumpriu a Missao\n");
        printf("0 - Sair do Jogo\n");
        printf("Escolha sua acao: ");
        scanf("%d", &opcao);

        if (opcao == 1)
        {
            // --- FASE DE ATAQUE ---
            int idAtacante, idDefensor;
            printf("\n--- FASE DE ATAQUE ---\n");
            printf("Escolha o territorio atacante (1 a %d): ", n);
            scanf("%d", &idAtacante);
            printf("Escolha o territorio defensor (1 a %d): ", n);
            scanf("%d", &idDefensor);

            idAtacante--;
            idDefensor--;

            // Validações
            if (idAtacante < 0 || idAtacante >= n || idDefensor < 0 || idDefensor >= n)
            {
                printf("Erro: Territorio invalido.\n");
            }
            else if (idAtacante == idDefensor)
            {
                printf("Erro: Nao pode atacar a si mesmo.\n");
            }
            else if ((mapa + idAtacante)->tropas <= 1)
            {
                printf("Erro: Tropas insuficientes (minimo 2).\n");
            }
            else if (strcmp((mapa + idAtacante)->cor, (mapa + idDefensor)->cor) == 0)
            {
                printf("Erro: Fogo amigo! Mesma cor.\n");
            }
            else
            {
                atacar((mapa + idAtacante), (mapa + idDefensor));
            }
        }
        else if (opcao == 2)
        {
            // --- VERIFICAR MISSÃO ---
            int resultado = verificarMissao(missaoDoJogador, mapa, n, corDoJogador);

            if (resultado == 1)
            {
                printf("\n########################################\n");
                printf("     PARABENS, GENERAL!     \n");
                printf("  Voce cumpriu sua missao: %s\n", missaoDoJogador);
                printf("       VITORIA DO EXERCITO %s!      \n", corDoJogador);
                printf("########################################\n");
                jogoAcabou = 1;
            }
            else if (resultado == 2)
            {
                printf("\n[AVISO] Missao impossivel detectada (alvo inexistente ou voce mesmo).\n");
                printf("O comando enviou uma NOVA MISSAO!\n");
                atribuirMissao(missaoDoJogador, listaDeMissoes, totalDeMissoesPossiveis);
                printf("Nova missao: %s\n", missaoDoJogador);
            }
            else
            {
                printf("\n[RELATORIO] Missao incompleta. Continue lutando!\n");
                printf("Pressione Enter...");
                getchar();
                getchar();
            }
        }
        else if (opcao == 0)
        {
            printf("\nFugindo da batalha? Ate a proxima!\n");
        }
        else
        {
            printf("\nOpcao invalida!\n");
        }
    }

    liberarMemoria(mapa, missaoDoJogador);
    return 0;
}

// --- IMPLEMENTAÇÃO DAS FUNÇÕES ---

void cadastrarTerritorios(Territorio *mapa, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("\n--- Territorio %d ---\n", i + 1);
        printf("Nome: ");
        scanf(" %[^\n]", mapa[i].nome);
        printf("Cor (Verde, Azul, Vermelho, Amarelo, Branco): ");
        scanf(" %[^\n]", mapa[i].cor);
        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

void exibirTerritorios(Territorio *mapa, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d. %-15s (Cor: %-8s | Tropas: %d)\n",
               i + 1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

void atacar(Territorio *atacante, Territorio *defensor)
{
    int dadoAtk = (rand() % 6) + 1;
    int dadoDef = (rand() % 6) + 1;

    printf("\n>>> BATALHA <<<\n");
    printf("Atacante (%s) rolou: %d\n", atacante->nome, dadoAtk);
    printf("Defensor (%s) rolou: %d\n", defensor->nome, dadoDef);

    if (dadoAtk > dadoDef)
    {
        printf("VITORIA! O territorio %s foi conquistado!\n", defensor->nome);
        strcpy(defensor->cor, atacante->cor);

        int mudanca = atacante->tropas / 2;
        atacante->tropas -= mudanca;
        defensor->tropas = mudanca;
    }
    else
    {
        printf("DEFESA! O atacante perdeu 1 tropa.\n");
        if (atacante->tropas > 1)
            atacante->tropas--;
    }
    printf("(Enter para continuar)");
    getchar();
    getchar();
}

void atribuirMissao(char *destino, char *missoes[], int totalMissoes)
{
    int sorteio = rand() % totalMissoes;
    strcpy(destino, missoes[sorteio]);
}

int verificarMissao(char *missao, Territorio *mapa, int n, char *corDoJogador)
{

    // 1. Lógica "Destruir o exercito X"
    if (strstr(missao, "Destruir o exercito") != NULL)
    {
        char corAlvo[20];
        sscanf(missao, "Destruir o exercito %s", corAlvo);

        if (strcmp(corAlvo, corDoJogador) == 0)
            return 2; // Erro: Missão é destruir a si mesmo

        int territoriosAlvo = 0;
        for (int i = 0; i < n; i++)
        {
            if (strcmp(mapa[i].cor, corAlvo) == 0)
            {
                territoriosAlvo++;
            }
        }

        if (territoriosAlvo == 0)
            return 1;
    }

    // 2. Lógica "Conquistar 3 territorios"
    if (strcmp(missao, "Conquistar 3 territorios") == 0)
    {
        int meus = 0;
        for (int i = 0; i < n; i++)
        {
            if (strcmp(mapa[i].cor, corDoJogador) == 0)
                meus++;
        }
        if (meus >= 3)
            return 1;
    }

    // 3. Lógica "Ter um territorio com 10 tropas"
    if (strcmp(missao, "Ter um territorio com 10 tropas") == 0)
    {
        for (int i = 0; i < n; i++)
        {
            if (strcmp(mapa[i].cor, corDoJogador) == 0 && mapa[i].tropas >= 10)
                return 1;
        }
    }

    return 0;
}

void liberarMemoria(Territorio *mapa, char *missao)
{
    if (mapa)
        free(mapa);
    if (missao)
        free(missao);
    printf("Jogo encerrado. Memoria liberada.\n");
}