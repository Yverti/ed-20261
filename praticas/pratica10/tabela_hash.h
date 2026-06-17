#ifndef TABELA_HASH_H
#define TABELA_HASH_H

#include <stdbool.h>

/* Tipo exportado (Ponteiro opaco para a estrutura interna) */
typedef struct hash_t* TabelaHash;

/* Cria e inicializa uma tabela hash com o tamanho especificado */
TabelaHash hash_criar(int tamanho);

/* Insere um valor na tabela hash. Retorna true se sucesso. */
bool hash_inserir(TabelaHash th, int valor);

/* Busca um valor na tabela hash. Retorna true se encontrar. */
bool hash_buscar(TabelaHash th, int valor);

/* Remove um valor da tabela hash. Retorna true se o elemento existia e foi removido. */
bool hash_remover(TabelaHash th, int valor);

/* Exibe o conteúdo completo da tabela hash */
void hash_exibir(TabelaHash th);

/* Verifica se a tabela hash está vazia (sem nenhum elemento) */
bool hash_esta_vazia(TabelaHash th);

/* Libera toda a memória alocada pela tabela hash e seus elementos */
void hash_destruir(TabelaHash th);

#endif /* TABELA_HASH_H */