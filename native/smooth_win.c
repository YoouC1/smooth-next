/* Smooth Next: the only C in the program.
 *
 * Blood cannot take the address of one of its own buffers, and WNDCLASSEXW stores
 * the class name as a pointer, so this returns the address of a UTF-16 buffer that
 * Blood lent it. Nothing is stored: the caller keeps the buffer alive.
 */
#include <stdint.h>

uint64_t smooth_next_wide_addr(const uint16_t *text) {
    return (uint64_t)(uintptr_t)text;
}
