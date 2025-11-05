#include <uk/essentials.h>

/* Stub implementation of uk_random_fill_buffer for compatibility */
void uk_random_fill_buffer(void *buf, __sz len)
{
    unsigned char *p = (unsigned char *)buf;
    /* Simple pseudo-random fill using a basic LCG */
    static unsigned int seed = 12345;

    for (__sz i = 0; i < len; i++) {
        seed = seed * 1103515245 + 12345;
        p[i] = (unsigned char)(seed >> 16);
    }
}
