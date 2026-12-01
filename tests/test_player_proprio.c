/* Teste próprio M07: referências compartilhadas, mesma música em posições
 * diferentes, ramificação, músicas no heap (nunca liberadas pelo player). */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "player.h"

static void repetida_em_posicoes_diferentes(void) {
    t_musica a={.id=1}, b={.id=2};
    t_player *p = player_criar(); assert(p);
    /* A, B, A, B  => histórico (base->topo): A,B,A ; atual B */
    assert(player_reproduzir(p,&a) && player_reproduzir(p,&b));
    assert(player_reproduzir(p,&a) && player_reproduzir(p,&b));
    assert(player_anterior(p) && player_atual(p)==&a);
    assert(player_anterior(p) && player_atual(p)==&b);
    assert(player_anterior(p) && player_atual(p)==&a);
    assert(player_anterior(p)==0);
    player_destruir(p);
}

static void mesma_musica_preserva_avanco(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b); player_reproduzir(p,&c);
    assert(player_anterior(p) && player_atual(p)==&b);
    assert(player_reproduzir(p,&b)==1);       /* mesma referência: sem efeito */
    assert(player_avancar(p) && player_atual(p)==&c);   /* avanço intacto */
    assert(player_anterior(p) && player_atual(p)==&b);
    assert(player_anterior(p) && player_atual(p)==&a);
    assert(player_anterior(p)==0);
    player_destruir(p);
}

static void ramificacao_descarta_avanco(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3}, d={.id=4};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b); player_reproduzir(p,&c);
    player_anterior(p); player_anterior(p);              /* atual=A, avanço=C,B */
    assert(player_reproduzir(p,&d)==1);
    assert(player_avancar(p)==0 && player_atual(p)==&d); /* "futuro" descartado */
    assert(player_anterior(p) && player_atual(p)==&a);
    assert(player_avancar(p) && player_atual(p)==&d);
    player_destruir(p);
}

static void musicas_no_heap_sobrevivem(void) {
    t_musica *m[4];
    for (int i = 0; i < 4; i++) {
        m[i] = musica_criar(i+1, "titulo", "artista", 100+i); assert(m[i]);
    }
    t_player *p = player_criar(); assert(p);
    for (int i = 0; i < 4; i++) assert(player_reproduzir(p, m[i]));
    player_anterior(p); player_anterior(p);
    player_destruir(p);
    for (int i = 0; i < 4; i++) {             /* ainda válidas: o player não liberou */
        assert(m[i]->id == i+1 && m[i]->duracao == 100+i);
        musica_destruir(m[i]);                /* o dono libera (ASan acusa se dobrado) */
    }
}

static void sequencia_longa(void) {
    enum { N = 500 };
    static t_musica m[N];
    t_player *p = player_criar(); assert(p);
    for (int i = 0; i < N; i++) { m[i].id = i; assert(player_reproduzir(p, &m[i])); }
    for (int i = N-2; i >= 0; i--) { assert(player_anterior(p) && player_atual(p)==&m[i]); }
    assert(player_anterior(p)==0);
    for (int i = 1; i < N; i++) { assert(player_avancar(p) && player_atual(p)==&m[i]); }
    assert(player_avancar(p)==0 && player_atual(p)==&m[N-1]);
    player_destruir(p);
}

int main(void) {
    repetida_em_posicoes_diferentes(); mesma_musica_preserva_avanco();
    ramificacao_descarta_avanco(); musicas_no_heap_sobrevivem(); sequencia_longa();
    puts("M07 (próprio): navegação OK."); return 0;
}
