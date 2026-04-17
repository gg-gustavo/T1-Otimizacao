/*
 * comprimidos.c
 *
 * Problema: Lista de Remédios via Programação Linear
 * Objetivo: minimizar o custo total de comprimidos comprados,
 *           garantindo necessidades mínimas de componentes ativos
 *           e respeitando limites de componentes restritos (ex: lactose).
 *
 * Formato de entrada (stdin):
 *   c p
 *   q1 q2 ... qc          (necessidades mínimas; 0 = sem restrição de mínimo)
 *   p linhas: r1 r2 ... rc v   (composição do comprimido + preço)
 *   k                     (número de restrições de limite superior)
 *   k linhas: f l         (índice do componente 1-based, limite máximo)
 *
 * Análise de Inviabilidade:
 *   O problema é INVIÁVEL nas seguintes condições:
 *
 *   1) Componente necessário sem fonte: se q[i] > 0 mas r[j][i] == 0
 *      para TODO comprimido j, então não há como atender a necessidade
 *      mínima do componente i.
 *
 *   2) Necessidade mínima supera o limite máximo: se para algum
 *      componente i temos q[i] > 0 e existe uma restrição de limite
 *      l[i] com l[i] < q[i], o problema é inviável pois não é possível
 *      satisfazer simultaneamente a necessidade mínima e o teto máximo.
 *
 *   3) Inviabilidade combinatorial: mesmo que cada componente
 *      individualmente tenha fonte, pode não existir combinação
 *      de comprimidos que satisfaça TODAS as restrições
 *      simultaneamente (detectado pelo lp_solve no momento da resolução).
 *
 *   Este programa gera o modelo .lp; a detecção formal de inviabilidade
 *   é delegada ao solver lp_solve.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_COMP  500   /* máximo de comprimidos */
#define MAX_COMPN 500   /* máximo de componentes */
#define MAX_LIM   100   /* máximo de restrições de limite */

int main(void)
{
    int c, p;

    /* ---- leitura de c (componentes) e p (comprimidos) ---- */
    if (scanf("%d %d", &c, &p) != 2 || c <= 0 || p <= 0) {
        fprintf(stderr, "Erro: espera dois inteiros positivos c e p.\n");
        return EXIT_FAILURE;
    }

    /* ---- leitura do vetor q (necessidades mínimas) ---- */
    double q[MAX_COMPN];
    for (int i = 0; i < c; i++) {
        if (scanf("%lf", &q[i]) != 1) {
            fprintf(stderr, "Erro ao ler q[%d].\n", i + 1);
            return EXIT_FAILURE;
        }
    }

    /* ---- leitura da matriz R e vetor de preços v ---- */
    double R[MAX_COMP][MAX_COMPN];  /* R[j][i] = quantidade do comp. i no comprimido j */
    double preco[MAX_COMP];

    for (int j = 0; j < p; j++) {
        for (int i = 0; i < c; i++) {
            if (scanf("%lf", &R[j][i]) != 1) {
                fprintf(stderr, "Erro ao ler R[%d][%d].\n", j + 1, i + 1);
                return EXIT_FAILURE;
            }
        }
        if (scanf("%lf", &preco[j]) != 1) {
            fprintf(stderr, "Erro ao ler preco[%d].\n", j + 1);
            return EXIT_FAILURE;
        }
    }

    /* ---- leitura das restrições de limite ---- */
    int k;
    if (scanf("%d", &k) != 1 || k < 0) {
        fprintf(stderr, "Erro ao ler k (restricoes de limite).\n");
        return EXIT_FAILURE;
    }

    int lim_idx[MAX_LIM];
    double lim_val[MAX_LIM];
    for (int m = 0; m < k; m++) {
        if (scanf("%d %lf", &lim_idx[m], &lim_val[m]) != 2) {
            fprintf(stderr, "Erro ao ler restricao de limite %d.\n", m + 1);
            return EXIT_FAILURE;
        }
    }

    /* ============================================================
     * Gera saída no formato .lp (lp_solve)
     *
     * Formato:
     *   min: <funcao objetivo>;
     *   [nome_restricao:] <expressao> >= RHS;
     *   [nome_restricao:] <expressao> <= RHS;
     *   end
     * ============================================================ */

    /* --- Função objetivo: min sum(preco[j] * xj) --- */
    printf("min: ");
    for (int j = 0; j < p; j++) {
        if (j > 0) printf(" + ");
        printf("%.10g x%d", preco[j], j + 1);
    }
    printf(";\n");

    /* --- Restrições de necessidade mínima (>=) --- */
    for (int i = 0; i < c; i++) {
        if (q[i] <= 0.0)
            continue;  /* sem necessidade mínima para este componente */

        printf("need_%d: ", i + 1);
        int first = 1;
        for (int j = 0; j < p; j++) {
            if (R[j][i] == 0.0)
                continue;
            if (!first) printf(" + ");
            printf("%.10g x%d", R[j][i], j + 1);
            first = 0;
        }
        printf(" >= %.10g;\n", q[i]);
    }

    /* --- Restrições de limite máximo (<=) --- */
    for (int m = 0; m < k; m++) {
        int comp = lim_idx[m] - 1;  /* converte de 1-based (entrada) para 0-based (C) */
        if (comp < 0 || comp >= c) {
            fprintf(stderr, "Aviso: indice de componente %d fora do intervalo [1..%d].\n",
                    lim_idx[m], c);
            continue;
        }

        printf("limit_%d: ", m + 1);
        int first = 1;
        for (int j = 0; j < p; j++) {
            if (R[j][comp] == 0.0)
                continue;
            if (!first) printf(" + ");
            printf("%.10g x%d", R[j][comp], j + 1);
            first = 0;
        }
        printf(" <= %.10g;\n", lim_val[m]);
    }

    printf("end\n");

    return EXIT_SUCCESS;
}
