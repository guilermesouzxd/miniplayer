#include <assert.h>
#include <stdio.h>
#include "player.h"

static void fifo_longa(void) {
    enum { N = 500 };
    static t_musica m[N];
    t_player *p = player_criar(); assert(p);
    for (int i = 0; i < N; i++) assert(player_enfileirar(p, &m[i]));
    for (int i = 0; i < N; i++) {
        assert(player_proxima(p) == &m[i]);
        assert(player_proximo(p) && player_atual(p) == &m[i]);
    }
    assert(!player_proximo(p) && player_atual(p) == &m[N - 1]);
    player_destruir(p);
}

static void mesma_musica_preserva_avanco(void) {
    t_musica a={.id=1}, b={.id=2};
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p,&a) && player_reproduzir(p,&b));
    assert(player_anterior(p));                 
    assert(player_enfileirar(p,&a));
    assert(player_proximo(p) && player_proxima(p) == NULL);
    assert(player_avancar(p) && player_atual(p) == &b);
    player_destruir(p);
}

static void proximo_diferente_descarta_avanco(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p,&a) && player_reproduzir(p,&b));
    assert(player_anterior(p));
    assert(player_enfileirar(p,&c) && player_proximo(p));
    assert(!player_avancar(p) && player_atual(p) == &c);
    assert(player_anterior(p) && player_atual(p) == &a);
    player_destruir(p);
}

int main(void) {
    fifo_longa();
    mesma_musica_preserva_avanco();
    proximo_diferente_descarta_avanco();
    puts("M09 (próprio): fila no player OK.");
    return 0;
}