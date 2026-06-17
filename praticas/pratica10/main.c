#include <stdio.h>
#include "tabela_hash.h"

int main() {
    // Cria uma tabela com tamanho 5 (tamanho pequeno para forçar colisões mais fácil)
    TabelaHash minha_tabela = hash_criar(5);
    
    if (minha_tabela == NULL) {
        printf("Erro ao criar a tabela hash.\n");
        return 1;
    }

    printf("Tabela esta vazia? %s\n", hash_esta_vazia(minha_tabela) ? "Sim" : "Nao");

    // Inserindo valores (alguns devem colidir e ir para o mesmo índice)
    // 10 % 5 = 0 | 15 % 5 = 0 | 7 % 5 = 2 | 22 % 5 = 2 | 14 % 5 = 4
    printf("\nInserindo valores: 10, 15, 7, 22, 14...\n");
    hash_inserir(minha_tabela, 10);
    hash_inserir(minha_tabela, 15);
    hash_inserir(minha_tabela, 7);
    hash_inserir(minha_tabela, 22);
    hash_inserir(minha_tabela, 14);

    hash_exibir(minha_tabela);
    printf("Tabela esta vazia? %s\n", hash_esta_vazia(minha_tabela) ? "Sim" : "Nao");

    // Testando a busca
    printf("\nBusca pelo valor 15: %s\n", hash_buscar(minha_tabela, 15) ? "Encontrado" : "Nao encontrado");
    printf("Busca pelo valor 99: %s\n", hash_buscar(minha_tabela, 99) ? "Encontrado" : "Nao encontrado");

    // Testando a remoção
    printf("\nRemovendo o valor 15 (inicio da lista no indice 0)...\n");
    hash_remover(minha_tabela, 15);
    
    printf("Removendo o valor 7 (fim da lista no indice 2)...\n");
    hash_remover(minha_tabela, 7);

    hash_exibir(minha_tabela);

    // Destruindo a tabela para liberar a memória
    printf("\nDestruindo a tabela hash...\n");
    hash_destruir(minha_tabela);
    printf("Tabela destruida com sucesso!\n");

    return 0;
}