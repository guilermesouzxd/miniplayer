#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "persistencia.h"

#define ARQ "build/persistencia_proprio.txt"

static void ida_e_volta(void) {
    t_musica a = {-5, " Canção ", "Zé", 0};
    t_lse *l = lse_criar(); assert(l && lse_inserir_fim(l, &a));
    assert(biblioteca_salvar(l, ARQ));
    t_lse *r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r) == 1);
    const t_musica *m = lse_primeiro(r);
    assert(m->id == -5 && m->duracao == 0);
    assert(strcmp(m->titulo, a.titulo) == 0 && strcmp(m->artista, a.artista) == 0);
    lse_destruir(r, musica_destruir);
    lse_destruir(l, NULL);
}

static void salvar_falhas(void) {
    t_musica ok = {1, "A", "B", 1};
    t_musica ruins[] = {{2, "", "B", 1}, {3, "A", "B\n", 1}, {4, "A", "B", -1}};
    for (int i = 0; i < 3; i++) {
        t_lse *l = lse_criar(); assert(l);
        assert(lse_inserir_fim(l, &ok) && lse_inserir_fim(l, &ruins[i]));
        assert(!biblioteca_salvar(l, ARQ));
        lse_destruir(l, NULL);
    }
    t_lse *l = lse_criar(); assert(l && lse_inserir_fim(l, &ok));
    assert(!biblioteca_salvar(l, ""));
    assert(!biblioteca_salvar(l, "build/nao_existe/x.txt"));
    assert(!biblioteca_salvar(l, "/dev/full"));  
    lse_destruir(l, NULL);
}

static t_lse *carregar_texto(const char *s) {
    FILE *f = fopen(ARQ, "wb"); assert(f);
    assert(fputs(s, f) >= 0 && fclose(f) == 0);
    return biblioteca_carregar(ARQ);
}

int main(void) {
    ida_e_volta();
    salvar_falhas();
    assert(biblioteca_carregar("build") == NULL);   
    char t79[80], t80[81], linha[200];
    memset(t79, 'x', 79); t79[79] = '\0';
    memset(t80, 'x', 80); t80[80] = '\0';

    snprintf(linha, sizeof linha, "%d;%s;B;%d\n", INT_MIN, t79, INT_MAX);
    t_lse *l = carregar_texto(linha); assert(l);
    const t_musica *m = lse_primeiro(l);
    assert(m->id == INT_MIN && m->duracao == INT_MAX && strlen(m->titulo) == 79);
    lse_destruir(l, musica_destruir);

    snprintf(linha, sizeof linha, "1;%s;B;1\n", t80);
    assert(carregar_texto(linha) == NULL);
    assert(carregar_texto(" 1;A;B;1\n") == NULL);
    assert(carregar_texto("1;A;B;1\r") == NULL);
    assert(carregar_texto("\n") == NULL);
    assert(biblioteca_carregar("") == NULL);

    FILE *f = fopen(ARQ, "wb"); assert(f);
    const char bin[] = "1;A;B;1\0lixo\n";
    assert(fwrite(bin, 1, sizeof bin - 1, f) == sizeof bin - 1 && fclose(f) == 0);
    assert(biblioteca_carregar(ARQ) == NULL);

    assert(remove(ARQ) == 0);
    puts("M10 (próprio): limites do formato OK.");
    return 0;
}