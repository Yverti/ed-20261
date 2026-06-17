#include <stdio.h>
#include <stdlib.h>
#include "tabela_hash.h"

/* Estrutura interna do nó da lista encadeada */
typedef struct no_t {
    int valor;
    struct no_t* proximo;
} No;

/* Estrutura interna da tabela hash */
struct hash_t {
    No** tabela;  // Vetor de ponteiros para os nós (listas encadeadas)
    int tamanho;  // Tamanho do vetor da tabela
};

/* Função Hash interna (privada) */
static int funcao_hash(int valor, int tamanho) {
    // Retorna o valor absoluto para evitar índices negativos
    int indice = valor % tamanho;
    return (indice < 0) ? -indice : indice;
}

TabelaHash hash_criar(int tamanho) {
    if (tamanho <= 0) return NULL;

    TabelaHash th = (TabelaHash)malloc(sizeof(struct hash_t));
    if (th == NULL) return NULL;

    th->tamanho = tamanho;
    th->tabela = (No**)malloc(tamanho * sizeof(No*));
    if (th->tabela == NULL) {
        free(th);
        return NULL;
    }

    // Inicializa todas as posições da tabela com NULL (listas vazias)
    for (int i = 0; i < tamanho; i++) {
        th->tabela[i] = NULL;
    }

    return th;
}

bool hash_inserir(TabelaHash th, int valor) {
    if (th == NULL) return false;

    int indice = funcao_hash(valor, th->tamanho);

    // Cria o novo nó
    No* novo_no = (No*)malloc(sizeof(No));
    if (novo_no == NULL) return false;
    
    novo_no->valor = valor;
    // Insere no início da lista encadeada (O(1))
    novo_no->proximo = th->tabela[indice];
    th->tabela[indice] = novo_no;

    return true;
}

bool hash_buscar(TabelaHash th, int valor) {
    if (th == NULL) return false;

    int indice = funcao_hash(valor, th->tamanho);
    No* atual = th->tabela[indice];

    // Percorre a lista encadeada no índice calculado
    while (atual != NULL) {
        if (atual->valor == valor) {
            return true; // Encontrou
        }
        atual = atual->proximo;
    }

    return false; // Não encontrou
}

bool hash_remover(TabelaHash th, int valor) {
    if (th == NULL) return false;

    int indice = funcao_hash(valor, th->tamanho);
    No* atual = th->tabela[indice];
    No* anterior = NULL;

    while (atual != NULL) {
        if (atual->valor == valor) {
            // Se for o primeiro nó da lista
            if (anterior == NULL) {
                th->tabela[indice] = atual->proximo;
            } else {
                // Se estiver no meio ou no fim
                anterior->proximo = atual->proximo;
            }
            free(atual);
            return true; // Removido com sucesso
        }
        anterior = atual;
        atual = atual->proximo;
    }

    return false; // Valor não encontrado
}

void hash_exibir(TabelaHash th) {
    if (th == NULL) return;

    printf("\n--- Tabela Hash ---\n");
    for (int i = 0; i < th->tamanho; i++) {
        printf("[%d]: ", i);
        No* atual = th->tabela[i];
        while (atual != NULL) {
            printf("%d -> ", atual->valor);
            atual = atual->proximo;
        }
        printf("NULL\n");
    }
    printf("-------------------\n");
}

bool hash_esta_vazia(TabelaHash th) {
    if (th == NULL) return true;

    for (int i = 0; i < th->tamanho; i++) {
        if (th->tabela[i] != NULL) {
            return false; // Achou pelo menos um elemento
        }
    }
    return true;
}

void hash_destruir(TabelaHash th) {
    if (th == NULL) return;

    for (int i = 0; i < th->tamanho; i++) {
        No* atual = th->tabela[i];
        while (atual != NULL) {
            No* temp = atual;
            atual = atual->proximo;
            free(temp); // Libera cada nó da lista encadeada
        }
    }
    
    free(th->tabela); // Libera o vetor de ponteiros
    free(th);         // Libera a estrutura principal da tabela hash
}