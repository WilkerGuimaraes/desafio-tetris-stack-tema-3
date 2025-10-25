#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura que representa uma peça do Tetris
struct Peca {
    char tipo;      // Tipo da peça: I, O, T, L
    int id;         // Identificador único
};

// Definição da fila circular
#define TAMANHO_FILA 5

struct Fila {
    struct Peca pecas[TAMANHO_FILA];
    int frente;     // Índice da frente da fila
    int tras;       // Índice do final da fila
    int tamanho;    // Número atual de elementos
    int contadorId; // Contador para gerar IDs únicos
};

// Protótipos das funções
void inicializarFila(struct Fila *fila);
struct Peca gerarPeca(struct Fila *fila);
int filaVazia(struct Fila *fila);
int filaCheia(struct Fila *fila);
void enqueue(struct Fila *fila, struct Peca peca);
struct Peca dequeue(struct Fila *fila);
void exibirFila(struct Fila *fila);
void exibirMenu();

int main() {
    struct Fila filaPecas;
    int opcao;
    
    // Inicializa a fila e o gerador de números aleatórios
    srand(time(NULL));
    inicializarFila(&filaPecas);
    
    printf("=== TETRIS STACK - SISTEMA DE FILA DE PECAS ===\n");
    printf("Desenvolvido por ByteBros\n\n");
    
    // Preenche a fila inicial com 5 peças
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enqueue(&filaPecas, gerarPeca(&filaPecas));
    }
    
    do {
        printf("\n");
        exibirFila(&filaPecas);
        exibirMenu();
        
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 0:
                printf("\nSaindo do Tetris Stack...\n");
                printf("Obrigado por jogar!\n");
                break;
                
            case 1:
                // Jogar peça (dequeue)
                if (!filaVazia(&filaPecas)) {
                    struct Peca pecaJogada = dequeue(&filaPecas);
                    printf("\n>>> PECA JOGADA: [%c %d]\n", pecaJogada.tipo, pecaJogada.id);
                    
                    // Adiciona uma nova peça automaticamente
                    if (!filaCheia(&filaPecas)) {
                        struct Peca novaPeca = gerarPeca(&filaPecas);
                        enqueue(&filaPecas, novaPeca);
                        printf(">>> NOVA PECA ADICIONADA: [%c %d]\n", novaPeca.tipo, novaPeca.id);
                    }
                } else {
                    printf("\n❌ Nenhuma peça na fila para jogar!\n");
                }
                break;
                
            case 2:
                // Inserir nova peça (enqueue)
                if (!filaCheia(&filaPecas)) {
                    struct Peca novaPeca = gerarPeca(&filaPecas);
                    enqueue(&filaPecas, novaPeca);
                    printf("\n✅ NOVA PECA INSERIDA: [%c %d]\n", novaPeca.tipo, novaPeca.id);
                } else {
                    printf("\n❌ Fila cheia! Não é possível adicionar mais peças.\n");
                }
                break;
                
            default:
                printf("\n❌ Opção inválida! Tente 0, 1 ou 2.\n");
        }
        
    } while(opcao != 0);
    
    return 0;
}

/**
 * Inicializa a fila com valores padrão
 * @param fila: ponteiro para a fila a ser inicializada
 */
void inicializarFila(struct Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
    fila->contadorId = 0;
}

/**
 * Gera uma peça aleatória com tipo e ID único
 * @param fila: ponteiro para a fila (para acessar contadorId)
 * @return: estrutura Peca com tipo aleatório e ID único
 */
struct Peca gerarPeca(struct Fila *fila) {
    struct Peca novaPeca;
    
    // Tipos de peças disponíveis no Tetris
    char tipos[] = {'I', 'O', 'T', 'L'};
    int numTipos = sizeof(tipos) / sizeof(tipos[0]);
    
    // Seleciona tipo aleatório
    novaPeca.tipo = tipos[rand() % numTipos];
    
    // Atribui ID único
    novaPeca.id = fila->contadorId;
    fila->contadorId++;
    
    return novaPeca;
}

/**
 * Verifica se a fila está vazia
 * @param fila: ponteiro para a fila
 * @return: 1 se vazia, 0 caso contrário
 */
int filaVazia(struct Fila *fila) {
    return fila->tamanho == 0;
}

/**
 * Verifica se a fila está cheia
 * @param fila: ponteiro para a fila
 * @return: 1 se cheia, 0 caso contrário
 */
int filaCheia(struct Fila *fila) {
    return fila->tamanho == TAMANHO_FILA;
}

/**
 * Adiciona uma peça ao final da fila (enqueue)
 * @param fila: ponteiro para a fila
 * @param peca: peça a ser adicionada
 */
void enqueue(struct Fila *fila, struct Peca peca) {
    if (filaCheia(fila)) {
        printf("Erro: Fila cheia!\n");
        return;
    }
    
    // Avança o índice do final (com wrap-around)
    fila->tras = (fila->tras + 1) % TAMANHO_FILA;
    fila->pecas[fila->tras] = peca;
    fila->tamanho++;
}

/**
 * Remove e retorna a peça da frente da fila (dequeue)
 * @param fila: ponteiro para a fila
 * @return: peça removida da frente
 */
struct Peca dequeue(struct Fila *fila) {
    if (filaVazia(fila)) {
        printf("Erro: Fila vazia!\n");
        struct Peca pecaVazia = {'?', -1};
        return pecaVazia;
    }
    
    struct Peca pecaRemovida = fila->pecas[fila->frente];
    
    // Avança o índice da frente (com wrap-around)
    fila->frente = (fila->frente + 1) % TAMANHO_FILA;
    fila->tamanho--;
    
    return pecaRemovida;
}

/**
 * Exibe o estado atual da fila de peças
 * @param fila: ponteiro para a fila
 */
void exibirFila(struct Fila *fila) {
    printf("--- FILA DE PECAS FUTURAS ---\n");
    
    if (filaVazia(fila)) {
        printf("[ FILA VAZIA ]\n");
        return;
    }
    
    // Percorre a fila da frente para o final
    int indice = fila->frente;
    for (int i = 0; i < fila->tamanho; i++) {
        printf("[%c %d] ", fila->pecas[indice].tipo, fila->pecas[indice].id);
        indice = (indice + 1) % TAMANHO_FILA;
    }
    printf("\n");
    
    printf("Pecas na fila: %d/%d\n", fila->tamanho, TAMANHO_FILA);
}

/**
 * Exibe o menu de opções disponíveis
 */
void exibirMenu() {
    printf("\n--- OPCOES DE ACAO ---\n");
    printf("1 - Jogar peça (dequeue)\n");
    printf("2 - Inserir nova peça (enqueue)\n");
    printf("0 - Sair\n");
}