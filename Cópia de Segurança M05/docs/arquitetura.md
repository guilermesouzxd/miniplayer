# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.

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
