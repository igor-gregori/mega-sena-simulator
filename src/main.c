#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sorteio.h"
#include "aposta.h"
#include "apuracao.h"

static void print_numeros(uint64_t bitset) {
    int first = 1;
    for (int i = 1; i <= 60; i++) {
        if (bitset & (1ULL << i)) {
            printf(first ? "%02d" : " %02d", i);
            first = 0;
        }
    }
}

static double elapsed(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main(int argc, char **argv) {
    size_t n = 1000000;
    if (argc > 1) n = (size_t)atol(argv[1]);

    printf("=== Mega-Sena Simulator ===\n\n");

    struct timespec t0, t1, t2, t3;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    uint64_t *apostas = aposta_gerar_lote(n);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    if (!apostas) { fprintf(stderr, "erro: malloc falhou\n"); return 1; }
    printf("Apostas geradas: %'zu (%.3fs)\n", n, elapsed(t0, t1));

    sorteio_seed((uint64_t)time(NULL));
    uint64_t resultado = sorteio_realizar();
    printf("Resultado:       ");
    print_numeros(resultado);
    printf("\n\n");

    clock_gettime(CLOCK_MONOTONIC, &t2);
    Resultado r = apuracao_contar(apostas, n, resultado);
    clock_gettime(CLOCK_MONOTONIC, &t3);

    printf("Apuracao concluida em %.3fs\n", elapsed(t2, t3));
    printf("  Quadra: %zu apostas\n", r.quadra);
    printf("  Quina:  %zu apostas\n", r.quina);
    printf("  Sena:   %zu apostas\n", r.sena);

    free(apostas);
    return 0;
}
