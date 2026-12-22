#include "common.h"

// // Take num * size bytes (rounded to 16) from the audio heap (libaudio alHeapDBAlloc).
void *func_80077290_main(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size) {
    s32 bytes;
    u8 *ptr = NULL;

    bytes = (num * size + 15) & ~15;
    if ((hp->cur + bytes) <= (hp->base + hp->len)) {
        ptr = hp->cur;
        hp->cur += bytes;
    }
    return ptr;
}
