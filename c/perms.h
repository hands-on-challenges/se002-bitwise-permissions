#ifndef PERMS_H
#define PERMS_H

#include <stdbool.h>
#include <stdint.h>

/* Máscaras de permissão de 3 bits (modelo POSIX rwx) */
#define PERM_NONE  ((uint8_t)0)       /* 000 = 0 */
#define PERM_EXEC  ((uint8_t)(1 << 0)) /* 001 = 1 */
#define PERM_WRITE ((uint8_t)(1 << 1)) /* 010 = 2 */
#define PERM_READ  ((uint8_t)(1 << 2)) /* 100 = 4 */

/* Retorna true se TODOS os bits de mask estiverem ativos em current. */
bool perm_has(uint8_t current, uint8_t mask);

/* Liga os bits de mask em current sem alterar os demais bits. */
uint8_t perm_grant(uint8_t current, uint8_t mask);

/* Desliga os bits de mask em current sem alterar os demais bits. */
uint8_t perm_revoke(uint8_t current, uint8_t mask);

/* Inverte apenas os bits de mask em current (ligado <-> desligado). */
uint8_t perm_toggle(uint8_t current, uint8_t mask);

/* Formata perms (0..7) em out como "rwx", "r-x", "---" + '\0'. */
void perm_format(uint8_t perms, char out[4]);

#endif
