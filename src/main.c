#include "miniplayer.h"
int main(int argc, char **argv) {
    miniplayer_exibir_apresentacao();
    return miniplayer_executar(argc > 1 ? argv[1] : "data/biblioteca.txt");
}
