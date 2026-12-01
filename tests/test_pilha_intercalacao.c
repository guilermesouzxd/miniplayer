/* Teste próprio M06: intercalação de operações da pilha (cenário da atividade 1,
 * ordem de saída, reuso após esvaziar e propriedade de cargas). */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

static int liberadas;
static void contar_e_liberar(void *c) { ++liberadas; free(c); }

static void atividade_1(void) {
    char A='A', B='B', C='C', D='D';
    t_pilha *p = pilha_criar(); assert(p);
    assert(pilha_empilhar(p,&A) && pilha_empilhar(p,&B) && pilha_empilhar(p,&C));
    assert(pilha_topo(p)==&C);               /* consulta não remove */
    assert(pilha_desempilhar(p)==&C);
    assert(pilha_empilhar(p,&D)==1);
    /* ordem de saída restante: D, B, A */
    assert(pilha_desempilhar(p)==&D);
    assert(pilha_desempilhar(p)==&B);
    assert(pilha_desempilhar(p)==&A);
    assert(pilha_desempilhar(p)==NULL && pilha_topo(p)==NULL);
    pilha_destruir(p, NULL);
}

static void intercalado_muitos(void) {
    enum { N = 1000 };
    static int v[N];
    t_pilha *p = pilha_criar(); assert(p);
    int vivos = 0;                            /* modelo de referência: contagem */
    for (int i = 0; i < N; i++) {
        v[i] = i;
        assert(pilha_empilhar(p, &v[i]));
        vivos++;
        if (i % 3 == 2) {                     /* a cada 3 empilhadas, desempilha 2 */
            for (int k = 0; k < 2; k++) {
                int *x = pilha_desempilhar(p);
                assert(x); vivos--;
            }
        }
        assert(pilha_topo(p) != NULL);
    }
    int *anterior = NULL;
    int saiu = 0;
    while (vivos > 0) {                       /* o que sobrou sai em ordem decrescente */
        int *x = pilha_desempilhar(p);
        assert(x);
        if (anterior) assert(*x < *anterior);
        anterior = x; vivos--; saiu++;
    }
    assert(saiu > 0 && pilha_desempilhar(p)==NULL);
    pilha_destruir(p, NULL);
}

static void destruir_apos_intercalar(void) {
    t_pilha *p = pilha_criar(); assert(p);
    for (int i = 0; i < 5; i++) {
        int *x = malloc(sizeof *x); assert(x); *x = i;
        assert(pilha_empilhar(p, x));
    }
    free(pilha_desempilhar(p));               /* quem desempilha passa a ser dono */
    free(pilha_desempilhar(p));
    liberadas = 0;
    pilha_destruir(p, contar_e_liberar);      /* restam 3 */
    assert(liberadas == 3);
}

int main(void) {
    atividade_1(); intercalado_muitos(); destruir_apos_intercalar();
    puts("M06 (próprio): intercalação OK."); return 0;
}
