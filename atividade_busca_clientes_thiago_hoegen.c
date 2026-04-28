/*
 * ============================================================
 *  Atividade: Busca Sequencial em Cadastro de Clientes
 *  Aluno    : Thiago Hoegen
 *  Curso    : Análise e Desenvolvimento de Sistemas — UniSENAI
 * ============================================================
 *  Conceitos praticados:
 *    - #define   : constante para o tamanho do vetor
 *    - struct    : agrupa campos relacionados em um único tipo
 *    - vetor de structs : lista de clientes em memória
 *    - busca sequencial : verifica um cliente por vez
 *    - strcmp()  : compara duas strings (retorna 0 se iguais)
 *    - retorno -1: convenção para "não encontrado"
 * ============================================================
 */

#include <stdio.h>
#include <string.h>   /* strcmp() */

/* ============================================================
 *  1. Constante que representa a quantidade de clientes
 * ============================================================ */
#define TOTAL_CLIENTES 6

/* ============================================================
 *  2. Struct Cliente (base: codigo + nome)
 *     Desafio: telefone adicionado ao final
 * ============================================================ */
typedef struct {
    int  codigo;
    char nome[50];
    char telefone[20];   /* Desafio extra */
} Cliente;

/* ============================================================
 *  4. Busca por código
 *     Percorre o vetor comparando cliente.codigo com o buscado.
 *     Retorna: índice se encontrar, -1 se não encontrar.
 * ============================================================ */
int buscar_cliente_por_codigo(Cliente clientes[], int tamanho, int codigo) {
    for (int i = 0; i < tamanho; i++) {
        if (clientes[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

/* ============================================================
 *  5. Busca por nome
 *     strcmp(a, b) retorna 0 quando as strings são idênticas.
 *     Retorna: índice se encontrar, -1 se não encontrar.
 * ============================================================ */
int buscar_cliente_por_nome(Cliente clientes[], int tamanho, char nome[]) {
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(clientes[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

/* ============================================================
 *  Desafio — Busca por telefone
 *     Mesma lógica da busca por nome: strcmp para comparar.
 *     Retorna: índice se encontrar, -1 se não encontrar.
 * ============================================================ */
int buscar_cliente_por_telefone(Cliente clientes[], int tamanho, char telefone[]) {
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(clientes[i].telefone, telefone) == 0) {
            return i;
        }
    }
    return -1;
}

/* ============================================================
 *  MAIN
 * ============================================================ */
int main(void) {

    /* 3. Vetor com os 6 clientes exatos do enunciado */
    Cliente clientes[TOTAL_CLIENTES] = {
        {101, "Ana",     "99999-1111"},
        {205, "Bruno",   "98888-2222"},
        {310, "Carla",   "97777-3333"},
        {412, "Diego",   "96666-4444"},
        {578, "Eduarda", "95555-5555"},
        {699, "Felipe",  "94444-6666"}
    };

    int posicao;

    printf("============================================================\n");
    printf("  Sistema de Busca de Clientes\n");
    printf("============================================================\n\n");

    /* ----------------------------------------------------------
     *  BUSCA POR CÓDIGO
     * ---------------------------------------------------------- */
    printf("--- Busca por Codigo ---\n\n");

    /* código 412 → deve encontrar Diego */
    posicao = buscar_cliente_por_codigo(clientes, TOTAL_CLIENTES, 412);
    if (posicao != -1) {
        printf("Cliente encontrado por codigo: %s\n", clientes[posicao].nome);
    } else {
        printf("Cliente nao encontrado pelo codigo informado.\n");
    }

    /* código 999 → não existe */
    posicao = buscar_cliente_por_codigo(clientes, TOTAL_CLIENTES, 999);
    if (posicao != -1) {
        printf("Cliente encontrado por codigo: %s\n", clientes[posicao].nome);
    } else {
        printf("Cliente nao encontrado pelo codigo informado.\n");
    }

    /* ----------------------------------------------------------
     *  BUSCA POR NOME
     * ---------------------------------------------------------- */
    printf("\n--- Busca por Nome ---\n\n");

    /* nome "Carla" → deve encontrar código 310 */
    posicao = buscar_cliente_por_nome(clientes, TOTAL_CLIENTES, "Carla");
    if (posicao != -1) {
        printf("Cliente encontrado por nome: codigo %d\n", clientes[posicao].codigo);
    } else {
        printf("Cliente nao encontrado pelo nome informado.\n");
    }

    /* nome "Marcos" → não existe */
    posicao = buscar_cliente_por_nome(clientes, TOTAL_CLIENTES, "Marcos");
    if (posicao != -1) {
        printf("Cliente encontrado por nome: codigo %d\n", clientes[posicao].codigo);
    } else {
        printf("Cliente nao encontrado pelo nome informado.\n");
    }

    /* ----------------------------------------------------------
     *  DESAFIO — Busca por telefone
     * ---------------------------------------------------------- */
    printf("\n--- Busca por Telefone (Desafio) ---\n\n");

    /* telefone existente */
    posicao = buscar_cliente_por_telefone(clientes, TOTAL_CLIENTES, "95555-5555");
    if (posicao != -1) {
        printf("Cliente encontrado por telefone: %s (codigo %d)\n",
               clientes[posicao].nome, clientes[posicao].codigo);
    } else {
        printf("Cliente nao encontrado pelo telefone informado.\n");
    }

    /* telefone inexistente */
    posicao = buscar_cliente_por_telefone(clientes, TOTAL_CLIENTES, "00000-0000");
    if (posicao != -1) {
        printf("Cliente encontrado por telefone: %s (codigo %d)\n",
               clientes[posicao].nome, clientes[posicao].codigo);
    } else {
        printf("Cliente nao encontrado pelo telefone informado.\n");
    }

    printf("\n============================================================\n");
    printf("  Fim do programa.\n");
    printf("============================================================\n");

    return 0;
}
