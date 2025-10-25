#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
void trocarPecaFrente(struct Fila *fila, struct Pilha *pilha);
void trocarMultipla(struct Fila *fila, struct Pilha *pilha);

int main() {
    struct Fila filaPecas;
    struct Pilha pilhaReserva;
    int opcao;
    
    // Inicializa o gerador de números aleatórios e as estruturas
    srand(time(NULL));
    inicializarFila(&filaPecas);
    inicializarPilha(&pilhaReserva);
    
    printf("=== TETRIS STACK - SISTEMA ESTRATEGICO AVANCADO ===\n");
    printf("Fila de Pecas Futuras + Pilha de Reserva + Trocas\n\n");
    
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
                
            case 4:
                // Trocar peça da frente da fila com topo da pilha
                trocarPecaFrente(&filaPecas, &pilhaReserva);
                break;
                
            case 5:
                // Troca múltipla entre 3 primeiras da fila e 3 da pilha
                trocarMultipla(&filaPecas, &pilhaReserva);
                break;
                
            default:
                printf("\n❌ Opção inválida! Tente 0-5.\n");
        }
        
    } while(opcao != 0);
    
    return 0;
}

/**
 * Inicializa a fila com valores padrão
 */
void inicializarFila(struct Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
}

/**
 * Inicializa a pilha com valores padrão
 */
void inicializarPilha(struct Pilha *pilha) {
    pilha->topo = -1;
    pilha->tamanho = 0;
}

/**
 * Gera uma peça aleatória com tipo e ID único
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
 */
void preencherFila(struct Fila *fila) {
    while (!filaCheia(fila)) {
        enqueue(fila, gerarPeca());
    }
}

/**
 * Verifica se a fila está vazia
 */
int filaVazia(struct Fila *fila) {
    return fila->tamanho == 0;
}

/**
 * Verifica se a fila está cheia
 */
int filaCheia(struct Fila *fila) {
    return fila->tamanho == TAMANHO_FILA;
}

/**
 * Verifica se a pilha está vazia
 */
int pilhaVazia(struct Pilha *pilha) {
    return pilha->tamanho == 0;
}

/**
 * Verifica se a pilha está cheia
 */
int pilhaCheia(struct Pilha *pilha) {
    return pilha->tamanho == TAMANHO_PILHA;
}

/**
 * Adiciona uma peça ao final da fila (enqueue)
 */
void enqueue(struct Fila *fila, struct Peca peca) {
    if (filaCheia(fila)) {
        printf("Erro: Fila cheia!\n");
        return;
    }
    
    fila->tras = (fila->tras + 1) % TAMANHO_FILA;
    fila->pecas[fila->tras] = peca;
    fila->tamanho++;
}

/**
 * Remove e retorna a peça da frente da fila (dequeue)
 */
struct Peca dequeue(struct Fila *fila) {
    if (filaVazia(fila)) {
        printf("Erro: Fila vazia!\n");
        struct Peca pecaVazia = {'?', -1};
        return pecaVazia;
    }
    
    struct Peca pecaRemovida = fila->pecas[fila->frente];
    fila->frente = (fila->frente + 1) % TAMANHO_FILA;
    fila->tamanho--;
    
    return pecaRemovida;
}

/**
 * Adiciona uma peça ao topo da pilha (push)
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
 * Troca a peça da frente da fila com o topo da pilha
 */
void trocarPecaFrente(struct Fila *fila, struct Pilha *pilha) {
    if (filaVazia(fila) || pilhaVazia(pilha)) {
        printf("\n❌ Operacao impossivel! Fila ou pilha vazia.\n");
        return;
    }
    
    printf("\n🔄 TROCA INDIVIDUAL: Frente da fila <-> Topo da pilha\n");
    
    // Remove peça da frente da fila
    struct Peca pecaFila = dequeue(fila);
    
    // Remove peça do topo da pilha
    struct Peca pecaPilha = pop(pilha);
    
    // Insere as peças nas estruturas opostas
    push(pilha, pecaFila);
    enqueue(fila, pecaPilha);
    
    printf("✅ Troca realizada:\n");
    printf("   Fila recebeu: [%c %d]\n", pecaPilha.tipo, pecaPilha.id);
    printf("   Pilha recebeu: [%c %d]\n", pecaFila.tipo, pecaFila.id);
}

/**
 * Troca múltipla: 3 primeiras da fila com 3 da pilha
 */
void trocarMultipla(struct Fila *fila, struct Pilha *pilha) {
    if (fila->tamanho < 3 || pilha->tamanho < 3) {
        printf("\n❌ Operacao impossivel! Necessario 3 peças em ambas estruturas.\n");
        printf("   Fila: %d/3 | Pilha: %d/3\n", fila->tamanho, pilha->tamanho);
        return;
    }
    
    printf("\n🔄 TROCA MULTIPLA: 3 primeiras da fila <-> 3 da pilha\n");
    
    // Arrays temporários para armazenar as peças
    struct Peca tempFila[3];
    struct Peca tempPilha[3];
    
    // Remove 3 peças da frente da fila
    for (int i = 0; i < 3; i++) {
        tempFila[i] = dequeue(fila);
    }
    
    // Remove 3 peças do topo da pilha
    for (int i = 0; i < 3; i++) {
        tempPilha[i] = pop(pilha);
    }
    
    // Insere as peças da pilha na fila (na ordem original)
    for (int i = 0; i < 3; i++) {
        enqueue(fila, tempPilha[i]);
    }
    
    // Insere as peças da fila na pilha (na ordem inversa para manter LIFO)
    for (int i = 2; i >= 0; i--) {
        push(pilha, tempFila[i]);
    }
    
    printf("✅ Troca multipla realizada com sucesso!\n");
    printf("   Fila recebeu: ");
    for (int i = 0; i < 3; i++) {
        printf("[%c %d] ", tempPilha[i].tipo, tempPilha[i].id);
    }
    printf("\n   Pilha recebeu: ");
    for (int i = 0; i < 3; i++) {
        printf("[%c %d] ", tempFila[i].tipo, tempFila[i].id);
    }
    printf("\n");
}

/**
 * Exibe o estado atual da fila e pilha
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
    printf("\n--- OPCOES ESTRATEGICAS ---\n");
    printf("1 - Jogar peça da frente da fila\n");
    printf("2 - Enviar peça da fila para a pilha de reserva\n");
    printf("3 - Usar peça da pilha de reserva\n");
    printf("4 - Trocar peça da frente da fila com o topo da pilha\n");
    printf("5 - Trocar os 3 primeiros da fila com as 3 peças da pilha\n");
    printf("0 - Sair\n");
}