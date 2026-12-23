// Keeps a list of the blocks it hands out, so they can be freed all at once, by tag, or a few frames
// later. The memory comes from the two functions given to HuMemInit.

#include "common.h"
#include "mallocblock.h"

void HuMemInit(HuAllocFunc malloc, HuFreeFunc free) {
    HuMallocHeader *newBlock;

    gMallocFunc = malloc;
    gFreeFunc = free;

    if (gHuMemIsDirty) {
        HuMemFreeAll();
    }

    newBlock = gMallocFunc(sizeof(HuMallocHeader));
    gLastMallocBlock = newBlock;
    gFirstMallocBlock = newBlock;

    newBlock->data = NULL;
    newBlock->tag = TAG_DELAYED_FREE;
    newBlock->prev = newBlock;
    newBlock->next = newBlock;

    D_800C993C_main = 0;
}

void *HuMemAlloc(s32 size) {
    return HuMemAllocTag(size, 0);
}

void *HuMemAllocTag(s32 size, s16 tag) {
    s32 alignedSize;
    void *data;
    HuMallocHeader *firstBlk;
    HuMallocHeader *newBlk;

    alignedSize = (size + 7) & ~7;
    data = gMallocFunc(alignedSize + sizeof(HuMallocHeader));
    newBlk = (HuMallocHeader *)((s32)data + alignedSize);

    firstBlk = gFirstMallocBlock;

    newBlk->prev = firstBlk;
    newBlk->next = firstBlk->next;
    firstBlk->next->prev = newBlk;
    firstBlk->next = newBlk;

    newBlk->tag = tag;
    newBlk->size = alignedSize;
    newBlk->data = data;
    newBlk->creationFrame = D_800D20AC_main;

    return newBlk->data;
}

void HuMemFree(void *data) {
    HuMallocHeader *block = gFirstMallocBlock->next;
    while (data != block->data) {
        block = block->next;
        if (block == gLastMallocBlock) {
            return;
        }
    }
    HuMemBlockFree(block);
}

void HuMemBlockFree(HuMallocHeader *block) {
    gLastFreedBlock = block;

    block->next->prev = block->prev;
    block->prev->next = block->next;

    gFreeFunc(block->data);
}

void HuMemFreeAllWithTag(s16 tag) {
    HuMallocHeader *prevBlk;
    HuMallocHeader *block;

    for (block = gFirstMallocBlock->next; block != gLastMallocBlock; block = block->next) {
        if (block->tag == tag) {
            if (block->tag != TAG_DELAYED_FREE) {
                prevBlk = block->prev;
                HuMemBlockFree(block);
                block = prevBlk;
            } else {
                if (--block->framesLeft == 0) {
                    prevBlk = block->prev;
                    HuMemBlockFree(block);
                    block = prevBlk;

                    if (--D_800C993C_main <= 0) {
                        break;
                    }
                }
            }
        }
    }
}

// Free a block once the frames being drawn no longer use it.
void HuMemDelayedFree(void *data) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (data != block->data) {
        block = block->next;
        if (block == gLastMallocBlock) {
            return;
        }
    }

    block->tag = TAG_DELAYED_FREE;
    block->framesLeft = D_800D1FF0_main + 1;

    ++D_800C993C_main;
}

// Delayed free of every block with this tag.
void HuMemDelayedFreeAllWithTag(s16 tag) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            block->tag = TAG_DELAYED_FREE;
            block->framesLeft = D_800D1FF0_main + 1;
            ++D_800C993C_main;
        }
        block = block->next;
    }
}

void HuMemSetDirty(void) {
    gHuMemIsDirty = TRUE;
}

void HuMemFreeAll(void) {
    HuMallocHeader *prevBlk;
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (block != gLastMallocBlock) {
        prevBlk = block->prev;
        HuMemBlockFree(block);
        block = prevBlk->next;
    }

    gFreeFunc((void *)gLastMallocBlock);

    D_800C993C_main = 0;
    gHuMemIsDirty = FALSE;
}

void HuMemCleanUp(void) {
    if (gHuMemIsDirty) {
        HuMemFreeAll();
    } else if (D_800C993C_main != 0) {
        HuMemFreeAllWithTag(TAG_DELAYED_FREE);
    }
}

s32 HuMemGetSizeTag(s16 tag) {
    HuMallocHeader *block;
    s32 size;

    block = gFirstMallocBlock->next;
    size = 0;
    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            size += block->size;
        }
        block = block->next;
    }
    return size;
}

s32 HuMemGetSize(void) {
    HuMallocHeader *block;
    s32 size;

    block = gFirstMallocBlock->next;
    size = 0;
    while (block != gLastMallocBlock) {
        size += block->size;
        block = block->next;
    }
    return size;
}

void HuMemSetTag(void *data, s16 tag) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (data != block->data) {
        block = block->next;
        if (block == gLastMallocBlock) {
            return;
        }
    }
    block->tag = tag;
}

// there's a messed up file split somewhere...the next string is in hmfman.c
extern const char D_800A6BB8_main[];

s32 HuMemDebugCheck(void) {
    HuMallocHeader *block;
    s16 i;
    s16 count;
    s16 j;
    s32 size;

    block = gFirstMallocBlock->next;
    size = 0;
    count = 0;
    while (block != gLastMallocBlock) {
        D_800C9950_main[count] = block->data;
        size += block->size;
        block = block->next;
        count++;
    }

    if ((D_800A08A2_main != 0) && (D_800A08A2_main != count)) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_800A08A2_main; j++) {
                if (D_800D2140_main[j] == D_800C9950_main[i])
                    break;
            }
            if (j == D_800A08A2_main) {
                osSyncPrintf(D_800A6BB8_main, D_800C9950_main[i]);
            }
        }
    }

    D_800A08A2_main = count;
    for (i = 0; i < count; i++) {
        D_800D2140_main[i] = D_800C9950_main[i];
    }
    return size;
}
