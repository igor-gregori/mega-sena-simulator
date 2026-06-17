#include "apuracao.h"

Resultado apuracao_contar(const uint64_t *apostas, size_t n, uint64_t sorteio) {
    Resultado r = {0, 0, 0};
    for (size_t i = 0; i < n; i++) {
        int acertos = __builtin_popcountll(apostas[i] & sorteio);
        r.quadra += (acertos == 4);
        r.quina  += (acertos == 5);
        r.sena   += (acertos == 6);
    }
    return r;
}
