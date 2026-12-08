# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos | ponteiro não nulo e campos corretos | idêntico ao esperado | ok |
| T02 | M01 | musica_criar | título/artista com 299 caracteres | truncado em 79 e terminado em `\0` | `strlen == 79` | ok |
| T03 | M01 | musica_criar | título ou artista `NULL` | `NULL` | `NULL` | ok |
| T04 | M01 | musica_destruir / imprimir | `NULL` | sem efeito, sem falha | sem falha | ok |
| T05 | M02 | lse_criar/tamanho/primeiro/destruir | lista recém-criada | tamanho 0, primeiro `NULL` | idêntico | ok |
| T06 | M03 | lse_inserir_inicio + percurso | 1 e 3 elementos | ordem inversa à inserção (LIFO) | idêntico | ok |
| T07 | M03 | carga genérica | `int` e `t_musica` | percurso correto | idêntico | ok |
| T08 | M03 | lse_inserir_inicio | lista `NULL`; carga `NULL` | 0; 1 e `tamanho == 1` | idêntico | ok |
| T09 | M03 | lse_percorrer | lista `NULL`, callback `NULL`, vazia | nenhuma visita, sem falha | idêntico | ok |
| T10 | M03 | lse_destruir | sem callback (cargas automáticas) | cargas intactas | idêntico | ok |
| T11 | M03 | lse_destruir | com callback, 3 cargas no heap | 3 chamadas, uma por carga | idêntico | ok |
| T12 | M04 | lse_inserir_fim | lista vazia e não vazia | ordem de inserção preservada | idêntico | ok |
| T13 | M04 | lse_buscar | primeiro/meio/último/ausente | carga ou `NULL`; lista inalterada | idêntico | ok |
| T14 | M04 | lse_remover | cabeça, meio, cauda, único | nó religado, `tamanho` correto | idêntico | ok |
| T15 | M04 | lse_remover | chave duplicada; inexistente | só a 1ª ocorrência; `NULL` | idêntico | ok |
| T16 | M04 | lse_remover_inicio | vazia, `NULL`, com elementos | `NULL` / cargas em ordem | idêntico | ok |
| T17 | M04 | remoção + reinserção | esvaziar e reinserir | lista consistente | idêntico | ok |
| T18 | M04 | args. inválidos | lista/callback `NULL` | `0`/`NULL`, sem acesso inválido | idêntico | ok |
| T19 | M04 | lse_destruir após remoções | callback contador | só cargas presentes destruídas | 2 chamadas | ok |

## Casos-limite
- Estrutura vazia: T05, T09, T16.
- Estrutura com um elemento: T06, T14, T16, T17.
- Chave inexistente: T13, T15.
- Falha de alocação: tratada no código (`elem_criar`/`lse_criar` devolvem `NULL`, as inserções devolvem 0 sem alterar a lista). Não há teste automatizado; uma estratégia seria um `malloc` "envolvido" por macro nos testes, a discutir.

## Memória
Compilação: `gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -g -Iinclude -fsanitize=address,undefined`.
Ferramentas: AddressSanitizer e UndefinedBehaviorSanitizer (sem vazamentos nem acessos inválidos nos testes M02/M03/M04, `test_lse` e `test_musica`).
Comandos: `make test_m02 test_m03 test_m04`, `make build/test_musica && ./build/test_musica`.
Problemas corrigidos: ver `docs/diario-de-bordo.md` (M01–M04).
`make test` ainda falha em `test_fila`: esperado, é stub da missão M08 (`test_pilha` passa desde a M06).

## Estado dos testes antes da correção (como entregue)
- `make build/test_musica`: não linkava (`assert` sem `#include <assert.h>`).
- M02, M03, M04: `src/lse.c` não compilava (conflitos de tipo e redefinição).




## M05 — `lse_inserir_ordenado`
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T20 | M05 | inserção em lista vazia, início, meio e fim | inserir 10, 5, 20 e 15 (int), depois 1 e 30 | lista ordenada a cada passo; ao fim `1,5,10,15,20,30`; `tamanho` correto | idêntico ao esperado | ok |
| T21 | M05 | empates estáveis | músicas `a`,`b`,`d` com id 10 e `c` com id 5, inseridas na ordem a, b, c, d | `c, a, b, d` (menor no início; iguais em ordem de chegada) | idêntico ao esperado | ok |
| T22 | M05 | argumentos inválidos | lista `NULL`; comparador `NULL` com lista válida | retorno 0 e lista inalterada (mesmo `tamanho` e mesma ordem) | idêntico ao esperado | ok |
| T23 | M05 | esvaziar e reinserir; convivência com outras operações | remover tudo com `lse_remover_inicio`, reinserir; `lse_remover` por chave e nova inserção ordenada | `inicio` e `tamanho` coerentes; ordem correta | idêntico ao esperado | ok |

Comandos: `make test_m05` e regressão com `make test_m03 test_m04`.
Memória: `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M05/test_m05.c src/lse.c -o /tmp/t && /tmp/t` — sem erros nem vazamentos.
Verificação dos testes por mutação: trocar `<= 0` por `< 0` faz o teste de empates (T21) falhar; remover `tamanho++` faz o `conferir` falhar na primeira inserção.



## M06 — Pilha
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T24 | M06 | LIFO e topo (`test_m06.c`) | topo/desempilhar em vazia; empilhar a,b; topo duas vezes; desempilhar; intercalar | ordem LIFO; topo não remove; `NULL` em vazia | idêntico | ok |
| T25 | M06 | instâncias independentes | duas pilhas, cargas struct | operar em uma não afeta a outra | idêntico | ok |
| T26 | M06 | propriedade das cargas | 3 cargas no heap; desempilhar 1 e liberar; destruir com callback; destruir pilha vazia | callback chamado 2 vezes; 0 vezes em pilha vazia | `liberadas == 2` | ok |
| T27 | M06 | entradas inválidas | pilha `NULL` em empilhar/topo/desempilhar/destruir | 0 / `NULL` / sem efeito | idêntico | ok |
| T28 | M06 | `tests/test_pilha.c` (kit) | a,b empilhados e desempilhados | LIFO e `NULL` ao esvaziar | `test_pilha: OK` | ok |
| T29 | M06 | **teste próprio**: atividade 1 | A,B,C; topo; desempilhar; D | saída restante D,B,A | idêntico | ok |
| T30 | M06 | **teste próprio**: intercalação | 1000 empilhadas, desempilhando 2 a cada 3 | itens restantes saem em ordem decrescente; vazia ao fim | idêntico | ok |
| T31 | M06 | **teste próprio**: destruir após intercalar | 5 cargas, 2 desempilhadas e liberadas, destruir com callback | callback chamado 3 vezes | `liberadas == 3` | ok |

## M07 — Player
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T32 | M07 | navegação e ramificação (`test_m07.c`) | A,B,C; anterior ×3; avançar ×3; reproduzir B (mesma); reproduzir D | estados da tabela do enunciado; 0 nos limites | idêntico | ok |
| T33 | M07 | instâncias independentes | dois players compartilhando músicas | destruir um não afeta o outro | idêntico | ok |
| T34 | M07 | entradas inválidas | player/música `NULL`; destruir `NULL`; criar e destruir sem uso | 0 / `NULL` / sem efeito; estado preservado | idêntico | ok |
| T35 | M07 | **próprio**: mesma música em posições diferentes | A,B,A,B e voltar 3 vezes | A, B, A; depois 0 | idêntico | ok |
| T36 | M07 | **próprio**: mesma música preserva avanço | voltar uma vez, reproduzir a atual, avançar | avanço intacto | idêntico | ok |
| T37 | M07 | **próprio**: ramificação | A,B,C; voltar 2; reproduzir D | avanço descartado (`avançar` → 0); voltar chega a A e avançar a D | idêntico | ok |
| T38 | M07 | **próprio**: músicas no heap | 4 músicas via `musica_criar`; navegar; destruir o player | músicas intactas; liberadas só pelo dono (ASan) | idêntico | ok |
| T39 | M07 | **próprio**: sequência longa | 500 músicas; voltar até o início e avançar até o fim | cada passo na ordem correta; 0 nos limites | idêntico | ok |
| T40 | M07 | **falha de alocação**: `player_criar` | `malloc` falha na 1ª…5ª chamada | `NULL` e nenhum vazamento | idêntico | ok |
| T41 | M07 | **falha de alocação**: `reproduzir` | `malloc` falha ao empilhar a atual | 0; atual, histórico e avanço intactos | idêntico | ok |
| T42 | M07 | **falha de alocação**: `reproduzir` com avanço | idem, com avanço não vazio | 0; o avanço **não** foi perdido | idêntico | ok |
| T43 | M07 | **falha de alocação**: `anterior`/`avançar` | `malloc` falha ao empilhar no destino | 0; nada removido da origem; operação funciona na tentativa seguinte | idêntico | ok |

Comandos: `make test_m06`, `make test_m07`, `make test_missoes` (M02–M07) e `make test_proprios` (T29–T31, T35–T43).
Memória: todos compilados com `-std=c11 -Wall -Wextra -Wpedantic -Werror -g -Iinclude -fsanitize=address,undefined`; sem erros nem vazamentos (LeakSanitizer ativo junto ao AddressSanitizer). Os testes de falha (T40–T43) usam `-Wl,--wrap=malloc` (GNU ld, Linux), que roteia `malloc` por `__wrap_malloc` e permite falhar na N-ésima chamada.

Verificação por mutação (cada mutação aplicada no código e depois desfeita):
| Mutação | Detectada por |
|---|---|
| `transferir`: desempilhar a origem **antes** de empilhar no destino | só T43 (os testes do kit passam) |
| `reproduzir`: esvaziar o avanço **antes** de empilhar no histórico | só T42 (os testes do kit passam) |
| `reproduzir`: tratar a mesma música como nova (sempre empilhar) | T32 e T36 |
| `pilha_criar` sem `free(pilha)` na falha parcial | T40 (LeakSanitizer) |
| `pilha_destruir` sem `free(pilha)` | T24–T27 (LeakSanitizer) |

Observação: os testes fornecidos não simulam falha de alocação; por isso as duas primeiras mutações só são pegas pelos testes próprios T42 e T43.
Estado de `make test`: só `test_fila` falha (stub da M08).

## M08 — Fila e ponteiro `fim`
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T44 | M08 | FIFO e frente (`test_m08.c`) | frente/desenfileirar em vazia; enfileirar a,b; frente duas vezes; desenfileirar; enfileirar c; esvaziar; reutilizar | ordem de entrada = ordem de saída; frente não remove; `NULL` em vazia | idêntico | ok |
| T45 | M08 | instâncias independentes | duas filas (f e g) | operar em uma não afeta a outra | idêntico | ok |
| T46 | M08 | entradas inválidas | fila `NULL` em enfileirar/frente/desenfileirar/destruir | 0 / `NULL` / `NULL` / sem efeito | idêntico | ok |
| T47 | M08 | propriedade das cargas | 2 cargas no heap; desenfileirar 1 e liberar; destruir com callback | callback chamado 1 vez | `liberadas == 1` | ok |
| T48 | M08 | LSE mista (`test_m08.c`) | `inserir_inicio`, `inserir_fim`, `remover`, `inserir_ordenado` (com empate) e `remover_inicio` até esvaziar; reinserir | ordem e `tamanho` corretos; lista reutilizável | idêntico | ok |
| T49 | M08 | `tests/test_fila.c` (kit) | a,b enfileirados e desenfileirados | FIFO e `NULL` ao esvaziar | `test_fila: OK` | ok |
| T50 | M08 | **próprio**: invariantes do `fim` | vazia→1 nó; remover o único; inserir início em vazia; remover o último; remover o primeiro; ordenado em vazia, no final e em empate | invariantes (vazia, 1 nó, `fim->prox == NULL`, contagem) valem após cada passo | idêntico | ok |
| T51 | M08 | **próprio**: sequência aleatória | 200 listas × 500 operações (`inserir_inicio/fim/ordenado`, `remover_inicio`, `remover`), `srand(7)` | invariantes valem após **cada** operação | idêntico | ok |

Comandos: `make test_m08`, `make test_missoes` (M02–M08), `make test` e `make test_proprios` (T29–T31, T35–T43, T50–T51).
Memória: compilados com `-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined`; sem avisos, erros nem vazamentos (LeakSanitizer ativo junto ao AddressSanitizer).

Antes e depois da otimização (item 3 do enunciado):
| Etapa | `make test_m08` | Observação |
|---|---|---|
| A — fila sobre a LSE sem `fim` | aprovado | `lse_inserir_fim` percorre n nós: enfileirar O(n) |
| B — LSE com `fim` | aprovado, e M02–M07 sem regressão | enfileirar O(1) (justificativa por inspeção em `arquitetura.md`) |
Testes funcionais não medem complexidade; a prova de que não há percurso é a leitura de `lse_inserir_fim`.

Verificação por mutação (cada mutação aplicada em `lse.c` e depois desfeita; todas compilam):
| Mutação | Detectada por |
|---|---|
| `lse_remover_inicio`: não zerar `fim` ao remover o único nó | `test_m08` (`fifo`) e T50/T51 |
| `lse_remover`: não recuar `fim` ao remover o último | `test_m08` (`lista_mista`) e T50/T51 |
| `lse_inserir_ordenado`: não atualizar `fim` ao inserir no final | `test_m08` (`lista_mista`) e T50/T51 |
| `lse_inserir_inicio`: não definir `fim` na lista vazia | `test_m08` (`lista_mista`) e T50/T51 |

Observações: a falha de alocação da fila não é simulada (a fila só repassa o retorno 0 da LSE, que não altera ponteiros antes de alocar o nó). `fila_criar` com falha parcial (lista não alocada) também não tem teste automático.
Estado de `make test`: todos os testes passam (`test_musica`, `test_lse`, `test_pilha`, `test_fila`).

## M09 — Fila no player
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T52 | M09 | integração (`test_m09.c`) | enfileirar B,C; próximo; anterior; avançar | navegação não consome a fila | idêntico | ok |
| T53 | M09 | limites (`test_m09.c`) | player/música NULL; fila vazia; duplicatas; duas instâncias | 0/NULL; instâncias independentes | idêntico | ok |
| T54 | M09 | **próprio**: FIFO longa | 500 músicas | mesma ordem; 0 ao esvaziar | idêntico | ok |
| T55 | M09 | **próprio**: próxima igual à atual | avanço não vazio | consome a entrada, preserva avanço | idêntico | ok |
| T56 | M09 | **próprio**: próxima diferente | avanço não vazio | avanço descartado | idêntico | ok |
| T57 | M09 | **falha de malloc** | em enfileirar e em próximo | 0; atual e fila intactos | idêntico | ok |

## M10 — Persistência
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T58 | M10 | ida e volta (`test_m10.c`) | lista vazia; 3 músicas com duplicata; CRLF | campos e ordem preservados | idêntico | ok |
| T59 | M10 | inválidos (`test_m10.c`) | campos errados, overflow, linha longa, NUL | NULL | idêntico | ok |
| T60 | M10 | **próprio**: ida e volta | id negativo, duração 0, acentos e espaços | idênticos | idêntico | ok |
| T61 | M10 | **próprio**: limites | 79 e 80 bytes, INT_MIN/INT_MAX, CR solto, NUL após o último campo, diretório | só os válidos aceitos | idêntico | ok |
| T62 | M10 | **próprio**: falhas ao salvar | registro inválido, caminho inexistente, `/dev/full` | 0 | idêntico | ok |

## M11 — Integração
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T63 | M11 | `test_m11.c` | cenário obrigatório A, B, C com salvar e carregar | conforme enunciado | idêntico | ok |
| T64 | M11 | **próprio**: duas execuções | cadastrar, sair, abrir de novo | biblioteca recuperada | idêntico | ok |
| T65 | M11 | **próprio**: arquivo inválido | carregar durante a sessão; abrir como padrão | sessão e arquivo preservados | idêntico | ok |
| T66 | M11 | **próprio**: vazios e entradas inválidas | comandos em estruturas vazias, letras, posição inexistente | mensagem, sem encerrar | idêntico | ok |
| T67 | M11 | **próprio**: IDs duplicados | buscar ID 7 repetido | mostra os dois | idêntico | ok |

Ambiente: Ubuntu 24.04, GCC 13.3.0. Comandos: `make test`, `make test_missoes`, `make test_proprios`, `make test_app`, `make test_m11_san`, todos aprovados. M02–M10 e a aplicação (versão anterior aos testes T54–T56 e T60–T62) também foram compilados com ASan/UBSan, sem diagnósticos.

Verificação por mutação (aplicada e desfeita):
| Mutação | Detectada por |
|---|---|
| retirar da fila antes de reproduzir | `test_proprios` (T57) |
| ignorar o retorno de `fclose` | `test_proprios` (T62) |
| aceitar byte NUL | `test_proprios` (T61) |
| sobrescrever arquivo ilegível ao sair | `test_app` (T65) |

Correção feita durante os testes: a mutação do NUL passava despercebida; foi acrescentado o caso com NUL após o último campo.

## Evidências M11
Dupla: Guilherme Oliveira de Souza / Caio Sam Catique Bentes | Commit: ___ | Ambiente: ___

Duas execuções (saída resumida, arquivo `build/ev.txt`):
```
Execução 1: Cadastrada. / Cadastrada. / Biblioteca salva em build/ev.txt.
Arquivo:    1;A;Artista A;10
            2;B;Artista B;20
Execução 2: 2 música(s) carregada(s).
            Tocando: [1] A - Artista A (10s)
            Erro ao carregar build/ruim.txt. Sessão mantida.
            Tocando: [1] A - Artista A (10s)
```

Limitações: sem exclusão de músicas; salvamento não atômico; fila e histórico não persistem; falha de `malloc` durante a carga não é simulada.

### Roteiro de demonstração (M12)
1. `make && ./build/miniplayer`; cadastrar A, B, C.
2. Reproduzir 1; enfileirar 2 e 3; próximo; anterior; ver próxima (C); avançar; anterior; próximo; avançar (falha).
3. Opção 0; abrir de novo e listar.
4. Carregar um arquivo inválido e mostrar que a sessão continua.
5. `make test_missoes test_proprios test_app`.
