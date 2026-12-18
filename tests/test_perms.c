#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "perms.h"

int main(void) {
    /* 1. perm_has: permissões individuais e compostas */
    uint8_t p = PERM_READ | PERM_EXEC; /* 5 = 101 */
    assert(perm_has(p, PERM_READ) == true);
    assert(perm_has(p, PERM_EXEC) == true);
    assert(perm_has(p, PERM_WRITE) == false);
    assert(perm_has(p, PERM_READ | PERM_EXEC) == true);
    assert(perm_has(p, PERM_READ | PERM_WRITE) == false); /* só tem READ, não ambos */
    assert(perm_has(p, PERM_NONE) == true);
    printf("[OK] perm_has\n");

    /* 2. perm_grant: ligar sem destruir bits existentes */
    uint8_t g = perm_grant(PERM_NONE, PERM_READ);
    assert(g == 4);
    g = perm_grant(g, PERM_EXEC);
    assert(g == 5);
    g = perm_grant(g, PERM_READ); /* idempotente */
    assert(g == 5);
    g = perm_grant(g, PERM_WRITE);
    assert(g == 7);
    printf("[OK] perm_grant\n");

    /* 3. perm_revoke: desligar sem ligar bits ausentes */
    uint8_t r = perm_revoke(7, PERM_WRITE);
    assert(r == 5);
    r = perm_revoke(r, PERM_WRITE); /* revogar o que já está desligado */
    assert(r == 5);
    r = perm_revoke(r, PERM_READ | PERM_EXEC);
    assert(r == 0);
    printf("[OK] perm_revoke\n");

    /* 4. perm_toggle: alternar e reverter ao aplicar duas vezes */
    uint8_t t = perm_toggle(5, PERM_WRITE); /* 101 ^ 010 = 111 (7) */
    assert(t == 7);
    t = perm_toggle(t, PERM_WRITE);         /* 111 ^ 010 = 101 (5) */
    assert(t == 5);
    t = perm_toggle(t, PERM_READ | PERM_WRITE); /* 101 ^ 110 = 011 (3) */
    assert(t == 3);
    printf("[OK] perm_toggle\n");

    /* 5. perm_format: conversão para string estilo Linux */
    char buf[4];
    perm_format(0, buf); assert(strcmp(buf, "---") == 0);
    perm_format(4, buf); assert(strcmp(buf, "r--") == 0);
    perm_format(5, buf); assert(strcmp(buf, "r-x") == 0);
    perm_format(6, buf); assert(strcmp(buf, "rw-") == 0);
    perm_format(7, buf); assert(strcmp(buf, "rwx") == 0);
    printf("[OK] perm_format\n");

    printf("\nTodos os testes passaram! Pode subir c/perms.c para Code Review.\n");
    return 0;
}
