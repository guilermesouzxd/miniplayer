
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "player.h"

void *__real_malloc(size_t n);
static long falhar_em = -1;                
void *__wrap_malloc(size_t n) {
    if (falhar_em == 0) { falhar_em = -1; return NULL; }
    if (falhar_em > 0) falhar_em--;
    return __real_malloc(n);
}

static void criar_falhando_em_cada_etapa(void) {
 
    
    for (long n = 0; n < 7; n++) {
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
    falhar_em = 0;                              
    assert(player_reproduzir(p,&c) == 0);
    assert(player_atual(p) == &b);              
    assert(player_anterior(p) && player_atual(p) == &a);   
    assert(player_avancar(p) && player_atual(p) == &b);
    player_destruir(p);
}

static void reproduzir_falhando_nao_perde_avanco(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3}, d={.id=4};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b); player_reproduzir(p,&c);
    player_anterior(p);                         
    falhar_em = 0;
    assert(player_reproduzir(p,&d) == 0);       
    assert(player_atual(p) == &b);
    assert(player_avancar(p) && player_atual(p) == &c);
    player_destruir(p);
}

static void navegar_falhando_preserva_estado(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p = player_criar(); assert(p);
    player_reproduzir(p,&a); player_reproduzir(p,&b); player_reproduzir(p,&c);
    falhar_em = 0;
    assert(player_anterior(p) == 0);            
    assert(player_atual(p) == &c);              
    assert(player_anterior(p) && player_atual(p) == &b);   
    assert(player_anterior(p) && player_atual(p) == &a);
    falhar_em = 0;
    assert(player_avancar(p) == 0 && player_atual(p) == &a);
    assert(player_avancar(p) && player_atual(p) == &b);
    player_destruir(p);
}

static void fila_falhando_preserva_estado(void) {
    t_musica a={.id=1}, b={.id=2};
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p,&a));
    falhar_em = 0;
    assert(player_enfileirar(p,&b) == 0 && player_proxima(p) == NULL);
    assert(player_enfileirar(p,&b) == 1);
    falhar_em = 0;
    assert(player_proximo(p) == 0);
    assert(player_atual(p) == &a && player_proxima(p) == &b);
    assert(player_proximo(p) == 1 && player_atual(p) == &b);
    player_destruir(p);
}

int main(void) {
    fila_falhando_preserva_estado();
    criar_falhando_em_cada_etapa();
    reproduzir_falhando_preserva_estado();
    reproduzir_falhando_nao_perde_avanco();
    navegar_falhando_preserva_estado();
    puts("M07 (falhas de alocação): estado preservado."); return 0;
}
