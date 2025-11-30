#include <stdio.h>
#include <stdlib.h> // Necessário para a função malloc() e free()
#include <string.h> // Necessário para a função strcpy()

// Define o tamanho máximo para o nome da sala.
#define MAX_NOME 50

// -----------------------------------------------------------
// Definição da Struct Sala
// Representa um cômodo (nó) na árvore binária.
// -----------------------------------------------------------
typedef struct Sala {
    char nome[MAX_NOME];    // Nome do cômodo (ex: Hall, Cozinha)
    struct Sala *esquerda;  // Ponteiro para o caminho da esquerda (filho esquerdo)
    struct Sala *direita;   // Ponteiro para o caminho da direita (filho direito)
} Sala;


// -----------------------------------------------------------
// Função criarSala()
// Cria, de forma dinâmica, uma nova sala (nó da árvore) com um nome especificado.
// -----------------------------------------------------------
Sala* criarSala(const char *nome) {
    // Aloca dinamicamente memória para uma nova Sala.
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    
    // Verifica se a alocação foi bem-sucedida.
    if (novaSala == NULL) {
        printf("Erro na alocação de memória!\n");
        exit(1); // Encerra o programa em caso de falha crítica.
    }
    
    // Copia o nome fornecido para o campo nome da nova sala.
    strcpy(novaSala->nome, nome);
    
    // Inicializa os ponteiros dos caminhos como NULL (sem saídas iniciais).
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}


// -----------------------------------------------------------
// Função explorarSalas()
// Permite a navegação interativa do jogador pela árvore binária.
// -----------------------------------------------------------
void explorarSalas(Sala *salaAtual) {
    char escolha;

    // O loop continua enquanto o jogador estiver em uma sala válida.
    while (salaAtual != NULL) {
        // Exibe o nome da sala atual para o jogador.
        printf("\nVocê está no(a): **%s**\n", salaAtual->nome);

        // Verifica se é um nó-folha (sala sem caminhos).
        if (salaAtual->esquerda == NULL && salaAtual->direita == NULL) {
            printf("\n--- Você chegou a um beco sem saída! --- \n");
            printf("Fim da exploração.\n");
            break; // Sai do loop.
        }

        // Guia o usuário na escolha do caminho.
        printf("Escolha o caminho (e=Esquerda / d=Direita / s=Sair da exploração): ");
        // O espaço antes de %c ajuda a limpar o buffer de entrada.
        scanf(" %c", &escolha); 

        // Converte a escolha para minúscula para facilitar a comparação.
        if (escolha >= 'A' && escolha <= 'Z') {
            escolha += 32;
        }

        if (escolha == 'e') {
            // Se o caminho da esquerda existir, move para a próxima sala.
            if (salaAtual->esquerda != NULL) {
                printf("Caminhando para a Esquerda...\n");
                salaAtual = salaAtual->esquerda;
            } else {
                printf("Não há caminho à esquerda neste cômodo. Tente ir para a direita.\n");
            }
        } 
        else if (escolha == 'd') {
            // Se o caminho da direita existir, move para a próxima sala.
            if (salaAtual->direita != NULL) {
                printf("Caminhando para a Direita...\n");
                salaAtual = salaAtual->direita;
            } else {
                printf("Não há caminho à direita neste cômodo. Tente ir para a esquerda.\n");
            }
        } 
        else if (escolha == 's') {
            printf("\nExploração encerrada pelo jogador.\n");
            break;
        } 
        else {
            printf("Opção inválida. Use 'e' para esquerda, 'd' para direita ou 's' para sair.\n");
        }
    }
}


// -----------------------------------------------------------
// Função liberarMapa()
// Libera a memória alocada dinamicamente, evitando vazamentos.
// -----------------------------------------------------------
void liberarMapa(Sala *raiz) {
    if (raiz == NULL) {
        return;
    }
    // Libera recursivamente os filhos antes de liberar o pai (Post-order traversal).
    liberarMapa(raiz->esquerda);
    liberarMapa(raiz->direita);
    
    // Libera a memória da sala atual.
    // printf("Liberando: %s\n", raiz->nome); // Opcional: para rastrear a liberação.
    free(raiz);
}


// -----------------------------------------------------------
// Função principal (main())
// Monta o mapa inicial da mansão (a árvore binária) e inicia a exploração.
// -----------------------------------------------------------
int main() {
    // Declaração do ponteiro que será a raiz da árvore (Hall de entrada).
    Sala *hallEntrada = NULL;

    // ==============================================================
    // Montagem manual da Árvore Binária (Mapa da Mansão)
    // O mapa é criado de modo automático pela função main().
    // 
    // ==============================================================
    
    // Nível 0 (Raiz)
    hallEntrada = criarSala("Hall de Entrada");
    
    // Nível 1
    hallEntrada->esquerda = criarSala("Sala de Estar");
    hallEntrada->direita = criarSala("Cozinha");
    
    // Nível 2
    hallEntrada->esquerda->esquerda = criarSala("Biblioteca"); // Folha
    hallEntrada->esquerda->direita = criarSala("Quarto Principal");
    
    // Nível 3
    hallEntrada->esquerda->direita->esquerda = criarSala("Banheiro"); // Folha
    hallEntrada->esquerda->direita->direita = criarSala("Jardim"); // Folha

    // --------------------------------------------------------------
    
    printf("==================================================\n");
    printf("   BEM-VINDO(A) ao Detective Quest - Mapa da Mansão\n");
    printf("==================================================\n");

    // Inicia a exploração a partir da raiz da árvore.
    explorarSalas(hallEntrada);
    
    printf("\nSistema de mapa encerrado.\n");

    // Libera toda a memória alocada dinamicamente antes de sair.
    liberarMapa(hallEntrada);
    
    return 0;
}