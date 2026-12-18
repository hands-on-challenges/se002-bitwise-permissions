# Lab 002 — Gerenciador de Permissões Bitwise em C

Laboratório prático em **C** focado em manipulação de bits, bitmasks e operadores bitwise sobre `uint8_t`, replicando o modelo de permissões POSIX (`rwx`).

## Objetivos
1. Implementar manipulação de flags compactas em 1 byte (`uint8_t`) usando os quatro operadores bitwise fundamentais:
   - `&` (AND bit a bit — testar / filtrar)
   - `|` (OR bit a bit — ligar / conceder)
   - `~` (NOT bit a bit — inverter bits para máscara de remoção)
   - `^` (XOR bit a bit — alternar / *toggle*)
2. Evitar na prática a armadilha de precedência em C (`(current & mask) == mask`) e a promoção inteira (*integer promotion*) em `~mask`.
3. Converter uma máscara de 3 bits (`0..7`) para a representação textual estilo Linux (`"rwx"`, `"r-x"`, `"---"`).

## Contexto Técnico
O mesmo padrão de empacotamento de flags em bits é utilizado em permissões POSIX (`chmod`), flags de syscalls do Linux (`O_RDONLY | O_CREAT`), cabeçalhos de rede TCP/IP e *feature flags* compactas.

## Especificação (`c/perms.h` -> `c/perms.c`)
Implemente as 5 funções declaradas em `c/perms.h`:

1. `bool perm_has(uint8_t current, uint8_t mask)`
   - Retorna `true` somente se **todos** os bits ligados em `mask` também estiverem ligados em `current`.
   - Casos de borda: se `mask == 0`, retorna `true`; se `current = 5` (`101₂`) e `mask = PERM_READ | PERM_WRITE` (`110₂`), retorna `false`.
2. `uint8_t perm_grant(uint8_t current, uint8_t mask)`
   - Liga os bits de `mask` em `current` sem alterar os demais bits.
3. `uint8_t perm_revoke(uint8_t current, uint8_t mask)`
   - Desliga os bits de `mask` em `current` sem alterar os demais bits (combinando `&` com `(uint8_t)(~mask)`).
   - Caso de borda: revogar uma permissão já desligada não pode ligar nenhum bit.
4. `uint8_t perm_toggle(uint8_t current, uint8_t mask)`
   - Inverte apenas os bits presentes em `mask`. Aplicar duas vezes restaura o valor original.
5. `void perm_format(uint8_t perms, char out[4])`
   - Escreve em `out` a string de 3 caracteres + terminador nulo `'\0'`:
     - `out[0]` = `'r'` se `PERM_READ` estiver ativo, senão `'-'`
     - `out[1]` = `'w'` se `PERM_WRITE` estiver ativo, senão `'-'`
     - `out[2]` = `'x'` se `PERM_EXEC` estiver ativo, senão `'-'`
     - `out[3]` = `'\0'`

## Como Executar com Podman

```bash
# Construir a imagem e subir o container persistente
make container-build
make container-up

# Compilar e executar a suíte de testes dentro do container
make container-exec TARGET=test-c

# Ou executar em container efêmero (--rm)
make container-run
```

Liste todos os alvos disponíveis com `make help`.

## Critérios de Validação
- `make container-exec TARGET=test-c` compila sem warnings (`-std=c11 -Wall -Wextra -Werror`) e passa em **100% dos asserts** de `tests/test_perms.c`.
- `c/perms.h` e `tests/test_perms.c` permanecem inalterados.
