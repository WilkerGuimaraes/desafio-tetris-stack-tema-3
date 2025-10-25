#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura que representa uma peça do Tetris
struct Peca {
    char tipo;      // Tipo da peça: I, O, T, L
    int id;         // Identificador único
};

// Definições de tamanho
#define TAMANHO_FILA 5
#define TAMANHO_PILHA 3

// Estrutura da fila circular
struct Fila {
    struct Peca pecas[TAMANHO_FILA];
    int frente;     // Índice da frente da fila
    int tras;       // Índice do final da fila
    int tamanho;    // Número atual de elementos
};

// Estrutura da pilha
struct Pilha {
    struct Peca pecas[TAMANHO_PILHA];
    int topo;       // Índice do topo da pilha
    int tamanho;    // Número atual de elementos
};

// Variável global para gerar IDs únicos
int contadorId = 0;

// Protótipos das funções
void inicializarFila(struct Fila *fila);
void inicializarPilha(struct Pilha *pilha);
struct Peca gerarPeca();
int filaVazia(struct Fila *fila);
int filaCheia(struct Fila *fila);
int pilhaVazia(struct Pilha *pilha);
int pilhaCheia(struct Pilha *pilha);
void enqueue(struct Fila *fila, struct Peca peca);
struct Peca dequeue(struct Fila *fila);
void push(struct Pilha *pilha, struct Peca peca);
struct Peca pop(struct Pilha *pilha);
void exibirEstado(struct Fila *fila, struct Pilha *pilha);
void exibirMenu();
void preencherFila(struct Fila *fila);

int main() {
    struct Fila filaPecas;
    struct Pilha pilhaReserva;
    int opcao;
    
    // Inicializa o gerador de números aleatórios e as estruturas
    srand(time(NULL));
    inicializarFila(&filaPecas);
    inicializarPilha(&pilhaReserva);
    
    printf("=== TETRIS STACK - SISTEMA AVANCADO ===\n");
    printf("Fila de Pecas Futuras + Pilha de Reserva\n\n");
    
    // Preenche a fila inicial com peças
    preencherFila(&filaPecas);
    
    do {
        printf("\n");
        exibirEstado(&filaPecas, &pilhaReserva);
        exibirMenu();
        
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 0:
                printf("\nSaindo do Tetris Stack...\n");
                printf("Obrigado por jogar!\n");
                break;
                
            case 1:
                // Jogar peça (dequeue da fila)
                if (!filaVazia(&filaPecas)) {
                    struct Peca pecaJogada = dequeue(&filaPecas);
                    printf("\n>>> PECA JOGADA: [%c %d]\n", pecaJogada.tipo, pecaJogada.id);
                    
                    // Adiciona uma nova peça para manter a fila cheia
                    if (!filaCheia(&filaPecas)) {
                        enqueue(&filaPecas, gerarPeca());
                    }
                } else {
                    printf("\n❌ Nenhuma peça na fila para jogar!\n");
                }
                break;
                
            case 2:
                // Reservar peça (mover da fila para a pilha)
                if (!filaVazia(&filaPecas)) {
                    if (!pilhaCheia(&pilhaReserva)) {
                        struct Peca pecaReservada = dequeue(&filaPecas);
                        push(&pilhaReserva, pecaReservada);
                        printf("\n✅ PECA RESERVADA: [%c %d]\n", pecaReservada.tipo, pecaReservada.id);
                        
                        // Adiciona uma nova peça para manter a fila cheia
                        if (!filaCheia(&filaPecas)) {
                            enqueue(&filaPecas, gerarPeca());
                        }
                    } else {
                        printf("\n❌ Pilha de reserva cheia! Use uma peça reservada primeiro.\n");
                    }
                } else {
                    printf("\n❌ Nenhuma peça na fila para reservar!\n");
                }
                break;
                
            case 3:
                // Usar peça reservada (pop da pilha)
                if (!pilhaVazia(&pilhaReserva)) {
                    struct Peca pecaUsada = pop(&pilhaReserva);
                    printf("\n>>> PECA RESERVADA USADA: [%c %d]\n", pecaUsada.tipo, pecaUsada.id);
                } else {
                    printf("\n❌ Nenhuma peça na reserva para usar!\n");
                }
                break;
                
            default:
                printf("\n❌ Opção inválida! Tente 0, 1, 2 ou 3.\n");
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
}

/**
 * Inicializa a pilha com valores padrão
 * @param pilha: ponteiro para a pilha a ser inicializada
 */
void inicializarPilha(struct Pilha *pilha) {
    pilha->topo = -1;
    pilha->tamanho = 0;
}

/**
 * Gera uma peça aleatória com tipo e ID único
 * @return: estrutura Peca com tipo aleatório e ID único
 */
struct Peca gerarPeca() {
    struct Peca novaPeca;
    
    // Tipos de peças disponíveis no Tetris
    char tipos[] = {'I', 'O', 'T', 'L'};
    int numTipos = sizeof(tipos) / sizeof(tipos[0]);
    
    // Seleciona tipo aleatório
    novaPeca.tipo = tipos[rand() % numTipos];
    
    // Atribui ID único
    novaPeca.id = contadorId;
    contadorId++;
    
    return novaPeca;
}

/**
 * Preenche a fila com peças iniciais
 * @param fila: ponteiro para a fila a ser preenchida
 */
void preencherFila(struct Fila *fila) {
    while (!filaCheia(fila)) {
        enqueue(fila, gerarPeca());
    }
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
 * Verifica se a pilha está vazia
 * @param pilha: ponteiro para a pilha
 * @return: 1 se vazia, 0 caso contrário
 */
int pilhaVazia(struct Pilha *pilha) {
    return pilha->tamanho == 0;
}

/**
 * Verifica se a pilha está cheia
 * @param pilha: ponteiro para a pilha
 * @return: 1 se cheia, 0 caso contrário
 */
int pilhaCheia(struct Pilha *pilha) {
    return pilha->tamanho == TAMANHO_PILHA;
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
 * Adiciona uma peça ao topo da pilha (push)
 * @param pilha: ponteiro para a pilha
 * @param peca: peça a ser adicionada
 */
void push(struct Pilha *pilha, struct Peca peca) {
    if (pilhaCheia(pilha)) {
        printf("Erro: Pilha cheia!\n");
        return;
    }
    
    pilha->topo++;
    pilha->pecas[pilha->topo] = peca;
    pilha->tamanho++;
}

/**
 * Remove e retorna a peça do topo da pilha (pop)
 * @param pilha: ponteiro para a pilha
 * @return: peça removida do topo
 */
struct Peca pop(struct Pilha *pilha) {
    if (pilhaVazia(pilha)) {
        printf("Erro: Pilha vazia!\n");
        struct Peca pecaVazia = {'?', -1};
        return pecaVazia;
    }
    
    struct Peca pecaRemovida = pilha->pecas[pilha->topo];
    pilha->topo--;
    pilha->tamanho--;
    
    return pecaRemovida;
}

/**
 * Exibe o estado atual da fila e pilha
 * @param fila: ponteiro para a fila
 * @param pilha: ponteiro para a pilha
 */
void exibirEstado(struct Fila *fila, struct Pilha *pilha) {
    printf("--- ESTADO ATUAL DO JOGO ---\n");
    
    // Exibe a fila de peças
    printf("Fila de peças futuras:\n");
    if (filaVazia(fila)) {
        printf("  [ FILA VAZIA ]\n");
    } else {
        printf("  ");
        int indice = fila->frente;
        for (int i = 0; i < fila->tamanho; i++) {
            printf("[%c %d] ", fila->pecas[indice].tipo, fila->pecas[indice].id);
            indice = (indice + 1) % TAMANHO_FILA;
        }
        printf("\n");
    }
    printf("  Pecas na fila: %d/%d\n", fila->tamanho, TAMANHO_FILA);
    
    // Exibe a pilha de reserva
    printf("\nPilha de reserva:\n");
    if (pilhaVazia(pilha)) {
        printf("  [ PILHA VAZIA ]\n");
    } else {
        printf("  (Topo -> Base): ");
        for (int i = pilha->topo; i >= 0; i--) {
            printf("[%c %d] ", pilha->pecas[i].tipo, pilha->pecas[i].id);
        }
        printf("\n");
    }
    printf("  Pecas na reserva: %d/%d\n", pilha->tamanho, TAMANHO_PILHA);
}

/**
 * Exibe o menu de opções disponíveis
 */
void exibirMenu() {
    printf("\n--- OPCOES DE ACAO ---\n");
    printf("1 - Jogar peça (da fila)\n");
    printf("2 - Reservar peça (fila -> pilha)\n");
    printf("3 - Usar peça reservada (da pilha)\n");
    printf("0 - Sair\n");
}