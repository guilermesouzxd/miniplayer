#ifndef PLAYER_H
#define PLAYER_H

#include "musica.h"

/* Controlador de navegação: música atual + histórico + avanço (refazer). */
typedef struct player t_player;

/* Cria controlador sem música atual. NULL em falha (sem vazamento). */
t_player *player_criar(void);

/* Seleciona m. 1 = sucesso, 0 = erro (p ou m NULL, ou falta de memória; estado intacto).
 * Mesma referência da atual: sucesso sem alterar nada (preserva o avanço).
 * Outra música: atual vai ao histórico e o avanço é esvaziado. */
int player_reproduzir(t_player *p, t_musica *m);

/* Volta à música anterior. 0 sem alteração se histórico vazio ou p NULL. */
int player_anterior(t_player *p);

/* Avança (desfaz um "anterior"). 0 sem alteração se avanço vazio ou p NULL. */
int player_avancar(t_player *p);

/* Música atual (referência emprestada) ou NULL. */
t_musica *player_atual(const t_player *p);

/* Libera as duas pilhas e o controlador; NUNCA libera músicas. Aceita NULL. */
void player_destruir(t_player *p);

#endif
