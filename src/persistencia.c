#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_LINHA 256


static struct {
    FILE *arquivo;
    int erro;
} ctx;

static int texto_valido(const char *s) {
    const char *fim = memchr(s, '\0', MUSICA_TAM_TEXTO);
    return fim != NULL && fim != s && strpbrk(s, ";\r\n") == NULL;
}

static void validar(void *carga) {
    const t_musica *m = carga;
    if (m == NULL || !texto_valido(m->titulo) ||
        !texto_valido(m->artista) || m->duracao < 0) {
        ctx.erro = 1;
    }
}

static void escrever(void *carga) {
    const t_musica *m = carga;
    if (!ctx.erro && fprintf(ctx.arquivo, "%d;%s;%s;%d\n",
                             m->id, m->titulo, m->artista, m->duracao) < 0) {
        ctx.erro = 1;
    }
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') {
        return 0;
    }
    ctx.arquivo = NULL;
    ctx.erro = 0;
    lse_percorrer(biblioteca, validar);
    if (ctx.erro) {
        return 0;               
    }
    ctx.arquivo = fopen(caminho, "w");
    if (ctx.arquivo == NULL) {
        return 0;
    }
    lse_percorrer(biblioteca, escrever);
    if (fclose(ctx.arquivo) != 0) {
        ctx.erro = 1;
    }
    ctx.arquivo = NULL;
    return !ctx.erro;
}


static int ler_linha(FILE *f, char linha[TAM_LINHA]) {
    size_t n = 0;
    int c;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (c == '\0' || n == TAM_LINHA - 1) {
            return -1;
        }
        linha[n++] = (char)c;
    }
    if (ferror(f)) {
        return -1;
    }
    if (c == EOF && n == 0) {
        return 0;
    }
    if (c == '\n' && n > 0 && linha[n - 1] == '\r') {
        n--;                    
    }
    linha[n] = '\0';
    return 1;
}

static int converter_int(const char *s, int *saida) {
    const char *d = (*s == '+' || *s == '-') ? s + 1 : s;
    if (*d < '0' || *d > '9') {
        return 0;                   }
    char *fim;
    errno = 0;
    long v = strtol(s, &fim, 10);
    if (*fim != '\0' || errno == ERANGE || v < INT_MIN || v > INT_MAX) {
        return 0;
    }
    *saida = (int)v;
    return 1;
}

static t_musica *interpretar(char *linha) {
    char *campo[4];
    campo[0] = linha;
    for (int i = 1; i < 4; i++) {
        char *sep = strchr(campo[i - 1], ';');
        if (sep == NULL) {
            return NULL;                }
        *sep = '\0';
        campo[i] = sep + 1;
    }
    int id, duracao;
    
    if (!converter_int(campo[0], &id) || !texto_valido(campo[1]) ||
        !texto_valido(campo[2]) || !converter_int(campo[3], &duracao) ||
        duracao < 0) {
        return NULL;
    }
    return musica_criar(id, campo[1], campo[2], duracao);
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') {
        return NULL;
    }
    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return NULL;
    }
    t_lse *lista = lse_criar();
    int ok = lista != NULL;
    char linha[TAM_LINHA];
    int r = 0;
    while (ok && (r = ler_linha(f, linha)) == 1) {
        t_musica *m = interpretar(linha);
        if (m == NULL) {
            ok = 0;
        } else if (!lse_inserir_fim(lista, m)) {
            musica_destruir(m);
            ok = 0;
        }
    }
    if (r == -1) {
        ok = 0;
    }
    if (fclose(f) != 0) {
        ok = 0;
    }
    if (!ok) {
        lse_destruir(lista, musica_destruir);
        return NULL;
    }
    return lista;
}
