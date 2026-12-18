#include "perms.h"

/*
 * TODO: Implemente as 5 funções abaixo usando operações bitwise (&, |, ~, ^).
 * Dica de C: lembre da precedência entre '&' e '==' — use parênteses!
 */

bool perm_has(uint8_t current, uint8_t mask) {
    (void)current;
    (void)mask;
    return false;
}

uint8_t perm_grant(uint8_t current, uint8_t mask) {
    (void)current;
    (void)mask;
    return 0;
}

uint8_t perm_revoke(uint8_t current, uint8_t mask) {
    (void)current;
    (void)mask;
    return 0;
}

uint8_t perm_toggle(uint8_t current, uint8_t mask) {
    (void)current;
    (void)mask;
    return 0;
}

void perm_format(uint8_t perms, char out[4]) {
    (void)perms;
    out[0] = '-';
    out[1] = '-';
    out[2] = '-';
    out[3] = '\0';
}
