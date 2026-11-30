#include "player.h"
#include "pilha.h"
#include <stddef.h>
#include <stdlib.h>

/*
 * Invariantes:
 *  - atual == NULL  =>  histórico e avanço vazios (nada foi tocado ainda).
 *  - nenhuma das pilhas guarda NULL.
 *  - o player só guarda REFERÊNCIAS: quem possui as músicas é o chamador
 *    (a biblioteca). Por isso as pilhas são sempre destruídas com callback NULL.
 * Usa só a interface pública de pilha.h.
 */
struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    p->atual = NULL;
    p->historico = pilha_criar();
    if (p->historico == NULL) {
        free(p);
        return NULL;
    }
    p->avanco = pilha_criar();
    if (p->avanco == NULL) {
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }
    return p;
}

/* Esvazia a pilha só desempilhando (não libera músicas). O(k). */
static void esvaziar(t_pilha *pilha) {
    while (pilha_desempilhar(pilha) != NULL) {
    }
}

/*
 * Navegação genérica (anterior e avançar só trocam origem/destino).
 * Ordem segura contra falha de alocação:
 *   1) consultar o topo da origem (sem remover);
 *   2) empilhar a atual no destino  -> se falhar, retorna 0 e nada mudou;
 *   3) só então remover o topo da origem e trocar a atual.
 * Os passos 3 não podem falhar (remover apenas libera um nó).
 */
static int transferir(t_player *p, t_pilha *origem, t_pilha *destino) {
    t_musica *proxima = pilha_topo(origem);
    if (proxima == NULL) {
        return 0;
    }
    if (!pilha_empilhar(destino, p->atual)) {
        return 0;
    }
    pilha_desempilhar(origem);
    p->atual = proxima;
    return 1;
}

int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }
    if (p->atual == m) {
        return 1;                       /* mesma referência: nada muda */
    }
    if (p->atual != NULL) {             /* primeira reprodução não empilha NULL */
        if (!pilha_empilhar(p->historico, p->atual)) {
            return 0;                   /* falhou: estado anterior intacto */
        }
    }
    p->atual = m;
    esvaziar(p->avanco);                /* nova ramificação descarta o "futuro" */
    return 1;
}

int player_anterior(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    return transferir(p, p->historico, p->avanco);
}

int player_avancar(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    return transferir(p, p->avanco, p->historico);
}

t_musica *player_atual(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }
    return p->atual;
}

void player_destruir(t_player *p) {
    if (p == NULL) {
        return;
    }
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    free(p);
}
