/*
 * ============================================================
 *  Atividade: Busca de Clientes em C
 *  Aluno    : Thiago Hoegen
 *  Curso    : Análise e Desenvolvimento de Sistemas — UniSENAI
 * ============================================================
 *  Conceitos praticados:
 *    - struct: agrupa campos relacionados em um único tipo
 *    - vetor de structs: lista de clientes em memória
 *    - busca sequencial: percorre posição a posição até achar
 *    - strcmp(): compara duas strings em C (retorna 0 se iguais)
 *    - retorno -1: convenção para "não encontrado"
 * ============================================================
 */

#include <stdio.h>
#include <string.h>   /* strcmp() */

/* ============================================================
 *  ETAPA 4 — Struct Cliente com telefone incluído
 * ============================================================ */
typedef struct {
    int  codigo;
    char nome[50];
    char telefone[20];
} Cliente;

/* ============================================================
 *  ETAPA 1 — Busca por código
 *  Percorre o vetor comparando cliente.codigo com o valor buscado.
 *  Retorna: índice da posição se encontrar, -1 se não encontrar.
 * ============================================================ */
int buscar_cliente_por_codigo(Cliente clientes[], int tamanho, int codigo) {
    for (int i = 0; i < tamanho; i++) {
        if (clientes[i].codigo == codigo) {
            return i;   /* encontrado: devolve a posição */
        }
    }
    return -1;          /* não encontrado */
}

/* ============================================================
 *  ETAPA 1 — Busca por nome
 *  strcmp(a, b) retorna 0 quando as strings são idênticas.
 *  Retorna: índice da posição se encontrar, -1 se não encontrar.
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
 *  ETAPA 5 — Busca por telefone (desafio)
 *  Mesma lógica da busca por nome: strcmp para comparar strings.
 *  Retorna: índice da posição se encontrar, -1 se não encontrar.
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
 *  Função auxiliar: imprime os dados completos de um cliente
 * ============================================================ */
void imprimir_cliente(Cliente c) {
    printf("  Codigo   : %d\n",  c.codigo);
    printf("  Nome     : %s\n",  c.nome);
    printf("  Telefone : %s\n",  c.telefone);
}

/* ============================================================
 *  MAIN — Testes de todas as etapas
 * ============================================================ */
int main(void) {

    /* Cadastro de clientes (Etapa 4: telefone incluído) */
    Cliente clientes[] = {
        {101, "Ana",     "99999-1111"},
        {205, "Bruno",   "98888-2222"},
        {312, "Carla",   "97777-3333"},
        {418, "Diego",   "96666-4444"},
        {520, "Eliane",  "95555-5555"},
        {601, "Felipe",  "94444-6666"},
        {715, "Gabriela","93333-7777"},
        {803, "Henrique","92222-8888"}
    };

    int tamanho = sizeof(clientes) / sizeof(clientes[0]);
    int posicao;

    printf("============================================================\n");
    printf("  CADASTRO: %d clientes registrados\n", tamanho);
    printf("============================================================\n\n");

    /* ----------------------------------------------------------
     *  ETAPA 2 — Testes de busca por CÓDIGO
     * ---------------------------------------------------------- */
    printf("------------------------------------------------------------\n");
    printf("  BUSCA POR CÓDIGO\n");
    printf("------------------------------------------------------------\n");

    int codigos_teste[] = {101, 205, 699, 999};
    int qtd_codigos = sizeof(codigos_teste) / sizeof(codigos_teste[0]);

    for (int i = 0; i < qtd_codigos; i++) {
        int cod = codigos_teste[i];
        posicao = buscar_cliente_por_codigo(clientes, tamanho, cod);

        printf("\nBuscando codigo %d:\n", cod);
        if (posicao != -1) {
            printf("  Cliente encontrado na posicao %d:\n", posicao);
            imprimir_cliente(clientes[posicao]);
        } else {
            /* Etapa 3: mensagem de não encontrado */
            printf("  Cliente nao encontrado pelo codigo informado.\n");
        }
    }

    /* ----------------------------------------------------------
     *  ETAPA 2 — Testes de busca por NOME
     * ---------------------------------------------------------- */
    printf("\n------------------------------------------------------------\n");
    printf("  BUSCA POR NOME\n");
    printf("------------------------------------------------------------\n");

    char *nomes_teste[] = {"Ana", "Carla", "Felipe", "Marcos"};
    int qtd_nomes = 4;

    for (int i = 0; i < qtd_nomes; i++) {
        posicao = buscar_cliente_por_nome(clientes, tamanho, nomes_teste[i]);

        printf("\nBuscando nome \"%s\":\n", nomes_teste[i]);
        if (posicao != -1) {
            printf("  Cliente encontrado na posicao %d:\n", posicao);
            imprimir_cliente(clientes[posicao]);
        } else {
            /* Etapa 3: mensagem de não encontrado */
            printf("  Cliente nao encontrado pelo nome informado.\n");
        }
    }

    /* ----------------------------------------------------------
     *  ETAPA 5 — Testes de busca por TELEFONE (desafio)
     * ---------------------------------------------------------- */
    printf("\n------------------------------------------------------------\n");
    printf("  BUSCA POR TELEFONE (Desafio)\n");
    printf("------------------------------------------------------------\n");

    char *telefones_teste[] = {"97777-3333", "92222-8888", "00000-0000"};
    int qtd_telefones = 3;

    for (int i = 0; i < qtd_telefones; i++) {
        posicao = buscar_cliente_por_telefone(clientes, tamanho, telefones_teste[i]);

        printf("\nBuscando telefone \"%s\":\n", telefones_teste[i]);
        if (posicao != -1) {
            printf("  Cliente encontrado na posicao %d:\n", posicao);
            imprimir_cliente(clientes[posicao]);
        } else {
            printf("  Cliente nao encontrado pelo telefone informado.\n");
        }
    }

    printf("\n============================================================\n");
    printf("  Fim da atividade.\n");
    printf("============================================================\n");

    return 0;
}
