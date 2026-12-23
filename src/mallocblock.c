// Keeps a list of the blocks it hands out, so they can be freed all at once, by tag, or a few
// frames later. The memory comes from the two functions given to HuMemInit.

#include "common.h"
#include "mallocblock.h"

// Set the low level malloc and free functions and create the sentinel of the block list, freeing
// the old blocks first if the heap is marked dirty.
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

    HuMemDelayedFreeNum = 0;
}

// Allocate a block with tag 0.
void *HuMemAlloc(s32 size) {
    return HuMemAllocTag(size, 0);
}

// Allocate a block with a tag and link it into the block list. The block header sits after the
// data.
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
    newBlk->creationFrame = Hu3DFrameCnt;

    return newBlk->data;
}

// Free the block that holds this data pointer.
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

// Unlink a block header from the list and free its memory.
void HuMemBlockFree(HuMallocHeader *block) {
    gLastFreedBlock = block;

    block->next->prev = block->prev;
    block->prev->next = block->next;

    gFreeFunc(block->data);
}

// Free every block with this tag. Delayed-free blocks are counted down instead and freed when
// their frame count reaches zero.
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

                    if (--HuMemDelayedFreeNum <= 0) {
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
    block->framesLeft = Hu3DBufNum + 1;

    ++HuMemDelayedFreeNum;
}

// Delayed free of every block with this tag.
void HuMemDelayedFreeAllWithTag(s16 tag) {
    HuMallocHeader *block;

    block = gFirstMallocBlock->next;
    while (block != gLastMallocBlock) {
        if (block->tag == tag) {
            block->tag = TAG_DELAYED_FREE;
            block->framesLeft = Hu3DBufNum + 1;
            ++HuMemDelayedFreeNum;
        }
        block = block->next;
    }
}

// Mark the heap so that the next HuMemInit or HuMemCleanUp frees everything.
void HuMemSetDirty(void) {
    gHuMemIsDirty = TRUE;
}

// Free every block and the sentinel.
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

    HuMemDelayedFreeNum = 0;
    gHuMemIsDirty = FALSE;
}

// Free everything if the heap is marked dirty, otherwise process the delayed-free blocks.
void HuMemCleanUp(void) {
    if (gHuMemIsDirty) {
        HuMemFreeAll();
    } else if (HuMemDelayedFreeNum != 0) {
        HuMemFreeAllWithTag(TAG_DELAYED_FREE);
    }
}

// Return the total size of the blocks with this tag. Not called by any C code.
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

// Return the total size of all blocks. Not called by any C code.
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

// Change the tag of the block that holds this data pointer. Called by Hu3DModelCreate.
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
extern const char HuMemDebugFmt[];

// Return the total allocated size, and print blocks that were not there at the last check. Not
// called by any C code.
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
        HuMemDebugTbl[count] = block->data;
        size += block->size;
        block = block->next;
        count++;
    }

    if ((HuMemDebugCnt != 0) && (HuMemDebugCnt != count)) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < HuMemDebugCnt; j++) {
                if (HuMemDebugPrevTbl[j] == HuMemDebugTbl[i])
                    break;
            }
            if (j == HuMemDebugCnt) {
                osSyncPrintf(HuMemDebugFmt, HuMemDebugTbl[i]);
            }
        }
    }

    HuMemDebugCnt = count;
    for (i = 0; i < count; i++) {
        HuMemDebugPrevTbl[i] = HuMemDebugTbl[i];
    }
    return size;
}
