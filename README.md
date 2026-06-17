# Mega-Sena Simulator

Simulador de apuração da Mega-Sena focado em performance algorítmica. Gera milhões de apostas, realiza o sorteio e apura os resultados em frações de segundo — demonstrando como a loteria real consegue divulgar ganhadores segundos após o sorteio.

## Como funciona?

### O problema

A Mega-Sena tem milhões de apostas a cada concurso. Assim que os 6 números são sorteados, os resultados (quadra, quina e sena) são divulgados quase instantaneamente. Como isso é possível?

### A solução: Bitsets + Popcount

Cada aposta é representada como um **bitset de 64 bits** (`uint64_t`). Os bits nas posições 1 a 60 indicam quais números foram escolhidos. O resultado do sorteio é representado da mesma forma.

Para verificar quantos números uma aposta acertou:

```c
int acertos = __builtin_popcountll(aposta & resultado);
```

- `aposta & resultado` — operação AND que isola apenas os bits em comum (acertos)
- `popcountll` — conta quantos bits estão setados (instrução de hardware em CPUs modernas)

**Uma aposta inteira é verificada com 2 instruções de CPU.** Para 1 milhão de apostas, são ~2 milhões de instruções — algo que um processador moderno executa em milissegundos.

### Por que é tão rápido?

1. **Representação compacta**: cada aposta ocupa 8 bytes (um `uint64_t`)
2. **Cache-friendly**: o array de apostas é percorrido sequencialmente na memória
3. **Zero branches na apuração**: a contagem usa comparações branchless `(acertos == N)`
4. **Popcount em hardware**: CPUs x86 têm a instrução `POPCNT` dedicada
5. **PRNG ultrarrápido**: xoshiro256** para gerar números sem overhead de syscalls

### Estrutura do código

```
src/
├── main.c        — orquestração, CLI e medição de tempo
├── sorteio.c/h   — sorteio de 6 números usando xoshiro256**
├── aposta.c/h    — geração de apostas como bitset
└── apuracao.c/h  — apuração via AND + popcount
```

## Build

```bash
make
```

Requer GCC com suporte a `__builtin_popcountll` e `clock_gettime` (qualquer Linux moderno).

## Uso

```bash
# Default: 1 milhão de apostas
./megasena

# Custom: 100 milhões de apostas
./megasena 100000000
```

## Exemplo de saída

```
=== Mega-Sena Simulator ===

Apostas geradas: 1000000 (0.045s)
Resultado:       05 12 23 34 45 58

Apuracao concluida em 0.003s
  Quadra: 13 apostas
  Quina:  0 apostas
  Sena:   0 apostas
```

## Probabilidades teóricas (referência)

| Faixa  | Probabilidade      | Esperado em 1M apostas |
|--------|-------------------|----------------------|
| Quadra | 1 em 2.332        | ~429                 |
| Quina  | 1 em 154.518      | ~6                   |
| Sena   | 1 em 50.063.860   | ~0.00002             |

## Licença

MIT
