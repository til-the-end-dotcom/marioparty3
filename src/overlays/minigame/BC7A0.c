#include "common.h"

// Shared minigame code: on-screen gauges made of a row of sprites.

typedef struct MgGauge {
    /* 0x00 */ u16 *emptySprs;
    /* 0x04 */ u16 *fillSprs;
    /* 0x08 */ f32 min;
    /* 0x0C */ f32 max;
    /* 0x10 */ f32 rate;
    /* 0x14 */ u16 flags;
    /* 0x16 */ u16 flashTimer;
} MgGauge;
void MgGaugeDraw(s16 index);
void espTPLvlSet(u16, s16);
extern MgGauge *D_800EBDF4_minigame;
extern u16 D_800EBDFC_minigame;

extern s16 D_800EBDF0_minigame;
extern s16 D_800EBDF8_minigame;
extern s16 D_800EBDFA_minigame;
void MgGaugePosSet(s16, s16, s16, s16);
void MgGaugeRangeSet(s16 index, f32 min, f32 max);
void MgGaugeValueSet(s16 index, f32 value);
void MgGaugePrioSet(s16 index, s32 prio);
void MgGaugeHide(s16 index);

// Creates 'count' gauges of 'size' cells.
void MgGaugeInit(s16 count, u16 cellNum) {
    s32 i;
    s32 j;

    D_800EBDF0_minigame = count;
    D_800EBDFC_minigame = cellNum;
    D_800EBDF4_minigame = HuMemAllocTag(count * sizeof(MgGauge), 0x7918);
    D_800EBDF8_minigame = espFileLoad(0x210018);
    D_800EBDFA_minigame = espFileLoad(0x210019);
    for (i = 0; i < count; i++) {
        D_800EBDF4_minigame[i].emptySprs = HuMemAllocTag(cellNum * sizeof(u16), 0x7918);
        D_800EBDF4_minigame[i].fillSprs = HuMemAllocTag(cellNum * sizeof(u16), 0x7918);
        D_800EBDF4_minigame[i].flags = D_800EBDF4_minigame[i].flashTimer = 0;
        for (j = 0; j < cellNum; j++) {
            D_800EBDF4_minigame[i].emptySprs[j] = InitEspriteSlot(D_800EBDF8_minigame, 0, 0);
            D_800EBDF4_minigame[i].fillSprs[j] = InitEspriteSlot(D_800EBDFA_minigame, 0, 0);
        }
        MgGaugePosSet(i, 0x18, 0x10, 0);
        MgGaugeRangeSet(i, 0.0f, 100.0f);
        MgGaugeValueSet(i, 0.0f);
        MgGaugePrioSet(i, 0x8000);
        MgGaugeHide(i);
    }
}

extern s16 D_800EBDF0_minigame;
extern s16 D_800EBDF8_minigame;
extern s16 D_800EBDFA_minigame;

// Frees all gauges.
void MgGaugeKill(void) {
    s32 i;
    s32 j;

    for (i = 0; i < D_800EBDF0_minigame; i++) {
        for (j = 0; j < D_800EBDFC_minigame; j++) {
            espKill(D_800EBDF4_minigame[i].emptySprs[j]);
            espKill(D_800EBDF4_minigame[i].fillSprs[j]);
        }
        HuMemFree(D_800EBDF4_minigame[i].emptySprs);
        HuMemFree(D_800EBDF4_minigame[i].fillSprs);
    }
    HuSprKill(D_800EBDF8_minigame);
    HuSprKill(D_800EBDFA_minigame);
}

// Places a gauge, optionally filling the other way.
void MgGaugePosSet(s16 index, s16 x, s16 y, s16 reverse) {
    MgGauge *entry = &D_800EBDF4_minigame[index];
    s32 i;
    s32 next;

    switch (reverse) {
        case 0:
            for (i = 0; i < D_800EBDFC_minigame; i++) {
                espPosSet(entry->emptySprs[i], x + (i * 10 + 5U), y + 5);
                espPosSet(entry->fillSprs[i], x + (i * 10 + 5U), y + 5);
            }
            break;
        case 1:
            for (i = D_800EBDFC_minigame - 1; i >= 0; i--) {
                espPosSet(entry->emptySprs[i], x + ((D_800EBDFC_minigame - (next = i + 1)) * 10 + 5U), y + 5);
                espPosSet(entry->fillSprs[i], x + ((D_800EBDFC_minigame - next) * 10 + 5U), y + 5);
            }
            break;
    }
}

// Sets the value range.
void MgGaugeRangeSet(s16 index, f32 min, f32 max) {
    D_800EBDF4_minigame[index].min = min;
    D_800EBDF4_minigame[index].max = max;
}

// Sets the fill rate directly, 0 to 1.
void MgGaugeRateSet(s16 index, f32 rate) {
    D_800EBDF4_minigame[index].rate = rate;
    if (!(D_800EBDF4_minigame[index].flags & 1)) {
        MgGaugeDraw(index);
    }
}

// Sets the value within the range.
void MgGaugeValueSet(s16 index, f32 value) {
    f32 range = D_800EBDF4_minigame[index].max - D_800EBDF4_minigame[index].min;

    D_800EBDF4_minigame[index].rate = (value - D_800EBDF4_minigame[index].min) / range;
    if (!(D_800EBDF4_minigame[index].flags & 1)) {
        MgGaugeDraw(index);
    }
}

// Sets the sprite priority of both layers.
void MgGaugePrioSet(s16 index, s32 prio) {
    s32 i;

    for (i = 0; i < D_800EBDFC_minigame; i++) {
        espPriSet(D_800EBDF4_minigame[index].emptySprs[i], (u16)(prio + 1));
        espPriSet(D_800EBDF4_minigame[index].fillSprs[i], (u16)prio);
    }
}

// Shows the cells for the current rate.
void MgGaugeDraw(s16 index) {
    MgGauge *entry = &D_800EBDF4_minigame[index];
    s32 full;
    f32 step;
    f32 frac;
    s32 i;

    entry->flags &= ~1;
    if (!(entry->flags & 2)) {
        full = D_800EBDFC_minigame * entry->rate;
        step = 1.0f / D_800EBDFC_minigame;
        frac = (entry->rate - step * full) / step;
        for (i = 0; i < D_800EBDFC_minigame; i++) {
            espDispOn(entry->emptySprs[i]);
            if (i < full) {
                espDispOn(entry->fillSprs[i]);
                espTPLvlSet(entry->fillSprs[i], 0x100);
            } else if (i == full) {
                espDispOn(entry->fillSprs[i]);
                espTPLvlSet(entry->fillSprs[i], frac * 256.0f);
            } else {
                espDispOff(entry->fillSprs[i]);
            }
        }
    }
}

// Hides a gauge.
void MgGaugeHide(s16 index) {
    s32 i;

    D_800EBDF4_minigame[index].flags |= 1;
    for (i = 0; i < D_800EBDFC_minigame; i++) {
        espDispOff(D_800EBDF4_minigame[index].emptySprs[i]);
        espDispOff(D_800EBDF4_minigame[index].fillSprs[i]);
    }
}

// Per-frame update, flashing a full gauge. Gauge flags: 1 hidden, 2 full.
void MgGaugeUpdate(void) {
    s32 i;
    s32 j;

    for (i = 0; i < D_800EBDF0_minigame; i++) {
        MgGauge *entry = &D_800EBDF4_minigame[i];

        if (!(entry->flags & 1)) {
            if (entry->rate >= 1.0f) {
                if (!(entry->flags & 2)) {
                    entry->flags |= 2;
                    entry->flashTimer = 0;
                }
                if (entry->flashTimer < 2) {
                    for (j = 0; j < D_800EBDFC_minigame; j++) {
                        espDispOff(entry->fillSprs[j]);
                    }
                } else {
                    for (j = 0; j < D_800EBDFC_minigame; j++) {
                        espDispOn(entry->fillSprs[j]);
                    }
                }
                entry->flashTimer = (entry->flashTimer + 1) & 3;
            } else if (entry->flags & 2) {
                entry->flags &= ~2;
                MgGaugeDraw(i);
            }
        }
    }
}
