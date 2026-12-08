# Diário de bordo

## Missão M01 — 11/11
- Integrantes e papéis: Caio Sam Catique Bentes(criador) / Guilherme Oliveira de Souza (revisador)
- Objetivo: Desenvolvimento de um mini player de música utilizando conceitos de estruturas de dados dinâmicas.
- O que implementamos: `musica_criar` e `musica_destruir`, e `musica_imprimir` (pedida pelo professor ao final da aula).
- Decisão técnica e justificativa: a função de impressão foi requisitada pelo professor. Na revisão final, a cópia de strings passou de `strcpy` para cópia truncada com `'\0'` garantido (o kit pedia "cópia segura de strings"), e `musica_destruir` passou a aceitar `NULL`.
- Problema encontrado e solução: `musica.c` usava `assert`, `strcpy` e `printf` sem os `#include` correspondentes (não linkava); corrigido com `<assert.h>`/`<string.h>`/`<stdio.h>`. `musica_imprimir` não estava declarada em `musica.h`; declarada.
- Evidências de testes: `tests/test_musica.c` passa, inclusive com ASan/UBSan.
- Próxima ação: M02.

## Missão M02 — 13/11
- Integrantes e papéis: Guilherme Oliveira de Souza (criador) / Caio Sam Catique Bentes(revisador)
- Objetivo: lista vazia (`lse_criar`, `lse_tamanho`, `lse_primeiro`, `lse_destruir`).
- O que implementamos: as quatro funções em `src/lse.c`.
- Decisão técnica: `lse_tamanho(NULL)` devolve 0 em vez de abortar com `assert` (um `assert` some com `-DNDEBUG`; devolver 0 é consistente com `lse_primeiro(NULL)`).
- Problema encontrado e solução: o `lse.c` entregue tinha assinaturas sem `const` diferentes de `lse.h` (erro "conflicting types"), `lse_destruir` declarada como `void *` sem retornar valor, `lse_criar` deixava um campo `fim` não inicializado, e `lse_inserir_inicio` estava definida duas vezes. Corrigido alinhando ao `.h` e removendo o `fim` (a M04 proíbe o ponteiro `fim`).
- Evidências de testes: antes — `make -f missoes/M02/Makefile.incremental test_m02` não compilava; depois — "M02: teste de contrato passou."
- Próxima ação: M03.

## Missão M03 — 16/11
- Integrantes e papéis: Caio Sam Catique Bentes(criador) / Guilherme Oliveira de Souza (revisador)
- Objetivo: inserção no início, percurso por callback e destruição com destrutor opcional.
- O que implementamos: `lse_inserir_inicio` (com verificação de `lista == NULL` e de `malloc`), `lse_percorrer`, `lse_destruir` completo; testes de `missoes/M03/test_m03.c` (os `assert(1==0)` do modelo foram substituídos por testes reais).
- Decisão técnica: carga `NULL` é permitida (um nó ainda é um nó), com a ambiguidade documentada em `contratos.md`.
- Problema encontrado e solução: o enunciado declara `typedef ... t_lse_visitar` mas usa `t_visitar` no protótipo. Mantivemos `t_lse_visitar` e adicionamos `typedef t_lse_visitar t_visitar;` para aceitar os dois nomes. Também havia `lse_inserir_inicio` duplicada (stub de M04 sobrando), removida.
- Evidências de testes: "M03: todos os testes passaram."; ASan/UBSan sem erros.
- Quem libera o quê: a lista libera os nós; a carga é do chamador (ou do destrutor, se informado).
- Próxima ação: M04.

## Missão M04 — 18/11
- Integrantes e papéis: Guilherme Oliveira de Souza (criador) / Caio Sam Catique Bentes(revisador)
- Objetivo: `lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio`.
- O que implementamos: as quatro operações sem ponteiro `fim` (inserção O(n)); testes completos em `missoes/M04/test_m04.c`, incluindo chave duplicada, remoção de único elemento e reinserção.
- Decisão técnica: `lse_remover` usa ponteiro `anterior` e remove só a primeira ocorrência; libera só o nó.
- Problema encontrado e solução: `test_m04.c` usava `t_musica` sem declará-lo, embora definisse `musica_t` localmente; trocamos o uso para `musica_t` (mantém o teste da lista independente de `musica.h`). As asserções originais foram mantidas.
- Evidências de testes: M02, M03, M04 e `tests/test_lse.c` passam; também com `-Werror`, ASan e UBSan. Mutações no código (esquecer `tamanho--`, não religar `anterior->prox`) são detectadas pelo teste da M04.
- Próxima ação: M05 (`lse_inserir_ordenado`, ainda stub).



## Missão M05 — 23/11
- Integrantes e papéis:  Caio Sam Catique Bentes(criador) / Guilherme Oliveira de Souza (revisador)
- Objetivo: implementar a inserção ordenada genérica (`lse_inserir_ordenado`), estável, sem expor `t_elem` e sem alterar a lista em caso de falha.
- O que implementamos: a função em `src/lse.c` (validação, criação do nó, laço com `anterior`/`atual`, ligação do novo nó e `tamanho++`) e os testes de `missoes/M05/test_m05.c`, substituindo os `assert(1==0)` do modelo por casos reais.
- Decisão técnica e justificativa: o laço avança enquanto `comparar(atual->carga, carga) <= 0`, para que elementos iguais mantenham a ordem de chegada (estabilidade). O nó é criado antes de percorrer a lista, para que uma falha de `malloc` não deixe a lista alterada. Mantivemos o tipo `t_comparador` do kit.
- Problema encontrado e solução: na primeira versão, a linha `anterior->prox = novo` era executada sempre, inclusive quando `anterior == NULL` (lista vazia ou inserção no início), o que acessaria um ponteiro nulo. Corrigimos com um `if/else`: se `anterior == NULL`, `lista->inicio = novo`; caso contrário, `anterior->prox = novo`.
- Evidências de testes: `make test_m05` imprime "M05: todos os testes passaram."; regressão com `make test_m03` e `make test_m04`; execução com `-fsanitize=address,undefined` sem erros.
- Próxima ação: M06 (pilha por composição sobre a lista).



## Missão M06 — 25/11
- Integrantes e papéis: Guilherme Oliveira de Souza (criador) / Caio Sam Catique Bentes (revisador) 
- Objetivo: TAD Pilha genérica (LIFO) por composição sobre a LSE, sem acessar `t_elem` nem duplicar encadeamento.
- O que implementamos: as cinco funções de `src/pilha.c` (`criar`, `empilhar`, `desempilhar`, `topo`, `destruir`) e o teste próprio `tests/test_pilha_intercalacao.c` (cenário da atividade 1, 1000 operações intercaladas contra um modelo de contagem, destruição com callback após desempilhar).
- Decisão técnica e justificativa: o topo é o **início** da lista, pois é lá que a LSE insere/remove em O(1) (não temos ponteiro `fim`). `pilha_criar` libera a pilha se `lse_criar` falhar (falha parcial). A pilha não valida carga `NULL`: documentamos que cargas devem ser não nulas.
- Problema encontrado e solução: o stub retornava `NULL` em `pilha_criar`, então todo teste abortava no primeiro `assert`; além disso `<stdlib.h>` precisava ser incluído para `malloc`/`free`. A regressão (M03–M05, `test_lse`, `test_musica`) segue passando.
- Evidências de testes: `make test_m06` → "M06: todos os testes passaram."; `make test_proprios`; ASan/UBSan sem erros. Mutação (esquecer o `free(pilha)` em `pilha_destruir`) é detectada pelo LeakSanitizer.
- Próxima ação: M07 (player com duas pilhas).

## Missão M07 — 27/11
- Integrantes e papéis: Caio Sam Catique Bentes (criador) / Guilherme Oliveira de Souza (revisador) 
- Objetivo: navegação anterior/avançar com duas instâncias independentes de `t_pilha`, sem violar encapsulamento e sem liberar músicas.
- O que implementamos: `include/player.h` e `src/player.c` (`player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual`, `player_destruir`); testes próprios `tests/test_player_proprio.c` e `tests/test_player_falhas.c`; alvos `test_proprios` e `test_missoes` no Makefile.
- Decisão técnica e justificativa: `anterior` e `avançar` compartilham a rotina privada `transferir(origem, destino)`, que **consulta o topo, empilha no destino e só depois remove da origem**; assim, se `malloc` falhar, nada foi alterado. Em `reproduzir`, a atual é empilhada **antes** de esvaziar o avanço, para que uma falha não destrua o "futuro". Selecionar a mesma referência é sucesso sem efeito.
- Problema encontrado e solução: o Makefile principal não tinha o alvo `test_missoes` exigido pelos enunciados; criamos `test_missoes: test_m02 $(TESTES_MISSOES)` depois do `-include` (a variável só existe depois dele). Os testes fornecidos **não** detectam a ordem errada das operações (nem simulam falha de `malloc`); por isso criamos um teste com `-Wl,--wrap=malloc` que força falhas.
- Evidências de testes: `make test_m07` → "M07: todos os testes passaram."; `make test_missoes` (M02–M07) e `make test_proprios` passam, com ASan/UBSan e LeakSanitizer. Mutações detectadas: desempilhar a origem antes de empilhar o destino; esvaziar o avanço antes de empilhar no histórico (ambas só pelo teste de falhas); tratar a mesma música como nova (pelos testes de navegação); esquecer o `free` em `pilha_criar` na falha parcial (LeakSanitizer).
- Dificuldade/dúvida em aberto: como evitar referências pendentes quando a biblioteca excluir uma música (ver `arquitetura.md`, M07). Fica para a integração (M09).
- Próxima ação: M08 (fila).

## Missão M08 — 30/11
- Integrantes e papéis: Guilherme Oliveira de Souza (criador) / Caio Sam Catique Bentes (revisador) 
- Objetivo: TAD Fila genérica (FIFO) por composição sobre a LSE (etapa A) e, depois, otimizar `lse_inserir_fim` para O(1) com o ponteiro `fim`, sem mudar a API (etapa B).
- O que implementamos: as cinco funções de `src/fila.c`; em `src/lse.c`, o campo privado `t_elem *fim` e a revisão de todas as funções que alteram a estrutura (`criar`, `inserir_inicio`, `inserir_fim`, `inserir_ordenado`, `remover_inicio`, `remover`); o teste próprio `tests/test_lse_fim.c` e o alvo dele em `test_proprios`.
- Decisão técnica e justificativa: a frente da fila é o **início** da lista e a traseira é o **fim**, porque a remoção no início já era O(1) e só a inserção no fim era O(n). Etapa A antes da B, para provar a fila com a LSE antiga e depois ver que a otimização não quebra nada. `fim` só existe em `lse.c`; o `lse.h` e os contratos anteriores não mudaram. Em `lse_remover`, se o nó removido é o último, `fim` recua para `anterior` (que já é `NULL` quando o nó era o único).
- Problema encontrado e solução: o stub de `fila_criar` retornava `NULL`, então `test_fila` e `test_m08` abortavam no primeiro `assert`. O risco principal da etapa B é esquecer `fim` em alguma mutação, e os testes fornecidos podem não pegar tudo; por isso o teste próprio confere os invariantes (vazia, um nó, `fim->prox == NULL`, contagem de nós) **depois de cada operação**, inclusive numa sequência aleatória de 200 listas × 500 operações.
- Evidências de testes: `make test_m08` antes e depois da otimização → "M08: testes aprovados"; `make test_missoes` (M02–M08), `make test` e `make test_proprios` passam, com ASan/UBSan e LeakSanitizer. Mutações detectadas (ver `relatorio-testes.md`): esquecer `fim = NULL` ao remover o único nó, não recuar `fim` ao remover o último, não atualizar `fim` em `inserir_ordenado` e não definir `fim` em `inserir_inicio` na lista vazia.
- Dificuldade/dúvida em aberto: a falha de `malloc` na fila não é simulada (só `player` tem teste com `--wrap=malloc`); a fila herda o comportamento da LSE, que já retorna 0 antes de alterar ponteiros. Como a fila vai evitar referências pendentes quando a biblioteca excluir uma música enfileirada fica para a integração (M09).
- Próxima ação: M09 (integração da fila com o `player`).

## Missão M09 — 02/12
- Integrantes e papéis: Guilherme Oliveira de Souza / Caio Sam Catique Bentes (preencher papéis)
- Objetivo: integrar a fila ao `player`.
- O que implementamos: `player_enfileirar`, `player_proxima`, `player_proximo`.
- Decisão técnica e justificativa: consultar, reproduzir e só então retirar, para preservar o estado em falha.
- Problema encontrado e solução: `player.c` passou a depender de `fila.c` e o teste da M07 não linkava; o Makefile principal acrescenta a dependência.
- Evidências de testes: T52–T57.
- Próxima ação: M10.

## Missão M10 — 04/12
- Integrantes e papéis: Guilherme Oliveira de Souza / Caio Sam Catique Bentes (preencher papéis)
- Objetivo: salvar e carregar a biblioteca.
- O que implementamos: módulo `persistencia`.
- Decisão técnica e justificativa: validar antes de abrir com `w`; carregar em lista nova.
- Problema encontrado e solução: o teste de NUL do kit não distinguia se o NUL era checado; caso próprio acrescentado.
- Evidências de testes: T58–T62.
- Próxima ação: M11.

## Missão M11 — 07/12
- Integrantes e papéis: Guilherme Oliveira de Souza / Caio Sam Catique Bentes (preencher papéis)
- Objetivo: aplicação executável e testes finais.
- O que implementamos: menu em `miniplayer.c` e `tests/test_app.sh`.
- Decisão técnica e justificativa: seleção por posição (IDs duplicados); não sobrescrever arquivo ilegível.
- Problema encontrado e solução: a aplicação precisava ligar todos os módulos; alvo do Makefile atualizado.
- Evidências de testes: T63–T67 e evidências no relatório.
- Próxima ação: apresentação M12.

Uso de assistência: o código, os testes e esta documentação das missões M09–M11 foram elaborados com auxílio do Claude (IA).
