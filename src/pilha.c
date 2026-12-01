#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/*
 * Pilha LIFO por composição: a pilha TEM uma lista (t_lse) e só usa a
 * interface pública de lse.h. O topo da pilha é o início da lista, para que
 * empilhar, desempilhar e consultar o topo sejam O(1).
 *
 * Propriedade: a pilha não copia nem libera cargas, exceto quando
 * pilha_destruir recebe um callback. Use cargas não nulas: NULL é o retorno
 * de "pilha vazia" e ficaria ambíguo.
 */
struct pilha { t_lse *lista; };

/* Cria pilha vazia. Retorna NULL se faltar memória (sem deixar nada alocado). */
t_pilha *pilha_criar(void) {
    t_pilha *pilha = malloc(sizeof *pilha);
    if (pilha == NULL) {
        return NULL;
    }
    pilha->lista = lse_criar();
    if (pilha->lista == NULL) {
        free(pilha);            /* falha parcial: desfaz a alocação da pilha */
        return NULL;
    }
    return pilha;
}

/* Põe carga no topo. 1 = sucesso; 0 = pilha NULL ou falta de memória
 * (nesse caso a pilha não é alterada). O(1). */
int pilha_empilhar(t_pilha *pilha, void *carga) {
    if (pilha == NULL) {
        return 0;
    }
    return lse_inserir_inicio(pilha->lista, carga);
}

/* Remove o topo e devolve a carga, sem liberá-la. NULL se vazia ou inválida. O(1). */
void *pilha_desempilhar(t_pilha *pilha) {
    if (pilha == NULL) {
        return NULL;
    }
    return lse_remover_inicio(pilha->lista);
}

/* Devolve o topo sem remover. NULL se vazia ou inválida. O(1). */
void *pilha_topo(const t_pilha *pilha) {
    if (pilha == NULL) {
        return NULL;
    }
    return lse_primeiro(pilha->lista);
}

/* Libera nós e o objeto pilha. Se destruir_carga != NULL, é chamado uma vez
 * por carga restante; com NULL as cargas (emprestadas) não são tocadas.
 * pilha == NULL não faz nada. O(n), sem contar o callback. */
void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *)) {
    if (pilha == NULL) {
        return;
    }
    lse_destruir(pilha->lista, destruir_carga);
    free(pilha);
}
