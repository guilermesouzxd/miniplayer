/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}

#define MAX 16
static void *vistos[MAX];
static int nvistos;
static void coletar(void *carga) { assert(nvistos < MAX); vistos[nvistos++] = carga; }


static void conferir(const t_lse *l, int n, void *esperados[]) {
    assert(lse_tamanho(l) == n);
    nvistos = 0;
    lse_percorrer(l, coletar);
    assert(nvistos == n);
    for (int i = 0; i < n; i++) assert(vistos[i] == esperados[i]);
}

static void teste_vazia_inicio_meio_fim(void) {
    int v10 = 10, v5 = 5, v20 = 20, v15 = 15, v1 = 1, v30 = 30;
    t_lse *l = lse_criar(); assert(l);
    conferir(l, 0, NULL);

    
    assert(lse_inserir_ordenado(l, &v10, comparar_int) == 1);
    conferir(l, 1, (void *[]){&v10});
    
    assert(lse_inserir_ordenado(l, &v5, comparar_int) == 1);
    conferir(l, 2, (void *[]){&v5, &v10});
    assert(lse_primeiro(l) == &v5);
    assert(lse_inserir_ordenado(l, &v20, comparar_int) == 1);
    conferir(l, 3, (void *[]){&v5, &v10, &v20});
    assert(lse_inserir_ordenado(l, &v15, comparar_int) == 1);
    conferir(l, 4, (void *[]){&v5, &v10, &v15, &v20});
    assert(lse_inserir_ordenado(l, &v1, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &v30, comparar_int) == 1);
    conferir(l, 6, (void *[]){&v1, &v5, &v10, &v15, &v20, &v30});
    lse_destruir(l, NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    conferir(l, 2, (void *[]){&a, &b});          
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);
    
    conferir(l, 4, (void *[]){&c, &a, &b, &d});
    lse_destruir(l,NULL);
}

static void teste_invalido_e_reinsercao(void) {
    int x = 3, y = 1, z = 2;
    assert(lse_inserir_ordenado(NULL, &x, comparar_int) == 0);

    t_lse *l = lse_criar(); assert(l);
    
    assert(lse_inserir_ordenado(l, &x, NULL) == 0);
    conferir(l, 0, NULL);
    assert(lse_inserir_ordenado(l, &x, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &y, NULL) == 0);
    conferir(l, 1, (void *[]){&x});

    
    assert(lse_remover_inicio(l) == &x);
    conferir(l, 0, NULL);
    assert(lse_inserir_ordenado(l, &x, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &y, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &z, comparar_int) == 1);
    conferir(l, 3, (void *[]){&y, &z, &x});

    assert(lse_remover(l, &z, comparar_int) == &z);
    conferir(l, 2, (void *[]){&y, &x});
    assert(lse_inserir_ordenado(l, &z, comparar_int) == 1);
    conferir(l, 3, (void *[]){&y, &z, &x});
    lse_destruir(l, NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}