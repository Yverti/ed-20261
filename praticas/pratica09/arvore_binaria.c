#include <stdio.h>
#include <stdlib.h>
#include "arvore_binaria.h"

// Struct interna para os nós
typedef struct no_t {
    int valor;
    struct no_t* esquerda;
    struct no_t* direita;
} no_t;

// Struct da árvore apontando para a raiz
struct arvore_t {
    no_t* raiz;
};

// ==========================================
// FUNÇÕES AUXILIARES (Uso interno)
// ==========================================

static no_t* criar_no(int valor) {
    no_t* novo_no = (no_t*)malloc(sizeof(no_t));
    if (novo_no != NULL) {
        novo_no->valor = valor;
        novo_no->esquerda = NULL;
        novo_no->direita = NULL;
    }
    return novo_no;
}

static no_t* inserir_no(no_t* raiz, int valor, bool* inseriu) {
    if (raiz == NULL) {
        *inseriu = true;
        return criar_no(valor);
    }
    
    // Inserção estilo Árvore Binária de Busca (BST)
    if (valor < raiz->valor) {
        raiz->esquerda = inserir_no(raiz->esquerda, valor, inseriu);
    } else if (valor > raiz->valor) {
        raiz->direita = inserir_no(raiz->direita, valor, inseriu);
    } else {
        *inseriu = false; // Valor já existe, não insere duplicatas
    }
    
    return raiz;
}

static void exibir_pre_ordem(no_t* raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->valor);
        exibir_pre_ordem(raiz->esquerda);
        exibir_pre_ordem(raiz->direita);
    }
}

static void exibir_em_ordem(no_t* raiz) {
    if (raiz != NULL) {
        exibir_em_ordem(raiz->esquerda);
        printf("%d ", raiz->valor);
        exibir_em_ordem(raiz->direita);
    }
}

static void exibir_pos_ordem(no_t* raiz) {
    if (raiz != NULL) {
        exibir_pos_ordem(raiz->esquerda);
        exibir_pos_ordem(raiz->direita);
        printf("%d ", raiz->valor);
    }
}

static void destruir_nos(no_t* raiz) {
    if (raiz != NULL) {
        destruir_nos(raiz->esquerda);
        destruir_nos(raiz->direita);
        free(raiz);
    }
}

// ==========================================
// IMPLEMENTAÇÃO DO TDA
// ==========================================

Arvore arvore_criar() {
    Arvore arvore = (Arvore)malloc(sizeof(struct arvore_t));
    if (arvore != NULL) {
        arvore->raiz = NULL;
    }
    return arvore;
}

bool arvore_inserir(Arvore arvore, int valor) {
    if (arvore == NULL) return false;
    
    bool inseriu = false;
    arvore->raiz = inserir_no(arvore->raiz, valor, &inseriu);
    return inseriu;
}

void arvore_exibir_pre_ordem(Arvore arvore) {
    if (arvore != NULL) {
        exibir_pre_ordem(arvore->raiz);
        printf("\n");
    }
}

void arvore_exibir_em_ordem(Arvore arvore) {
    if (arvore != NULL) {
        exibir_em_ordem(arvore->raiz);
        printf("\n");
    }
}

void arvore_exibir_pos_ordem(Arvore arvore) {
    if (arvore != NULL) {
        exibir_pos_ordem(arvore->raiz);
        printf("\n");
    }
}

bool arvore_esta_vazia(Arvore arvore) {
    if (arvore == NULL) return true;
    return arvore->raiz == NULL;
}

void arvore_destruir(Arvore arvore) {
    if (arvore != NULL) {
        destruir_nos(arvore->raiz);
        free(arvore);
    }
}