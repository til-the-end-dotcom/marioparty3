#include "game/esprite.h"
#include "game/data.h"
#include "game/sprite.h"
#include "mallocblock.h"
#include "include_asm.h"

// Esprites: numbered screen sprites that the rest of the game uses.
// Each slot owns a one-member sprite group (see sprman.c). Callers pass the slot number.
// Free slots are chained through nextFree.

// malloc
void HuMemMemoryFreePerm(void *ptr);

// flags
#define ESPRITE_IN_USE 0x01
#define ESPRITE_FADING 0x02

typedef struct {
    /* 0x00 */ s16 flags;
    /* 0x02 */ s16 nextFree;
    /* 0x04 */ s16 groupId; // sprite group holding this sprite
    /* 0x06 */ s16 fileId;  // loaded sprite file, from func_8000B838_main
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 x; // center
    /* 0x0C */ s16 y;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 scaleX; // set to 1.0 on creation, not read in this file
    /* 0x14 */ f32 scaleY;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 alphaTarget; // fade: opacity to stop at (0x100 is solid)
    /* 0x1E */ s16 alpha;
    /* 0x20 */ s16 alphaStep; // fade: added to alpha each update
    /* 0x22 */ char unk22[2];
} D_800CD1DC_main_Struct; // Size 0x24

extern u16 D_800C951C_main; // number of slots
extern u16 D_800CB8BC_main; // slots in use
extern D_800CD1DC_main_Struct *D_800CD1DC_main; // slot array
extern s16 D_800D5438_main; // first free slot

// Set up the sprite system and 256 free slots.
void func_8000B7A0_main(void) {
    u16 i;

    func_80052330_main();
    D_800CD1DC_main = HuMemAlloc(0x100 * sizeof(D_800CD1DC_main_Struct));
    D_800C951C_main = 0x100;
    D_800CB8BC_main = 0;
    for (i = 0; i < 0x100; i++) {
        D_800CD1DC_main_Struct *slot = &D_800CD1DC_main[i];

        slot->flags = 0;
        slot->nextFree = i + 1;
        slot->alphaTarget = 0xFF;
        slot->alpha = 0xFF;
        slot->alphaStep = 0;
    }
    D_800D5438_main = 0;
}

// Load a sprite file from the data archive and register it. Returns its file id.
s16 func_8000B838_main(s32 dataId) {
    void *data;
    s16 fileId;

    data = DataRead(dataId);
    fileId = func_80055810_main(data);
    HuMemMemoryFreePerm(data);
    return fileId;
}

typedef struct UnkSprPal {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ u16 *pal;
    /* 0x10 */ char unk10[0xA];
    /* 0x1A */ u16 count;
} UnkSprPal;
extern UnkSprPal *D_800C9530_main[];

// Multiply every color in a sprite file's palette by r, g, b.
void func_8000B880_main(s16 id, f32 r, f32 g, f32 b) {
    UnkSprPal *spr = D_800C9530_main[id];
    u16 *pal = spr->pal;
    s32 i;
    u16 cr;
    u16 cg;
    u16 cb;
    u16 ca;

    for (i = 0; i < spr->count; i++, pal++) {
        cr = *pal >> 11;
        cg = (*pal >> 6) & 0x1F;
        cb = (*pal >> 1) & 0x1F;
        ca = *pal & 1;
        cr = cr * r;
        cg = cg * g;
        cb = cb * b;
        ca |= (cr << 11) | (cg << 6) | (cb << 1);
        *pal = ca;
    }
}

// Shut down the sprite system and free the slots.
void func_8000BA00_main() {
    func_80056BAC_main();
    HuMemFree(D_800CD1DC_main);
    D_800CD1DC_main = NULL;
}

// Send each used slot's position to its sprite and advance any fade.
void func_8000BA30_main(void) {
    D_800CD1DC_main_Struct *sprite;
    s16 group;
    s32 i;

    if (D_800CD1DC_main == NULL) {
        return;
    }
    for (i = 0; i < D_800C951C_main; i++) {
        if (D_800CD1DC_main[i].flags & ESPRITE_IN_USE) {
            sprite = &D_800CD1DC_main[i];
            group = sprite->groupId;
            func_80054904_main(group, 0, sprite->x, sprite->y);
            if (sprite->flags & ESPRITE_FADING) {
                func_80055458_main(group, 0, sprite->alpha);
                sprite->alpha += sprite->alphaStep;
                if (sprite->alphaStep > 0) {
                    if (sprite->alpha > sprite->alphaTarget) {
                        sprite->alpha = sprite->alphaTarget;
                    }
                } else {
                    if (sprite->alpha < sprite->alphaTarget) {
                        sprite->alpha = sprite->alphaTarget;
                    }
                }
                if (sprite->alpha == sprite->alphaTarget) {
                    sprite->flags &= ~ESPRITE_FADING;
                }
            }
        }
    }
}

// Show a sprite (clears the hidden attribute).
void func_8000BB54_main(u16 spriteId) {
    HuSprAttrReset(D_800CD1DC_main[spriteId].groupId, 0, 0x8000);
}

// Hide a sprite.
void func_8000BB94_main(u16 spriteId) {
    HuSprAttrSet(D_800CD1DC_main[spriteId].groupId, 0, 0x8000);
}

// Set sprite center. Takes effect at the next update.
void func_8000BBD4_main(u16 spriteId, s16 x, s16 y) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    sprite->x = x;
    sprite->y = y;
}

// Set opacity at once (0x100 is solid). A running fade ends at the next update.
void func_8000BBFC_main(u16 spriteId, s16 alpha) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    sprite->alpha = alpha;
    sprite->alphaTarget = alpha;
    func_80055458_main(sprite->groupId, 0, alpha);
}

// Turn on sprite attribute bits.
void func_8000BC48_main(u16 spriteId, u16 attr) {
    D_800CD1DC_main_Struct *sprite = &D_800CD1DC_main[spriteId];

    HuSprAttrSet(sprite->groupId, 0, attr);
}

// Turn off sprite attribute bits.
void func_8000BC88_main(u16 spriteId, u16 attr) {
    D_800CD1DC_main_Struct *sprite = &D_800CD1DC_main[spriteId];

    HuSprAttrReset(sprite->groupId, 0, attr);
}

// Set draw priority.
void func_8000BCC8_main(u16 spriteId, s32 priority) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    HuSprPriSet(sprite->groupId, 0, priority);
}

// Set animation playback speed (1.0 is normal).
void func_8000BD08_main(u16 spriteId, f32 speed) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    func_800550B4_main(sprite->groupId, 0, speed);
}

// Choose which image of the sprite file to draw.
void func_8000BD50_main(u16 spriteId, s16 image) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    func_80054FF8_main(sprite->groupId, 0, image);
}

// Jump to a frame of one of the animations.
void func_8000BD94_main(u16 spriteId, s32 anim, s32 frame) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    func_80055140_main(sprite->groupId, 0, anim, (u16)frame);
}

// Set how the sprite animates (0 = still).
void func_8000BDDC_main(u16 spriteId, s32 animType) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    func_800550F4_main(sprite->groupId, 0, (u16)animType);
}

// Read the sprite's animation state flags.
u8 func_8000BE1C_main(u16 spriteId) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    return func_800551AC_main(sprite->groupId, 0);
}

// Scale sprite.
void func_8000BE5C_main(u16 spriteId, f32 x, f32 y) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    HuSprScaleSet(sprite->groupId, 0, x, y);
}

// Set the sprite color.
void func_8000BEAC_main(u16 spriteId, s32 r, s32 g, s32 b) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    func_80055420_main(sprite->groupId, 0, r, g, b);
}

// Rotate the sprite, in degrees.
void func_8000BF00_main(u16 spriteId, f32 degrees) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    func_800552DC_main(sprite->groupId, 0, degrees);
}

// Start a fade toward target. A start of 0 or less keeps the current opacity.
void func_8000BF48_main(u16 spriteId, s16 target, s16 start, s16 step) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    sprite->flags |= ESPRITE_FADING;
    sprite->alphaTarget = target;
    if (start > 0) {
        sprite->alpha = start;
    }
    sprite->alphaStep = step;
}

// Stop a fade. An alpha above 0 is applied at once.
void func_8000BF8C_main(u16 spriteId, s16 alpha) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    sprite->flags &= 0xFFFF & ~ESPRITE_FADING;
    if (alpha > 0) {
        sprite->alpha = alpha;
        sprite->alphaTarget = alpha;
        func_80055458_main(sprite->groupId, 0, alpha & 0xFFFF);
    }
}

// Take a free slot and make its sprite from a loaded file. Returns -1 if full.
s16 InitEspriteSlot(s16 fileId, s16 anim, u16 animType) {
    D_800CD1DC_main_Struct *sprite;
    s16 slot;
    s16 group;

    if (D_800CB8BC_main == D_800C951C_main) {
        return -1;
    }
    D_800CB8BC_main++;
    slot = D_800D5438_main;
    sprite = &D_800CD1DC_main[slot];
    D_800D5438_main = sprite->nextFree;
    sprite->groupId = group = HuSprGrpCreate(1, 0);
    sprite->flags |= ESPRITE_IN_USE;
    sprite->fileId = fileId;
    sprite->scaleX = sprite->scaleY = 1.0f;
    func_80055458_main(group, 0, 0x100);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 0x1000);
    HuSprScaleSet(group, 0, 1.0f, 1.0f);
    func_800550F4_main(group, 0, animType);
    func_80055024_main(group, 0, fileId, anim);
    HuSprPriSet(group, 0, 10);
    if (animType == 0) {
        func_80054FF8_main(group, 0, 0);
    }
    return slot;
}

// Destroy a sprite and put its slot back on the free list.
void func_8000C184_main(u16 spriteId) {
    D_800CD1DC_main_Struct *sprite;

    sprite = D_800CD1DC_main + spriteId;
    if ((sprite->flags & ESPRITE_IN_USE) != 0) {
        HuSprGrpKill(sprite->groupId);
        sprite->flags = 0;
        sprite->nextFree = D_800D5438_main;
        D_800D5438_main = spriteId;
        D_800CB8BC_main--;
    }
}
