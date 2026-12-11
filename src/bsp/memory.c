/* Freestanding byte-wise C runtime helpers for the bare-metal image. */
#include <stddef.h>
void *memset(void *destination, int value, size_t count)
{
    unsigned char *bytes = (unsigned char *)destination;
    size_t i;
    for (i = 0; i < count; ++i) bytes[i] = (unsigned char)value;
    return destination;
}
void *memcpy(void *destination, const void *source, size_t count)
{
    unsigned char *out = (unsigned char *)destination;
    const unsigned char *in = (const unsigned char *)source;
    size_t i;
    for (i = 0; i < count; ++i) out[i] = in[i];
    return destination;
}
