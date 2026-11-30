CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test clean test_proprios test_missoes
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
$(APP): src/main.c src/miniplayer.c include/miniplayer.h | $(BUILD)
	$(CC) $(CFLAGS) src/main.c src/miniplayer.c -o $@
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
# Testes próprios das missões M06 e M07 (sanitizers ligados nos três).
SAN = -fsanitize=address,undefined
$(BUILD)/test_pilha_intercalacao: tests/test_pilha_intercalacao.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@
$(BUILD)/test_player_proprio: tests/test_player_proprio.c src/player.c src/musica.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -o $@
# Simula falha de malloc via -Wl,--wrap=malloc (GNU ld, Linux).
$(BUILD)/test_player_falhas: tests/test_player_falhas.c src/player.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) $^ -Wl,--wrap=malloc -o $@
test_proprios: $(BUILD)/test_pilha_intercalacao $(BUILD)/test_player_proprio $(BUILD)/test_player_falhas
	@set -e; for t in $^; do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

-include $(wildcard missoes/M*/Makefile.incremental)

# Alvo pedido pelos enunciados M06/M07: roda os testes de todas as missões
# (precisa vir DEPOIS do include, pois TESTES_MISSOES é preenchida nele).
# test_m02 entra à parte porque seu Makefile.incremental não se registra.
test_missoes: test_m02 $(TESTES_MISSOES)
