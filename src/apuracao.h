#ifndef APURACAO_H
#define APURACAO_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    size_t quadra;
    size_t quina;
    size_t sena;
} Resultado;

Resultado apuracao_contar(const uint64_t *apostas, size_t n, uint64_t sorteio);

#endif
