/*
 * ============================================================
 *  COMPARATIVO: BUSCA LINEAR vs BUSCA BINÁRIA
 * ============================================================
 *  Complexidade teórica:
 *    Busca Linear  → O(n)       | pior caso: percorre todos os n elementos
 *    Busca Binária → O(log₂ n)  | pior caso: log₂(100000) ≈ 17 comparações
 * ============================================================
 */

#include <stdio.h>
#include <time.h>

#define TAMANHO 100000

/* ============================================================
 *  BUSCA LINEAR
 *  Estratégia: percorre elemento por elemento do índice 0 até n-1
 *  Cada iteração = 1 comparação
 * ============================================================ */
int busca_linear(int vetor[], int tamanho, int valor_procurado, int *comparacoes) {
    *comparacoes = 0;

    for (int i = 0; i < tamanho; i++) {
        (*comparacoes)++;                        /* conta CADA comparação */
        if (vetor[i] == valor_procurado) {
            return i;                            /* encontrado: retorna índice */
        }
    }

    return -1;                                   /* não encontrado */
}

/* ============================================================
 *  BUSCA BINÁRIA
 *  Estratégia: divide o espaço de busca ao meio a cada passo
 *  Requer vetor ORDENADO (pré-condição obrigatória)
 *  Cada iteração = 1 comparação de igualdade + 1 de direção = contamos 1 ciclo
 * ============================================================ */
int busca_binaria(int vetor[], int tamanho, int valor_procurado, int *comparacoes) {
    *comparacoes = 0;
    int inicio = 0;
    int fim     = tamanho - 1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;  /* evita overflow vs (i+f)/2 */

        (*comparacoes)++;                        /* comparação: vetor[meio] == valor? */
        if (vetor[meio] == valor_procurado) {
            return meio;
        }

        (*comparacoes)++;                        /* comparação: qual metade descartar? */
        if (valor_procurado < vetor[meio]) {
            fim   = meio - 1;                    /* descarta metade direita */
        } else {
            inicio = meio + 1;                   /* descarta metade esquerda */
        }
    }

    return -1;
}

/* ============================================================
 *  MAIN
 * ============================================================ */
int main(void) {

    /* --- 1. Gera vetor ordenado de 100.000 elementos (0, 1, 2, ..., 99999) --- */
    static int vetor[TAMANHO];
    for (int i = 0; i < TAMANHO; i++) {
        vetor[i] = i;
    }

    /* --- 2. Alvo: último elemento (pior caso garantido para a busca linear) --- */
    int alvo = vetor[TAMANHO - 1];              /* valor = 99999 */

    int    comparacoes;
    int    posicao;
    double tempo_ms;
    clock_t t_inicio, t_fim;

    printf("============================================================\n");
    printf("  COMPARATIVO DE BUSCA — vetor de %d elementos\n", TAMANHO);
    printf("  Elemento buscado: %d (índice %d — pior caso)\n", alvo, TAMANHO - 1);
    printf("============================================================\n\n");

    /* ---- BUSCA LINEAR ---- */
    t_inicio = clock();
    posicao  = busca_linear(vetor, TAMANHO, alvo, &comparacoes);
    t_fim    = clock();
    tempo_ms = ((double)(t_fim - t_inicio) / CLOCKS_PER_SEC) * 1000.0;

    printf("[BUSCA LINEAR]\n");
    printf("  Posição encontrada : %d\n", posicao);
    printf("  Comparações reais  : %d\n", comparacoes);
    printf("  Tempo decorrido    : %.4f ms\n", tempo_ms);
    printf("  Complexidade       : O(n) → esperado ~%d comparações\n\n", TAMANHO);

    /* ---- BUSCA BINÁRIA ---- */
    t_inicio = clock();
    posicao  = busca_binaria(vetor, TAMANHO, alvo, &comparacoes);
    t_fim    = clock();
    tempo_ms = ((double)(t_fim - t_inicio) / CLOCKS_PER_SEC) * 1000.0;

    printf("[BUSCA BINÁRIA]\n");
    printf("  Posição encontrada : %d\n", posicao);
    printf("  Comparações reais  : %d\n", comparacoes);
    printf("  Tempo decorrido    : %.4f ms\n", tempo_ms);
    printf("  Complexidade       : O(log₂ n) → esperado ~17 comparações\n\n");

    /* ---- RESUMO ---- */
    printf("============================================================\n");
    printf("  RESUMO\n");
    printf("============================================================\n");
    printf("  Algoritmo    | Comparações | Tempo (ms)\n");
    printf("  -------------|-------------|------------\n");

    /* Roda de novo só para capturar os dois valores no mesmo bloco de print */
    int cmp_lin, cmp_bin;
    double t_lin, t_bin;

    t_inicio = clock();
    busca_linear(vetor, TAMANHO, alvo, &cmp_lin);
    t_fim  = clock();
    t_lin  = ((double)(t_fim - t_inicio) / CLOCKS_PER_SEC) * 1000.0;

    t_inicio = clock();
    busca_binaria(vetor, TAMANHO, alvo, &cmp_bin);
    t_fim  = clock();
    t_bin  = ((double)(t_fim - t_inicio) / CLOCKS_PER_SEC) * 1000.0;

    printf("  Linear       | %11d | %.4f\n", cmp_lin, t_lin);
    printf("  Binária      | %11d | %.4f\n", cmp_bin, t_bin);
    printf("  -------------|-------------|------------\n");
    printf("  Razão (lin/bin comparações): %dx mais comparações na linear\n",
           cmp_lin / (cmp_bin > 0 ? cmp_bin : 1));
    printf("============================================================\n");

    return 0;
}
