/* Teste próprio M07: simulação de falha de alocação.
 * Compilar com  -Wl,--wrap=malloc  (GNU ld): toda chamada a malloc passa por
 * __wrap_malloc, que pode ser forçado a falhar na N-ésima alocação. */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "player.h"

void *__real_malloc(size_t n);
static long falhar_em = -1;                 /* -1: nunca falha */
void *__wrap_malloc(size_t n) {
    if (falhar_em == 0) { falhar_em = -1; return NULL; }
    if (falhar_em > 0) falhar_em--;
    return __real_malloc(n);
}

static void criar_falhando_em_cada_etapa(void) {
    /* player_criar faz 5 malloc: player, (pilha,lse) historico, (pilha,lse) avanco.
     * Falhar em qualquer um deve devolver NULL sem vazar (LeakSanitizer confere). */
    for (long n = 0; n < 5; n++) {
        falhar_em = n;
        assert(player_criar() == NULL);
    }
    falhar_em = -1;
    t_player *p = player_criar(); assert(p); player_destruir(p);
}

static void reproduzir_falhando_preserva_estado(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b);
    falhar_em = 0;                              /* próximo malloc (empilhar) falha */
    assert(player_reproduzir(p,&c) == 0);
    assert(player_atual(p) == &b);              /* atual intacta */
    assert(player_anterior(p) && player_atual(p) == &a);   /* histórico intacto */
    assert(player_avancar(p) && player_atual(p) == &b);
    player_destruir(p);
}

static void reproduzir_falhando_nao_perde_avanco(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3}, d={.id=4};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b); player_reproduzir(p,&c);
    player_anterior(p);                         /* atual=B, avanço=C */
    falhar_em = 0;
    assert(player_reproduzir(p,&d) == 0);       /* falha ANTES de esvaziar o avanço */
    assert(player_atual(p) == &b);
    assert(player_avancar(p) && player_atual(p) == &c);
    player_destruir(p);
}

static void navegar_falhando_preserva_estado(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b); player_reproduzir(p,&c);
    falhar_em = 0;
    assert(player_anterior(p) == 0);            /* empilhar no avanço falhou */
    assert(player_atual(p) == &c);              /* nada foi removido do histórico */
    assert(player_anterior(p) && player_atual(p) == &b);   /* e agora funciona */
    assert(player_anterior(p) && player_atual(p) == &a);
    falhar_em = 0;
    assert(player_avancar(p) == 0 && player_atual(p) == &a);
    assert(player_avancar(p) && player_atual(p) == &b);
    player_destruir(p);
}

int main(void) {
    criar_falhando_em_cada_etapa();
    reproduzir_falhando_preserva_estado();
    reproduzir_falhando_nao_perde_avanco();
    navegar_falhando_preserva_estado();
    puts("M07 (falhas de alocação): estado preservado."); return 0;
}
