#include "miniplayer.h"
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_ENTRADA 256

typedef struct {
    t_lse *biblioteca;          
    t_player *player;           
} t_sessao;

void miniplayer_exibir_apresentacao(void) {
    puts("MiniPlayer — projeto progressivo ICC002");
    puts("Reprodução simulada.");
}

static int ler_texto(const char *rotulo, char s[TAM_ENTRADA]) {
    printf("%s: ", rotulo);
    fflush(stdout);
    if (fgets(s, TAM_ENTRADA, stdin) == NULL) {
        return -1;
    }
    if (strchr(s, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        puts("Entrada longa demais.");
        return 0;
    }
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}

static int ler_int(const char *rotulo, int *saida) {
    char s[TAM_ENTRADA];
    if (ler_texto(rotulo, s) != 1) {
        return 0;
    }
    char *fim;
    errno = 0;
    long v = strtol(s, &fim, 10);
    if (fim == s || *fim != '\0' || errno == ERANGE ||
        v < INT_MIN || v > INT_MAX) {
        puts("Número inválido.");
        return 0;
    }
    *saida = (int)v;
    return 1;
}

static int ler_campo(const char *rotulo, char s[TAM_ENTRADA]) {
    if (ler_texto(rotulo, s) != 1) {
        return 0;
    }
    size_t n = strlen(s);
    if (n == 0 || n >= MUSICA_TAM_TEXTO || strchr(s, ';') != NULL) {
        puts("Use de 1 a 79 bytes, sem ';'.");
        return 0;
    }
    return 1;
}


static struct {
    int posicao;
    int alvo;
    int achados;
    t_musica *musica;
} busca;

static void mostrar(const char *rotulo, const t_musica *m) {
    printf("%s[%d] %s - %s (%ds)\n",
           rotulo, m->id, m->titulo, m->artista, m->duracao);
}

static void listar_uma(void *carga) {
    printf("%d) ", ++busca.posicao);
    mostrar("", carga);
}

static void achar_posicao(void *carga) {
    if (++busca.posicao == busca.alvo) {
        busca.musica = carga;
    }
}

static void achar_id(void *carga) {
    const t_musica *m = carga;
    busca.posicao++;
    if (m->id == busca.alvo) {
        printf("%d) ", busca.posicao);
        mostrar("", m);
        busca.achados++;
    }
}

static t_musica *escolher(const t_sessao *s) {
    int pos;
    if (!ler_int("Posição na biblioteca", &pos)) {
        return NULL;
    }
    busca.posicao = 0;
    busca.alvo = pos;
    busca.musica = NULL;
    lse_percorrer(s->biblioteca, achar_posicao);
    if (busca.musica == NULL) {
        puts("Posição inexistente.");
    }
    return busca.musica;
}
static void cadastrar(t_sessao *s) {
    int id, duracao;
    char titulo[TAM_ENTRADA], artista[TAM_ENTRADA];
    if (!ler_int("ID", &id) || !ler_campo("Título", titulo) ||
        !ler_campo("Artista", artista) ||
        !ler_int("Duração (s)", &duracao)) {
        return;
    }
    if (duracao < 0) {
        puts("Duração não pode ser negativa.");
        return;
    }
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL || !lse_inserir_fim(s->biblioteca, m)) {
        musica_destruir(m);
        puts("Falha ao cadastrar.");
        return;
    }
    puts("Cadastrada.");
}

static void listar(const t_sessao *s) {
    if (lse_tamanho(s->biblioteca) == 0) {
        puts("Biblioteca vazia.");
        return;
    }
    busca.posicao = 0;
    lse_percorrer(s->biblioteca, listar_uma);
}

static void localizar(const t_sessao *s) {
    int id;
    if (!ler_int("ID", &id)) {
        return;
    }
    busca.posicao = 0;
    busca.alvo = id;
    busca.achados = 0;
    lse_percorrer(s->biblioteca, achar_id);
    if (busca.achados == 0) {
        puts("Nenhuma música com esse ID.");
    }
}

static void exibir_atual(const t_sessao *s) {
    const t_musica *m = player_atual(s->player);
    if (m == NULL) {
        puts("Nada tocando.");
    } else {
        mostrar("Tocando: ", m);
    }
}

static int salvar(const t_sessao *s, const char *caminho) {
    if (!biblioteca_salvar(s->biblioteca, caminho)) {
        printf("Erro ao salvar em %s.\n", caminho);
        return 0;
    }
    printf("Biblioteca salva em %s.\n", caminho);
    return 1;
}

static int carregar(t_sessao *s, const char *caminho) {
    t_lse *nova = biblioteca_carregar(caminho);
    if (nova == NULL) {
        printf("Erro ao carregar %s. Sessão mantida.\n", caminho);
        return 0;
    }
    t_player *novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        puts("Sem memória. Sessão mantida.");
        return 0;
    }
    player_destruir(s->player);                       
    lse_destruir(s->biblioteca, musica_destruir);   
    s->biblioteca = nova;
    s->player = novo;
    printf("%d música(s) carregada(s).\n", lse_tamanho(nova));
    return 1;
}

static void exibir_menu(void) {
    puts("\n 1 Cadastrar   2 Listar      3 Buscar ID");
    puts(" 4 Reproduzir  5 Atual       6 Enfileirar");
    puts(" 7 Ver próxima 8 Próximo     9 Anterior");
    puts("10 Avançar    11 Salvar     12 Carregar");
    puts(" 0 Salvar e sair");
}

int miniplayer_executar(const char *caminho) {
    t_sessao s = {lse_criar(), player_criar()};
    if (s.biblioteca == NULL || s.player == NULL) {
        player_destruir(s.player);
        lse_destruir(s.biblioteca, musica_destruir);
        puts("Sem memória.");
        return 1;
    }

    int salvar_ao_sair = 1;
    FILE *f = fopen(caminho, "r");
    if (f != NULL) {
        fclose(f);
        salvar_ao_sair = carregar(&s, caminho);
    } else if (errno != ENOENT) {
        salvar_ao_sair = 0;
        printf("Não foi possível abrir %s.\n", caminho);
    }

    int status = 0;
    for (;;) {
        char entrada[TAM_ENTRADA], outro[TAM_ENTRADA];
        t_musica *m;
        exibir_menu();
        int r = ler_texto("Opção", entrada);
        if (r == 0) {
            continue;
        }
        if (r == -1 || strcmp(entrada, "0") == 0) {
            if (!salvar_ao_sair) {
                puts("Arquivo original preservado (nada foi salvo).");
                break;
            }
            if (salvar(&s, caminho)) {
                break;
            }
            if (r == -1 || (ler_texto("Sair sem salvar? (s/n)", outro) != 0 &&
                            (strcmp(outro, "s") == 0 || feof(stdin)))) {
                status = 1;
                break;
            }
            continue;
        }

        if (strcmp(entrada, "1") == 0) {
            cadastrar(&s);
        } else if (strcmp(entrada, "2") == 0) {
            listar(&s);
        } else if (strcmp(entrada, "3") == 0) {
            localizar(&s);
        } else if (strcmp(entrada, "4") == 0) {
            if ((m = escolher(&s)) != NULL) {
                if (player_reproduzir(s.player, m)) {
                    exibir_atual(&s);
                } else {
                    puts("Falha ao reproduzir.");
                }
            }
        } else if (strcmp(entrada, "5") == 0) {
            exibir_atual(&s);
        } else if (strcmp(entrada, "6") == 0) {
            if ((m = escolher(&s)) != NULL) {
                puts(player_enfileirar(s.player, m) ? "Enfileirada."
                                                    : "Falha ao enfileirar.");
            }
        } else if (strcmp(entrada, "7") == 0) {
            if ((m = player_proxima(s.player)) != NULL) {
                mostrar("Próxima: ", m);
            } else {
                puts("Fila vazia.");
            }
        } else if (strcmp(entrada, "8") == 0) {
            if (player_proximo(s.player)) {
                exibir_atual(&s);
            } else {
                puts("Não há próxima (fila vazia ou falha).");
            }
        } else if (strcmp(entrada, "9") == 0) {
            if (player_anterior(s.player)) {
                exibir_atual(&s);
            } else {
                puts("Não há anterior.");
            }
        } else if (strcmp(entrada, "10") == 0) {
            if (player_avancar(s.player)) {
                exibir_atual(&s);
            } else {
                puts("Não há como avançar.");
            }
        } else if (strcmp(entrada, "11") == 0) {
            if (salvar(&s, caminho)) {
                salvar_ao_sair = 1;
            }
        } else if (strcmp(entrada, "12") == 0) {
            if (ler_texto("Arquivo (Enter = padrão)", outro) == 1 &&
                carregar(&s, outro[0] != '\0' ? outro : caminho)) {
                salvar_ao_sair = 1;
            }
        } else {
            puts("Opção inválida.");
        }
    }

    player_destruir(s.player);
    lse_destruir(s.biblioteca, musica_destruir);
    return status;
}
