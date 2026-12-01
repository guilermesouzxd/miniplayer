
#include "../src/lse.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void checar(const t_lse *l) {
    if (l->tamanho == 0) {
        assert(l->inicio == NULL && l->fim == NULL);
        return;
    }
    assert(l->inicio != NULL && l->fim != NULL);
    int n = 0;
    const t_elem *e = l->inicio, *ultimo = NULL;
    while (e != NULL) { ultimo = e; e = e->prox; n++; }
    assert(n == l->tamanho);
    assert(ultimo == l->fim && l->fim->prox == NULL);
    if (l->tamanho == 1) assert(l->inicio == l->fim);
}

static void cenarios(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar(); assert(l); checar(l);
    assert(lse_inserir_fim(l, &a)); checar(l);          
    assert(l->inicio == l->fim);
    assert(lse_remover_inicio(l) == &a); checar(l);     
    assert(lse_inserir_inicio(l, &a)); checar(l);       
    assert(l->inicio == l->fim);
    assert(lse_inserir_fim(l, &b)); assert(lse_inserir_fim(l, &c)); checar(l);
    assert(lse_remover(l, &c, cmp) == &c); checar(l);   
    assert(l->fim->carga == &b);
    assert(lse_remover(l, &a, cmp) == &a); checar(l);   
    assert(lse_remover(l, &b, cmp) == &b); checar(l);   
    assert(lse_inserir_ordenado(l, &b, cmp)); checar(l);
    assert(lse_inserir_ordenado(l, &c, cmp)); checar(l);
    assert(l->fim->carga == &c);
    int b2 = 2;
    assert(lse_inserir_ordenado(l, &b2, cmp)); checar(l);
    lse_destruir(l, NULL);
}

static void aleatorio(void) {
    static int v[600];
    srand(7);
    for (int r = 0; r < 200; r++) {
        t_lse *l = lse_criar(); assert(l);
        for (int i = 0; i < 500; i++) {
            v[i] = rand() % 20;
            int op = rand() % 5;
            if (op == 0) lse_inserir_inicio(l, &v[i]);
            else if (op == 1) lse_inserir_fim(l, &v[i]);
            else if (op == 2) lse_inserir_ordenado(l, &v[i], cmp);
            else if (op == 3) lse_remover_inicio(l);
            else { int k = rand() % 20; lse_remover(l, &k, cmp); }
            checar(l);
        }
        lse_destruir(l, NULL);
    }
}

int main(void) {
    cenarios();
    aleatorio();
    puts("M08 (próprio): invariantes do fim OK.");
    return 0;
}