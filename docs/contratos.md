# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

---
## M01 — TAD Música (`musica.h` / `musica.c`)
### `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`
- Pré-condições: nenhuma sobre `id`/`duracao`; `titulo` e `artista` devem ser strings terminadas em `'\0'`.
- Pós-condições: campos preenchidos; textos **copiados** (a música não referencia as strings do chamador), truncados em 79 caracteres e sempre terminados em `'\0'`.
- Retorno: ponteiro novo; `NULL` se `titulo`/`artista` forem `NULL` ou faltar memória.
- Memória: aloca com `malloc`; **o chamador é dono** e deve chamar `musica_destruir`.
- Testes: `tests/test_musica.c` (T01–T04).
### `void musica_destruir(void *carga)`
- Pré: `carga` veio de `musica_criar` ou é `NULL`. Pós: memória liberada. `NULL` é aceito (nada acontece), pois a carga `NULL` é permitida desde a M03 e esta função é usada como callback de `lse_destruir`.
### `void musica_imprimir(void *carga)`
- Imprime id, título, artista e duração em `stdout`; não faz nada se `carga == NULL`. Não altera nem libera a música.

## M02 — Lista vazia (`lse_criar`, `lse_tamanho`, `lse_primeiro`, `lse_destruir`)
- `lse_criar()`: devolve lista vazia (`inicio == NULL`, `tamanho == 0`) ou `NULL` se `malloc` falhar. Memória: aloca só a estrutura `t_lse`.
- `lse_tamanho(lista)`: 0 em lista vazia. **Decisão:** `lista == NULL` devolve 0 (consistente com `lse_primeiro(NULL) == NULL`; não aborta).
- `lse_primeiro(lista)`: `NULL` se a lista for `NULL` ou vazia.
- `lse_destruir(lista, destruir_carga)`: em lista vazia só libera a estrutura; `lista == NULL` não faz nada.
- Invariantes: as da seção "Invariantes da LSE" acima; `t_elem` e `struct lse` continuam privados a `lse.c`.
- Testes: `missoes/M02/TESTE_INCREMENTAL_M02.c`.

## M03 — Inserção no início, percurso e destruição
- `int lse_inserir_inicio(lista, carga)`: novo nó aponta para o antigo `inicio`; `inicio` passa a ser o novo nó; `tamanho++`. Retorna 1 (sucesso) ou 0 (`lista == NULL` ou falta de memória; a lista fica intacta). Custo O(1).
- **Decisão sobre carga `NULL`:** é permitida (um nó ainda é um nó). Consequência: `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para primeiro nó com carga `NULL`; use `lse_tamanho` para distinguir.
- `void lse_percorrer(lista, visitar)`: chama `visitar(carga)` do início ao fim, uma vez por nó; não faz nada se `lista` ou `visitar` forem `NULL` ou se a lista estiver vazia. O callback **não deve** inserir/remover nós da lista durante o percurso.
- `void lse_destruir(lista, destruir_carga)`: libera todos os nós e a lista. Se `destruir_carga != NULL`, chama-a **uma vez por carga, antes de liberar o nó** (o ponteiro `prox` é salvo antes do `free`). Com `NULL`, as cargas não são tocadas (podem ser variáveis automáticas).
- **Quem libera o quê:** a lista libera **nós**; a **carga** é do chamador, exceto se ele passar o destrutor.
- Tipos: `t_lse_visitar` (alias `t_visitar`, nome usado no enunciado).
- Testes: `missoes/M03/test_m03.c`.

## M04 — Inserção no fim, busca e remoção
- `int lse_inserir_fim(lista, carga)`: percorre até o último nó (O(n), sem ponteiro `fim`) e liga o novo nó; em lista vazia equivale a `inserir_inicio`. Retorna 1/0 como acima.
- `void *lse_buscar(lista, chave, comparar)`: primeira carga com `comparar(carga, chave) == 0`; `NULL` se não encontrar ou se `lista`/`comparar` forem `NULL`. Não altera a lista.
- `void *lse_remover(lista, chave, comparar)`: remove só o **primeiro** nó correspondente, religa o anterior (ou `inicio`), `tamanho--`, libera **apenas o nó** e devolve a carga; `NULL` se não encontrar/argumento inválido.
- `void *lse_remover_inicio(lista)`: remove o primeiro nó e devolve a carga; `NULL` se lista `NULL` ou vazia.
- `comparar` não pode alterar carga nem chave. Para músicas, compara-se por `id` **fora** de `lse.c` (a lista não conhece `t_musica`). Tipo: `t_comparador` (alias `t_comparador_lse`).
- **Ambiguidade do `NULL`:** como `NULL` também significa "não encontrado/vazio", cargas `NULL` não devem ser usadas em busca/remoção. Uma API futura poderia devolver o status por valor de retorno (`int`) e a carga por parâmetro de saída (`void **out`), ou usar um nó sentinela.
- Invariantes preservadas em todas as operações: `tamanho == nós alcançáveis`, último `prox == NULL`, `tamanho == 0 ⇔ inicio == NULL`.
- Testes: `missoes/M04/test_m04.c`; regressão com M02/M03 e `tests/test_lse.c`.



---
## M05 — `lse_inserir_ordenado`
- Assinatura: `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`.
- Pré-condições: `lista != NULL` e `comparar != NULL`. A lista deve estar **previamente ordenada pelo mesmo critério** de comparação; a operação não corrige uma lista desordenada.
- Comparação: `comparar(carga_existente, carga_nova)`. Os dois argumentos são **cargas** (diferente da busca da M04, que compara carga com chave). O resultado é negativo, zero ou positivo conforme a primeira carga seja menor, igual ou maior que a segunda.
- Empates: o novo elemento entra **depois** dos elementos já existentes com a mesma chave, preservando a ordem de chegada (inserção **estável**). Por isso o laço avança enquanto `comparar(atual->carga, carga_nova) <= 0`.
- Retorno: `1` quando a inserção é concluída; `0` para argumentos inválidos (`lista` ou `comparar` `NULL`) ou falha de alocação.
- Em caso de falha: a lista **não muda**. O nó é alocado antes de qualquer ligação de ponteiros, então uma falha de `malloc` acontece antes de a lista ser tocada.
- Pós-condições: `tamanho` aumenta exatamente 1; a lista continua ordenada; `inicio` aponta para o primeiro nó (ou `NULL` se vazia); nenhum nó fica inacessível nem forma ciclo.
- Memória: aloca apenas o nó (`t_elem`). **Não copia** a carga nem assume a propriedade dela: quem criou a carga continua responsável por liberá-la (ou o destrutor passado a `lse_destruir`).
- Complexidade: tempo O(n) no pior caso (inserir um elemento maior que todos obriga a percorrer a lista inteira) e O(1) no melhor caso (inserir no início); espaço adicional O(1) além do nó.
- Testes: `missoes/M05/test_m05.c`.


---
## M06 — TAD Pilha (`pilha.h` / `pilha.c`)
Tipo opaco; `struct pilha { t_lse *lista; };` privada. Composição sobre a LSE; topo = início da lista.

**Invariantes:** a pilha sempre tem uma lista válida; `topo` é o último empilhado ainda não removido; ordem de saída é o inverso da de entrada; instâncias não compartilham estado.

| Função | Pré-condições | Pós-condições / retorno | Memória | Custo |
|---|---|---|---|---|
| `t_pilha *pilha_criar(void)` | — | pilha vazia; `NULL` em falta de memória, sem deixar alocação parcial | aloca objeto pilha + lista | O(1) |
| `int pilha_empilhar(p, carga)` | `p` válida; carga **não nula** (NULL é ambíguo com "vazia") | 1 = carga no topo; 0 = `p` NULL ou falta de memória, pilha **inalterada** | aloca 1 nó; não copia a carga | O(1) |
| `void *pilha_desempilhar(p)` | — | devolve o topo e o remove; `NULL` se vazia ou `p` NULL | libera só o nó; a carga passa ao chamador | O(1) |
| `void *pilha_topo(const p)` | — | devolve o topo **sem remover**; `NULL` se vazia ou `p` NULL | nenhuma | O(1) |
| `void pilha_destruir(p, destruir_carga)` | — | libera nós e objeto pilha; callback (se não nulo) é chamado **uma vez por carga restante**; com `NULL` as cargas não são tocadas; `p` NULL = sem efeito | libera nós + pilha | O(n) sem contar callback |

- Propriedade: a pilha não é dona das cargas, salvo se o chamador passar callback ao destruir (válido só se cada carga tem dono exclusivo). Cargas desempilhadas passam a ser do chamador.
- Delegação: `lse_inserir_inicio`, `lse_remover_inicio`, `lse_primeiro`, `lse_destruir`. Sem acesso a `t_elem`/campos de `t_lse`.
- Testes: `missoes/M06/test_m06.c`, `tests/test_pilha.c`, `tests/test_pilha_intercalacao.c`.

---
## M07 — TAD Player (`player.h` / `player.c`)
Tipo opaco: `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }` privada; usa só a interface pública de `pilha.h`.

**Invariantes:** (1) `atual == NULL` ⇒ histórico e avanço vazios; (2) as pilhas nunca guardam `NULL`; (3) o player nunca libera músicas; (4) todas as operações com falha de alocação preservam o estado anterior.

| Função | Contrato | Retorno | Custo |
|---|---|---|---|
| `t_player *player_criar(void)` | sem atual, duas pilhas vazias; libera alocações parciais em falha | ponteiro ou `NULL` | O(1) |
| `int player_reproduzir(p, m)` | `p`/`m` NULL → 0. `m == atual` → 1 sem alterar nada (**preserva o avanço**). Outra música: empilha a atual no histórico (não empilha NULL na 1ª vez), seleciona `m` e **esvazia o avanço**. Se empilhar falhar: 0, estado intacto | 1 / 0 | O(1); O(k) se descarta k do avanço |
| `int player_anterior(p)` | histórico vazio ou `p` NULL → 0 sem alteração. Senão: atual vai ao avanço, topo do histórico vira atual | 1 / 0 | O(1) |
| `int player_avancar(p)` | simétrica: origem = avanço, destino = histórico | 1 / 0 | O(1) |
| `t_musica *player_atual(const p)` | referência atual (emprestada) | música ou `NULL` (sem música ou `p` NULL) | O(1) |
| `void player_destruir(p)` | libera as duas pilhas (callback `NULL`) e o controlador; **não** libera músicas; `NULL` aceito | — | O(h + a) |

- Ordem das operações em navegação: consultar topo da origem → empilhar na destino → só então desempilhar a origem e trocar a atual (garante estado intacto se `malloc` falhar).
- Propriedade: biblioteca (ou chamador, nos testes) é dona das músicas; não excluí-las enquanto o player as referencia (exclusão segura fica para missões posteriores).
- Testes: `missoes/M07/test_m07.c`, `tests/test_player_proprio.c`, `tests/test_player_falhas.c`.

---
## M08 — TAD Fila (`fila.h` / `fila.c`)
Tipo opaco; `struct fila { t_lse *lista; };` privada. Composição sobre a LSE; frente = início da lista, traseira = fim.

**Invariantes:** a fila sempre tem uma lista válida; `frente` é o elemento inserido há mais tempo ainda não removido; a ordem de saída é a mesma da entrada (FIFO); instâncias não compartilham estado.

| Função | Pré-condições | Pós-condições / retorno | Memória | Custo |
|---|---|---|---|---|
| `t_fila *fila_criar(void)` | — | fila vazia; `NULL` em falta de memória, sem deixar alocação parcial | aloca objeto fila + lista | O(1) |
| `int fila_enfileirar(f, carga)` | `f` válida; carga **não nula** (NULL é ambíguo com "vazia") | 1 = carga na traseira; 0 = `f` NULL ou falta de memória, fila **inalterada** | aloca 1 nó; não copia a carga | O(1) |
| `void *fila_desenfileirar(f)` | — | devolve a frente e a remove; `NULL` se vazia ou `f` NULL | libera só o nó; a carga passa ao chamador | O(1) |
| `void *fila_frente(const f)` | — | devolve a frente **sem remover**; `NULL` se vazia ou `f` NULL | nenhuma | O(1) |
| `void fila_destruir(f, destruir_carga)` | — | libera nós e objeto fila; callback (se não nulo) é chamado **uma vez por carga restante**; com `NULL` as cargas não são tocadas; `f` NULL = sem efeito | libera nós + fila | O(n) sem contar callback |

- Propriedade: a fila não é dona das cargas, salvo se o chamador passar callback ao destruir. Cargas desenfileiradas passam a ser do chamador.
- Delegação: `lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro`, `lse_destruir`. Sem acesso a `t_elem` nem aos campos de `t_lse`.
- Carga `NULL`: mesma política da LSE (aceita pela lista) e ambígua com "fila vazia" no retorno de `fila_frente`/`fila_desenfileirar`. Os testes usam cargas não nulas; não há validação na fila.
- Testes: `missoes/M08/test_m08.c`, `tests/test_fila.c`.

## M08 — LSE: ponteiro `fim` (contratos anteriores inalterados)
Nenhuma assinatura nem retorno mudou; `lse.h` não foi alterado. Só mudou a representação privada (`t_elem *fim` em `struct lse`) e o custo de `lse_inserir_fim`.

**Invariantes da LSE acrescidos:**
- lista vazia: `inicio == NULL`, `fim == NULL`, `tamanho == 0`;
- lista não vazia: `fim` é o último nó alcançável a partir de `inicio` e `fim->prox == NULL`;
- com um nó: `inicio == fim`.

| Função | Contrato (inalterado) | O que mudou internamente | Custo |
|---|---|---|---|
| `lse_inserir_fim` | 1 em sucesso; 0 se `lista` NULL ou sem memória (lista inalterada) | liga o novo nó em `fim->prox` e atualiza `fim`, sem percorrer | O(n) → **O(1)** |
| `lse_inserir_inicio` | idem | se a lista estava vazia, `fim = novo` | O(1) |
| `lse_inserir_ordenado` | empate entra **depois** dos iguais | se entrou no final, `fim = novo` | O(n) |
| `lse_remover_inicio` | devolve a carga; `NULL` se vazia/NULL | se esvaziou a lista, `fim = NULL` | O(1) |
| `lse_remover` | remove a 1ª ocorrência; libera só o nó | se removeu o último, `fim = anterior` (`NULL` se era o único) | O(n) |
| `lse_destruir`, `lse_buscar`, `lse_percorrer`, `lse_primeiro`, `lse_tamanho` | — | sem mudança | — |

Testes: `missoes/M02`–`M08`, `tests/test_lse.c` e o teste próprio `tests/test_lse_fim.c`.

---
## M09 — Fila no player
**Invariantes:** a fila nunca guarda NULL; o player nunca libera músicas; navegação não consome a fila.

| Função | Pré-condições | Pós-condições / retorno | Memória | Custo |
|---|---|---|---|---|
| `player_enfileirar(p, m)` | `p`, `m` não nulos | 1 = `m` no fim; 0 = inválido ou sem memória, estado intacto. Aceita duplicatas | 1 nó; referência emprestada | O(1) |
| `player_proxima(p)` | — | frente sem retirar; NULL se vazia ou `p` NULL | nenhuma | O(1) |
| `player_proximo(p)` | — | 1 = reproduziu a frente e retirou 1 entrada; 0 = vazia, inválido ou falha, estado intacto. Se a frente já é a atual, só consome | segue `player_reproduzir` | O(k+1) |
| `player_destruir(p)` | — | libera também a fila (callback NULL) | não libera músicas | O(h+a+q) |

Testes: `missoes/M09/test_m09.c`, `tests/test_fila_player_proprio.c`, `tests/test_player_falhas.c`.

## M10 — Persistência (`persistencia.h`)
| Função | Pré-condições | Retorno | Memória | Custo |
|---|---|---|---|---|
| `biblioteca_salvar(lista, caminho)` | cargas são músicas válidas | 1 = escritas e `fclose` ok; 0 = argumento inválido, registro inválido (arquivo intocado) ou erro de E/S | não altera a lista | O(n) |
| `biblioteca_carregar(caminho)` | — | lista nova (vazia se 0 bytes); NULL em qualquer erro | chamador destrói com `lse_destruir(l, musica_destruir)`; em erro nada fica alocado | O(n) |

Formato: 4 campos separados por `;`; id é int (pode ser negativo); duração int >= 0; aceita LF, CRLF e última linha sem quebra; rejeita linha vazia ou longa, campos extras ou ausentes, NUL.
Testes: `missoes/M10/test_m10.c`, `tests/test_persistencia_proprio.c`.

## M11 — Aplicação (`miniplayer.h`)
| Função | Contrato |
|---|---|
| `miniplayer_exibir_apresentacao()` | imprime o cabeçalho |
| `miniplayer_executar(caminho)` | executa o menu até a opção 0 ou fim da entrada; 0 = saída normal; 1 = sem memória na criação ou saída sem conseguir salvar. Libera toda a sessão |

Testes: `missoes/M11/test_m11.c`, `tests/test_app.sh`.
