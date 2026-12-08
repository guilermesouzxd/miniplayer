CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test clean test_proprios test_missoes
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
APP_SRC = src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c
$(APP): $(APP_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(APP_SRC) -o $@

$(BUILD)/test_player_proprio: tests/test_player_proprio.c src/player.c src/musica.c src/pilha.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@
$(BUILD)/test_player_falhas: tests/test_player_falhas.c src/player.c src/pilha.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -Wl,--wrap=malloc -o $@
$(BUILD)/test_fila_player_proprio: tests/test_fila_player_proprio.c src/player.c src/pilha.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@
$(BUILD)/test_persistencia_proprio: tests/test_persistencia_proprio.c src/persistencia.c src/musica.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@

PROPRIOS = $(BUILD)/test_pilha_intercalacao $(BUILD)/test_player_proprio $(BUILD)/test_player_falhas \
           $(BUILD)/test_lse_fim $(BUILD)/test_fila_player_proprio $(BUILD)/test_persistencia_proprio
test_proprios: $(PROPRIOS)
	@set -e; for t in $^; do echo "== $$t =="; ./$$t; done

test_app: $(APP)
	sh tests/test_app.sh
$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse: tests/test_lse.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_fila: tests/test_fila.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
test: $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila
	@set -e; for t in $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila; do echo "== $$t =="; ./$$t; done

SAN = -fsanitize=address,undefined
$(BUILD)/test_pilha_intercalacao: tests/test_pilha_intercalacao.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@
$(BUILD)/test_player_proprio: tests/test_player_proprio.c src/player.c src/musica.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@

$(BUILD)/test_player_falhas: tests/test_player_falhas.c src/player.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -Wl,--wrap=malloc -o $@

$(BUILD)/test_lse_fim: tests/test_lse_fim.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) tests/test_lse_fim.c -o $@
test_proprios: $(BUILD)/test_pilha_intercalacao $(BUILD)/test_player_proprio $(BUILD)/test_player_falhas $(BUILD)/test_lse_fim
	@set -e; for t in $^; do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

-include $(wildcard missoes/M*/Makefile.incremental)

test_missoes: test_m02 $(TESTES_MISSOES)

APP_SRC = src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c
$(APP): $(APP_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(APP_SRC) -o $@

build/test_m07_incremental: src/fila.c src/lse.c