/* Tether 0.1 execution-test runtime shim.
 *
 * The 0.1 driver emits objects, not executables, so this shim provides the
 * two symbols the test surface declares: the panic entry the compiler's
 * checked sites call, and the tty extern the print helpers write through.
 *
 * Conventions the corpora depend on:
 *   tether_panic(code) writes "panic <code>\n" to stderr and exits with
 *   status 100 + (code & 0x7f), so panic codes 1..3 are exit 101..103 and
 *   distinguishable from clean returns (0..255) and link/run failures.
 *   tty_write_char(c) writes the low byte of c to stdout and returns c, so
 *   extern round-trips have an exact value.
 */
#include <stdio.h>
#include <stdlib.h>

void tether_panic(int code) {
    fprintf(stderr, "panic %d\n", code);
    fflush(stderr);
    exit(100 + (code & 0x7f));
}

unsigned int tty_write_char(unsigned int c) {
    putchar((int)(c & 0xffu));
    return c;
}
