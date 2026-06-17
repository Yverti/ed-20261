#include <stdio.h>
#include "arvore_binaria.h"

int main() {
    printf("Iniciando testes da Arvore Binaria...\n\n");

    // 1. Criar a árvore
    Arvore minha_arvore = arvore_criar();
    if (minha_arvore == NULL) {
        printf("Erro ao criar a arvore.\n");
        return 1;
    }

    printf("Arvore esta vazia? %s\n", arvore_esta_vazia(minha_arvore) ? "Sim" : "Nao");

    // 2. Inserir elementos
    // Vamos criar a seguinte estrutura:
    //        50
    //      /    \
    //    30      70
    //   /  \    /  \
    //  20  40  60  80
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int num_valores = sizeof(valores) / sizeof(valores[0]);

    printf("\nInserindo valores: ");
    for (int i = 0; i < num_valores; i++) {
        printf("%d ", valores[i]);
        arvore_inserir(minha_arvore, valores[i]);
    }
    printf("\n");

    printf("Arvore esta vazia? %s\n\n", arvore_esta_vazia(minha_arvore) ? "Sim" : "Nao");

    // 3. Exibir nos diferentes percursos
    printf("--- Percursos ---\n");
    
    printf("Pre-ordem (Raiz, Esquerda, Direita): \n");
    arvore_exibir_pre_ordem(minha_arvore);
    // Esperado: 50 30 20 40 70 60 80
    
    printf("\nEm-ordem (Esquerda, Raiz, Direita): \n");
    arvore_exibir_em_ordem(minha_arvore);
    // Esperado: 20 30 40 50 60 70 80 (Valores ordenados)
    
    printf("\nPos-ordem (Esquerda, Direita, Raiz): \n");
    arvore_exibir_pos_ordem(minha_arvore);
    // Esperado: 20 40 30 60 80 70 50

    // 4. Destruir e liberar memória
    printf("\nDestruindo a arvore...\n");
    arvore_destruir(minha_arvore);
    printf("Memoria liberada com sucesso!\n");

    return 0;
}