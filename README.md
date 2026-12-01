# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Estado atual
Concluídas: **M01** (música), **M02–M05** (LSE completa, incluindo inserção ordenada), **M06** (pilha por composição sobre a LSE), **M07** (`player`: histórico e navegação com duas pilhas) e **M08** (fila por composição e ponteiro `fim` na LSE: enfileirar em O(1)).
Pendente: integração da fila com o `player` (M09).

## Compilação
`make` e `./build/miniplayer`.

## Testes
```bash
make build/test_musica && ./build/test_musica   
make test_m02 test_m03 test_m04 test_m05 test_m06 test_m07 test_m08
make test_missoes      # todas as missões (M02–M08)
make test_proprios     # testes próprios M06/M07/M08 (ASan/UBSan; inclui falha de malloc e invariantes do fim)
make test              # testes do kit (musica, lse, pilha, fila)
```

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- A LSE guarda `inicio` e `fim` (privados): inserir no fim é O(1); remover o último nó continua O(n).
- `player` usa duas pilhas (histórico e avanço) e guarda só referências; nunca libera músicas.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.