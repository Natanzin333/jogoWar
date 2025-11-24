#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da estrutura do Território
typedef struct {
    char nome[30];
    char cor[10]; // Cor do jogador que domina o território
    int tropas;
} Territorio;

// --- Protótipos das Funções ---

// Funções de Inicialização e Alocação
void inicializarMapa(Territorio** mapa, int* tamanho, char* cores[], int numCores);
char** criarVetorMissoes(int* totalMissoes);
void liberarMemoria(Territorio* mapa, int tamanho, char* missaoJogador);

// Funções de Missões
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
int verificarMissao(const char* missao, Territorio* mapa, int tamanho, const char* corJogador);
void exibirMissao(const char* missao);

// Funções do Jogo
void exibirMapa(const Territorio* mapa, int tamanho);
void atacar(Territorio* atacante, Territorio* defensor);

// --- Implementação das Funções ---

/**
 * @brief Cria um vetor de strings contendo as descrições das missões.
 * @param totalMissoes Ponteiro para armazenar o número total de missões.
 * @return char** O vetor de missões (ponteiro para o array estático).
 */
char** criarVetorMissoes(int* totalMissoes) {
    // Vetor de strings com as descrições das missões
    // O ponteiro para o primeiro elemento é retornado.
    static char* missoes[] = {
        "Conquistar 3 territorios seguidos em um turno.",
        "Eliminar todas as tropas da cor Vermelha.",
        "Dominar exatamente 5 territorios.",
        "Ter no minimo 10 tropas em um unico territorio.",
        "Dominar 4 territorios adjacentes."
    };

    *totalMissoes = sizeof(missoes) / sizeof(missoes[0]);
    return missoes; 
}

/**
 * @brief Inicializa o mapa do jogo (vetor de Territórios) e aloca memória dinamicamente (calloc/malloc).
 * @param mapa Ponteiro para o ponteiro do mapa (para alocar e retornar o endereço).
 * @param tamanho Ponteiro para armazenar o tamanho do mapa.
 * @param cores Vetor de cores dos jogadores.
 * @param numCores Número de cores (jogadores).
 */
void inicializarMapa(Territorio** mapa, int* tamanho, char* cores[], int numCores) {
    char* nomes[] = {"Brasil", "Argentina", "Chile", "Canada", "Mexico", "EUA"};
    int numTerritorios = sizeof(nomes) / sizeof(nomes[0]);
    *tamanho = numTerritorios;

    // Alocação dinâmica de memória para o vetor de territórios usando calloc
    *mapa = (Territorio*)calloc(numTerritorios, sizeof(Territorio));
    if (*mapa == NULL) {
        perror("Falha na alocacao de memoria para o mapa");
        exit(EXIT_FAILURE);
    }

    // Inicialização dos territórios
    for (int i = 0; i < numTerritorios; i++) {
        strncpy((*mapa)[i].nome, nomes[i], 29);
        (*mapa)[i].nome[29] = '\0';
        
        // Atribui cor inicial (simulando 3 jogadores) e tropas iniciais
        strncpy((*mapa)[i].cor, cores[i % numCores], 9);
        (*mapa)[i].cor[9] = '\0';
        (*mapa)[i].tropas = 2 + (rand() % 4); // 2 a 5 tropas
    }
    printf("Mapa inicializado com %d territorios.\n", *tamanho);
}

/**
 * @brief Sorteia uma missão e copia para o destino. (Passagem por Referência para destino)
 * @param destino Ponteiro de char para a string que armazenará a missão.
 * @param missoes Vetor de ponteiros de strings das missões.
 * @param totalMissoes Número total de missões.
 */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int indiceSorteado = rand() % totalMissoes;
    // Usa strcpy para copiar o conteúdo da missão sorteada
    strcpy(destino, missoes[indiceSorteado]); 
}

/**
 * @brief Exibe a missão do jogador. (Passagem por Valor - const char*)
 * @param missao A string da missão a ser exibida.
 */
void exibirMissao(const char* missao) {
    printf("\n--- Sua Missao Estrategica ---\n");
    printf("> %s\n", missao);
    printf("------------------------------\n");
}

/**
 * @brief Implementa a lógica para verificar se a missão foi cumprida.
 * @param missao A string da missão a ser verificada (Passagem por Valor - const char*).
 * @param mapa O vetor de territórios (Passagem por Referência).
 * @param tamanho O tamanho do mapa.
 * @param corJogador A cor do jogador cuja missão está sendo verificada.
 * @return int 1 se a missão foi cumprida, 0 caso contrário.
 */
int verificarMissao(const char* missao, Territorio* mapa, int tamanho, const char* corJogador) {
    // --- Lógicas de Verificação Simples ---

    // Exemplo 1: "Dominar exatamente 5 territorios."
    if (strstr(missao, "Dominar exatamente 5 territorios") != NULL) {
        int count = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                count++;
            }
        }
        return count == 5;
    }

    // Exemplo 2: "Eliminar todas as tropas da cor Vermelha."
    if (strstr(missao, "Eliminar todas as tropas da cor Vermelha") != NULL) {
        int tropasVermelhas = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelho") == 0) {
                tropasVermelhas += mapa[i].tropas;
            }
        }
        return tropasVermelhas == 0;
    }

    // Exemplo 3: "Ter no minimo 10 tropas em um unico territorio."
    if (strstr(missao, "Ter no minimo 10 tropas em um unico territorio") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0 && mapa[i].tropas >= 10) {
                return 1;
            }
        }
        return 0;
    }
    
    // Para as missões não implementadas ou em caso de erro na string
    return 0;
}

/**
 * @brief Exibe o estado atual de todos os territórios. (Passagem por Valor - const Territorio*)
 * @param mapa O vetor de territórios.
 * @param tamanho O tamanho do mapa.
 */
void exibirMapa(const Territorio* mapa, int tamanho) {
    printf("\n\n--- Mapa Atual ---\n");
    for (int i = 0; i < tamanho; i++) {
        // [i] é o índice/identificador do território
        printf("[%d] %-10s | Cor: %-8s | Tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("------------------\n");
}

/**
 * @brief Simula um ataque entre dois territórios. (Passagem por Referência)
 * @param atacante O território atacante.
 * @param defensor O território defensor.
 */
void atacar(Territorio* atacante, Territorio* defensor) {
    // A validação de ataque inimigo e tropas suficientes (tropas > 1)
    // deve ser feita antes de chamar esta função (como feito na main).
    
    // Simulação da rolagem de dados (valores entre 1 e 6)
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("\n--- Batalha entre %s (%d) e %s (%d) ---\n", 
           atacante->nome, dadoAtacante, defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        // Atacante vence
        printf("** VITORIA DO ATACANTE! **\n");
        
        // Atualização: Atacante transfere metade de suas tropas para o defensor
        int tropasTransferidas = atacante->tropas / 2;
        if (tropasTransferidas < 1) tropasTransferidas = 1;

        // O atacante deve ter pelo menos 1 tropa restante para não se desproteger
        if (atacante->tropas - tropasTransferidas < 1) {
            tropasTransferidas = atacante->tropas - 1;
        }

        atacante->tropas -= tropasTransferidas;
        defensor->tropas = tropasTransferidas;
        
        // O atacante conquista o território (Mudança da cor)
        strncpy(defensor->cor, atacante->cor, 9);
        defensor->cor[9] = '\0';

        printf("%s conquistou %s. %d tropas transferidas. (Atacante tropas: %d)\n", 
               atacante->cor, defensor->nome, tropasTransferidas, atacante->tropas);

    } else {
        // Defensor vence ou empate
        printf("** VITORIA DO DEFENSOR! **\n");
        // O atacante perde uma tropa
        atacante->tropas--;
        printf("%s perdeu uma tropa. %s agora tem %d tropas.\n", 
               atacante->cor, atacante->nome, atacante->tropas);
    }
}

/**
 * @brief Libera a memória alocada dinamicamente (territórios e missão).
 * @param mapa O vetor de territórios.
 * @param tamanho O tamanho do mapa (não usado na liberação).
 * @param missaoJogador A string da missão alocada dinamicamente.
 */
void liberarMemoria(Territorio* mapa, int tamanho, char* missaoJogador) {
    // Libera a memória do vetor de Territórios
    if (mapa != NULL) {
        free(mapa);
        printf("\nMemoria do mapa liberada.\n");
    }
    // Libera a memória alocada para a string da missão do jogador
    if (missaoJogador != NULL) {
        free(missaoJogador);
        printf("Memoria da missao do jogador liberada.\n");
    }
}

// --- Função Principal ---

int main() {
    // Usa srand(time(NULL)) para gerar números aleatórios diferentes a cada execução
    srand(time(NULL));

    // --- 1. Inicialização e Alocação ---

    Territorio* mapa = NULL;
    int tamanhoMapa = 0;
    
    // Cores dos jogadores
    char* cores[] = {"Verde", "Amarelo", "Vermelho"}; 
    int numCores = 3;
    const char* corJogadorPrincipal = "Verde";

    // Inicializa o mapa dinamicamente
    inicializarMapa(&mapa, &tamanhoMapa, cores, numCores);

    // Cria o vetor de missões
    int totalMissoes = 0;
    char** missoes = criarVetorMissoes(&totalMissoes);
    
    // Alocação dinâmica para armazenar a missão do jogador principal (Verde)
    // O tamanho 100 deve ser suficiente para as strings de missão
    char* missaoJogadorVerde = (char*)malloc(100 * sizeof(char));
    if (missaoJogadorVerde == NULL) {
        perror("Falha na alocacao de memoria para a missao");
        liberarMemoria(mapa, tamanhoMapa, NULL); // Passa NULL para a missão
        return EXIT_FAILURE;
    }

    // --- 2. Atribuição e Exibição da Missão ---

    // Atribuição da missão (Passagem por Referência para missaoJogadorVerde)
    atribuirMissao(missaoJogadorVerde, missoes, totalMissoes);
    
    // Exibição da missão (Passagem por Valor)
    exibirMissao(missaoJogadorVerde);

    // --- 3. Simulação do Jogo (Turnos) ---

    int turno = 1;
    int jogadorVenceu = 0;
    int maxTurnos = 10;

    while (turno <= maxTurnos && !jogadorVenceu) { 
        printf("\n==================================\n");
        printf("          TURNO %d\n", turno);
        printf("==================================\n");
        
        // Proteção: Verifica se o mapa foi alocado corretamente
        if (mapa == NULL) { 
            printf("Erro: Mapa nao alocado. Encerrando o jogo.\n");
            break;
        }

        exibirMapa(mapa, tamanhoMapa);

        // --- Simulação de Ataque Segura (Corrigida) ---
        
        int atacanteIdx, defensorIdx;
        int tentativas = 0;
        int maxTentativas = 50;
        int ataqueValido = 0;

        // Tenta encontrar um ataque válido (atacante != defensor E cores diferentes E atacante com > 1 tropa)
        do {
            atacanteIdx = rand() % tamanhoMapa;
            defensorIdx = rand() % tamanhoMapa;
            tentativas++;

            if (atacanteIdx != defensorIdx && 
                strcmp(mapa[atacanteIdx].cor, mapa[defensorIdx].cor) != 0 &&
                mapa[atacanteIdx].tropas > 1) {
                ataqueValido = 1;
            }

            if (tentativas > maxTentativas) {
                printf("\nNao foi possivel encontrar um ataque valido apos %d tentativas. Passando o turno.\n", maxTentativas);
                break;
            }
        } while (!ataqueValido);


        if (ataqueValido) {
            // Chamada segura da função de ataque
            printf("\n--> Ataque do Territorio [%d] %s (Cor: %s) contra [%d] %s (Cor: %s)\n",
                   atacanteIdx, mapa[atacanteIdx].nome, mapa[atacanteIdx].cor,
                   defensorIdx, mapa[defensorIdx].nome, mapa[defensorIdx].cor);
            
            atacar(&mapa[atacanteIdx], &mapa[defensorIdx]);
        }
        
        // Exibição do mapa após o ataque
        exibirMapa(mapa, tamanhoMapa);

        // --- 4. Verificação Condicional da Missão (Silenciosa) ---

        if (verificarMissao(missaoJogadorVerde, mapa, tamanhoMapa, corJogadorPrincipal)) {
            printf("\n!!! PARABENS! O Jogador %s cumpriu sua missao estrategica: %s\n", corJogadorPrincipal, missaoJogadorVerde);
            printf("!!! O Jogador %s VENCEU O JOGO na rodada %d!\n", corJogadorPrincipal, turno);
            jogadorVenceu = 1;
        }

        turno++;
    }
    
    if (!jogadorVenceu) {
        printf("\nO jogo terminou apos %d turnos sem que a missao fosse cumprida. Fim de jogo.\n", maxTurnos);
    }

    // --- 5. Liberação da Memória (free()) ---
    liberarMemoria(mapa, tamanhoMapa, missaoJogadorVerde);

    return 0;
}