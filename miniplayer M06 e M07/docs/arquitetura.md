# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| player | Música atual, histórico e navegação (M07) | pilha, musica |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (Player, Fila) ; Player → (Pilha ×2, Música) ; Pilha/Fila → LSE → t_elem interno.

## Decisões técnicas (preencher)
- Por que `void *`?
- Quem é dono das cargas?
- Como tratar referências compartilhadas?
- Quando adicionar ponteiro `fim`?

---
## M01 — Módulo `musica`
`musica` só depende da biblioteca padrão e não conhece a lista. A música **copia** seus textos (arrays `char[80]`), então não há dono compartilhado de strings.

## M02 — Decisões técnicas (respostas às perguntas acima)
- **Por que `void *`?** Para a lista guardar qualquer tipo (int, `t_musica`…) sem conhecer o tipo; comparações e destruição vêm por callback.
- **Quem é dono das cargas?** Quem as cria. A lista é dona só dos nós. Biblioteca possui as músicas; fila e histórico só as referenciam.
- **Referências compartilhadas:** antes de destruir uma música, removê-la de fila/histórico (ver README).
- **Quando adicionar `fim`?** Não na M04 (`inserir_fim` é O(n)); só como otimização opcional na M08 (fila).
- `t_elem` e `struct lse` ficam em `lse.c`; `lse.h` expõe apenas `t_lse` opaco.

## M03 — Encadeamento
```
lista -> [inicio] --> [carga|prox] --> [carga|prox] --> [carga|NULL]
         tamanho=3
inserir_inicio(X):  novo->prox = inicio;  inicio = novo;  tamanho++
```
`lse_percorrer` oferece iteração por callback sem expor `t_elem`.

## M04 — Ponteiros alterados em cada operação
```
vazia:        inicio=NULL, tamanho=0
um nó:        inicio -> [A|NULL]
três nós:     inicio -> [A] -> [B] -> [C] -> NULL

inserir_fim:      ultimo->prox = novo   (vazia: inicio = novo)
remover cabeça:   inicio = A->prox
remover meio (B): A->prox = B->prox
remover cauda(C): B->prox = NULL        (o anterior passa a ser o último)
remover único:    inicio = NULL, tamanho = 0
```
Em todos os casos: `tamanho--`, `free(nó)`, e a carga é devolvida (não liberada).


---
## M05 — Inserção ordenada
A operação usa dois ponteiros auxiliares: `atual` (nó examinado) e `anterior` (o nó imediatamente antes dele). Como a lista é simplesmente encadeada, é preciso guardar `anterior` enquanto se anda, porque um nó não conhece o nó que aponta para ele. Quando o laço para, o novo nó deve ficar **entre** `anterior` e `atual`.

Pseudocódigo:
```
novo = criar_no(carga)            // antes de mexer na lista
anterior = NULL
atual = lista->inicio
enquanto atual != NULL e comparar(atual->carga, carga) <= 0:
    anterior = atual
    atual = atual->prox
novo->prox = atual                // vale para todos os casos
se anterior == NULL: lista->inicio = novo
senão:               anterior->prox = novo
tamanho++
```

Os quatro casos (cada desenho mostra o estado ao fim do laço e o resultado):
```
1) Lista vazia — inserir 5
   anterior = NULL, atual = NULL
   novo->prox = NULL;  lista->inicio = novo
   resultado: inicio -> [5] -> NULL

2) Início — inserir 3 em [8] -> [12]
   anterior = NULL, atual = [8]      (8 > 3, o laço nem avança)
   novo->prox = [8];  lista->inicio = novo
   resultado: inicio -> [3] -> [8] -> [12]

3) Meio — inserir 10 em [3] -> [8] -> [12]
   anterior = [8], atual = [12]      (12 > 10, o laço para)
   novo->prox = [12];  anterior->prox = novo
   resultado: [3] -> [8] -> [10] -> [12]

4) Fim — inserir 20 em [3] -> [8] -> [12]
   anterior = [12], atual = NULL     (o laço percorre tudo)
   novo->prox = NULL;  anterior->prox = novo
   resultado: [3] -> [8] -> [12] -> [20] -> NULL
```

Em todos os casos o novo nó aponta para `atual`. O que muda é **quem aponta para o novo nó**: `lista->inicio` quando `anterior == NULL` (não existe nó antes) e `anterior->prox` caso contrário.

Respostas às questões de reflexão:
- **Por que inserir no início é O(1) e a ordenada pode ser O(n)?** A inserção no início só mexe em `inicio`, sem percorrer nada. A ordenada precisa achar a posição, e no pior caso (elemento maior que todos) o laço visita todos os nós.
- **Risco de usar critérios diferentes na mesma lista:** a operação supõe que a lista já está ordenada pelo critério recebido. Se a lista foi montada por id e a próxima inserção usa título, o laço pode parar numa posição que não respeita nenhum dos dois critérios, e a lista deixa de estar ordenada.
- **Como o comparador permite ordenar por título, duração ou id sem alterar `lse.c`:** a lista é genérica (`void *`) e não conhece `t_musica`. Quem sabe olhar dentro da carga é a função de comparação, passada por parâmetro. Trocar o critério é trocar a função, sem mexer na lista.
- **O que ocorre com a ordem relativa de chaves iguais?** É preservada: o novo entra depois dos iguais (`<= 0`). Com `< 0` o novo entraria antes dos iguais e a ordem de chegada se perderia.


---
## M06 — Pilha por composição
`t_pilha` é um tipo opaco: `struct pilha { t_lse *lista; };` fica privada em `pilha.c`. A pilha **tem uma** lista (composição) e só chama a interface pública de `lse.h`; ela não conhece `t_elem` nem repete encadeamento.

```
pilha -> lista -> inicio -> [C] -> [B] -> [A] -> NULL
                  (topo)                 (base)
empilhar  = lse_inserir_inicio     O(1)
desempilhar = lse_remover_inicio   O(1)
topo      = lse_primeiro           O(1)
destruir  = lse_destruir + free    O(n)
```
O topo é o **início** da lista porque é onde a LSE insere/remove em O(1) (sem ponteiro `fim`, mexer no fim custaria O(n)).

Atividade 1 (A, B, C, topo, desempilhar, D):
```
empilhar A,B,C:   topo -> C B A        topo() = C   (não remove)
desempilhar:      devolve C;  topo -> B A
empilhar D:       topo -> D B A        ordem de saída restante: D, B, A
```
Propriedade das cargas: a pilha **não copia** e só destrói cargas se `pilha_destruir` receber callback. Com `NULL`, as cargas são referências emprestadas (caso do histórico, em que a biblioteca é dona das músicas).

Falha parcial em `pilha_criar`: se `malloc` da pilha dá certo mas `lse_criar` falha, a pilha é liberada antes de devolver `NULL`.

Respostas às questões de reflexão:
- **Por que O(1) no início e qual o custo de remover no fim de uma LSE?** Inserir/remover no início só altera `inicio` (e `tamanho`), sem percorrer. Remover o último nó exige achar o **penúltimo** (um nó não aponta para trás), logo percorrer a lista: O(n) sem ponteiro `fim`; mesmo com `fim`, continuaria O(n), pois o penúltimo ainda precisa ser achado.
- **Por que o topo não pode remover?** Consultar é leitura: não deve mudar o estado nem passar a propriedade da carga ao chamador. Quem quer remover usa `desempilhar`. É isso que o `player` usa para espiar antes de efetivar uma transferência.
- **Por que destruir a pilha do histórico não libera as músicas?** As músicas pertencem à biblioteca; o histórico guarda só referências. Liberá-las deixaria referências pendentes na biblioteca e causaria liberação dupla.
- **Composição vs duplicação:** compor é delegar à LSE já testada (uma única implementação de encadeamento, um único lugar para corrigir erros); duplicar seria reescrever nós e ponteiros na pilha, com risco de divergência e mais código para testar.

---
## M07 — Player: histórico e navegação
`t_player` (opaco, em `player.c`) tem três campos privados: `t_musica *atual`, `t_pilha *historico` e `t_pilha *avanco`. Usa **somente** a interface de `pilha.h`.

Invariantes:
1. `atual == NULL` ⇒ histórico e avanço vazios.
2. As pilhas nunca guardam `NULL`.
3. Nenhuma música é liberada pelo player (as pilhas são destruídas com callback `NULL`).

Estado da pilha (base → topo) para o exemplo do enunciado:
```
ação            histórico  atual  avanço
reproduzir A    —          A      —
reproduzir B    A          B      —
reproduzir C    A,B        C      —
anterior        A          B      C
anterior        —          A      C,B
avançar         A          B      C
reproduzir D    A,B        D      —     (avanço esvaziado)
```
`anterior` e `avançar` usam a mesma rotina privada `transferir(origem, destino)`, na ordem **segura contra falha de alocação**:
1. `topo(origem)` — só consulta; se `NULL`, retorna 0 sem mexer em nada;
2. `empilhar(destino, atual)` — se falhar, retorna 0 e **nada mudou**;
3. `desempilhar(origem)` e `atual = proxima` — não alocam, não podem falhar.

`reproduzir` segue a mesma lógica: primeiro empilha a atual no histórico (se falhar, retorna 0 com o estado intacto, avanço incluído) e só depois troca a atual e esvazia o avanço.

Complexidade: `criar` O(1); `anterior`/`avançar` O(1) (um topo, um empilhar, um desempilhar); `reproduzir` O(1) se o avanço está vazio e **O(k)** quando descarta k itens do avanço (esvaziar desempilha um a um); `atual` O(1); `destruir` O(h + a), tamanhos das duas pilhas.

Análise de falhas de alocação (`malloc` retornando `NULL`):
| Operação | O que aloca | Se falhar |
|---|---|---|
| `player_criar` | player, 2 × (pilha + lista) | libera o que já foi alocado e devolve `NULL` |
| `player_reproduzir` | 1 nó no histórico | retorna 0; atual, histórico e avanço intactos |
| `player_anterior` / `player_avancar` | 1 nó na pilha de destino | retorna 0; nada removido da origem |
| demais | nada | — |
O kit não simula falhas; o teste próprio `tests/test_player_falhas.c` força a falha com `-Wl,--wrap=malloc`.

Respostas às questões de reflexão:
- **Por que anterior/avançar são O(1)?** Cada um faz um número constante de operações O(1) de pilha, independentemente do tamanho do histórico.
- **Por que selecionar outra música pode custar O(k)?** Porque o avanço (k itens) precisa ser esvaziado e a pilha só permite desempilhar um item por vez.
- **Como impedir referências pendentes se a biblioteca excluir uma música?** Nesta missão isso não é tratado (o enunciado pede só não excluir enquanto referenciada). Opções para missões futuras: (a) a biblioteca chama uma operação do player para "esquecer" a música antes de destruí-la (com a interface atual da pilha só dá para reconstruir as pilhas desempilhando para uma auxiliar e filtrando); (b) guardar `id` em vez de ponteiro e buscar na biblioteca; (c) contagem de referências.
- **A mesma música pode aparecer em posições diferentes do histórico?** Sim: tocar A, B, A, B deixa o histórico A,B,A. A pilha guarda referências por posição, sem exigir unicidade (testado em `tests/test_player_proprio.c`). Só **não** se empilha a atual quando ela é selecionada de novo em sequência (mesma referência).
