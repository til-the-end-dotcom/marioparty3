// Shared minigame code: on-screen gauges made of a row of sprites.

#include "common.h"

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
extern MgGauge *MgGauges;
extern u16 MgGaugeCellNum;

extern s16 MgGaugeNum;
extern s16 MgGaugeEmptyAnim;
extern s16 MgGaugeFillAnim;
void MgGaugePosSet(s16, s16, s16, s16);
void MgGaugeRangeSet(s16 index, f32 min, f32 max);
void MgGaugeValueSet(s16 index, f32 value);
void MgGaugePrioSet(s16 index, s32 prio);
void MgGaugeHide(s16 index);

// Creates 'count' gauges of 'size' cells.
void MgGaugeInit(s16 count, u16 cellNum) {
    s32 i;
    s32 j;

    MgGaugeNum = count;
    MgGaugeCellNum = cellNum;
    MgGauges = HuMemAllocTag(count * sizeof(MgGauge), 0x7918);
    MgGaugeEmptyAnim = espFileLoad(0x210018);
    MgGaugeFillAnim = espFileLoad(0x210019);
    for (i = 0; i < count; i++) {
        MgGauges[i].emptySprs = HuMemAllocTag(cellNum * sizeof(u16), 0x7918);
        MgGauges[i].fillSprs = HuMemAllocTag(cellNum * sizeof(u16), 0x7918);
        MgGauges[i].flags = MgGauges[i].flashTimer = 0;
        for (j = 0; j < cellNum; j++) {
            MgGauges[i].emptySprs[j] = InitEspriteSlot(MgGaugeEmptyAnim, 0, 0);
            MgGauges[i].fillSprs[j] = InitEspriteSlot(MgGaugeFillAnim, 0, 0);
        }
        MgGaugePosSet(i, 0x18, 0x10, 0);
        MgGaugeRangeSet(i, 0.0f, 100.0f);
        MgGaugeValueSet(i, 0.0f);
        MgGaugePrioSet(i, 0x8000);
        MgGaugeHide(i);
    }
}

extern s16 MgGaugeNum;
extern s16 MgGaugeEmptyAnim;
extern s16 MgGaugeFillAnim;

// Frees all gauges.
void MgGaugeKill(void) {
    s32 i;
    s32 j;

    for (i = 0; i < MgGaugeNum; i++) {
        for (j = 0; j < MgGaugeCellNum; j++) {
            espKill(MgGauges[i].emptySprs[j]);
            espKill(MgGauges[i].fillSprs[j]);
        }
        HuMemFree(MgGauges[i].emptySprs);
        HuMemFree(MgGauges[i].fillSprs);
    }
    HuSprKill(MgGaugeEmptyAnim);
    HuSprKill(MgGaugeFillAnim);
}

// Places a gauge, optionally filling the other way.
void MgGaugePosSet(s16 index, s16 x, s16 y, s16 reverse) {
    MgGauge *entry = &MgGauges[index];
    s32 i;
    s32 next;

    switch (reverse) {
        case 0:
            for (i = 0; i < MgGaugeCellNum; i++) {
                espPosSet(entry->emptySprs[i], x + (i * 10 + 5U), y + 5);
                espPosSet(entry->fillSprs[i], x + (i * 10 + 5U), y + 5);
            }
            break;
        case 1:
            for (i = MgGaugeCellNum - 1; i >= 0; i--) {
                espPosSet(entry->emptySprs[i], x + ((MgGaugeCellNum - (next = i + 1)) * 10 + 5U), y + 5);
                espPosSet(entry->fillSprs[i], x + ((MgGaugeCellNum - next) * 10 + 5U), y + 5);
            }
            break;
    }
}

// Sets the value range.
void MgGaugeRangeSet(s16 index, f32 min, f32 max) {
    MgGauges[index].min = min;
    MgGauges[index].max = max;
}

// Sets the fill rate directly, 0 to 1.
void MgGaugeRateSet(s16 index, f32 rate) {
    MgGauges[index].rate = rate;
    if (!(MgGauges[index].flags & 1)) {
        MgGaugeDraw(index);
    }
}

// Sets the value within the range.
void MgGaugeValueSet(s16 index, f32 value) {
    f32 range = MgGauges[index].max - MgGauges[index].min;

    MgGauges[index].rate = (value - MgGauges[index].min) / range;
    if (!(MgGauges[index].flags & 1)) {
        MgGaugeDraw(index);
    }
}

// Sets the sprite priority of both layers.
void MgGaugePrioSet(s16 index, s32 prio) {
    s32 i;

    for (i = 0; i < MgGaugeCellNum; i++) {
        espPriSet(MgGauges[index].emptySprs[i], (u16)(prio + 1));
        espPriSet(MgGauges[index].fillSprs[i], (u16)prio);
    }
}

// Shows the cells for the current rate.
void MgGaugeDraw(s16 index) {
    MgGauge *entry = &MgGauges[index];
    s32 full;
    f32 step;
    f32 frac;
    s32 i;

    entry->flags &= ~1;
    if (!(entry->flags & 2)) {
        full = MgGaugeCellNum * entry->rate;
        step = 1.0f / MgGaugeCellNum;
        frac = (entry->rate - step * full) / step;
        for (i = 0; i < MgGaugeCellNum; i++) {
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

    MgGauges[index].flags |= 1;
    for (i = 0; i < MgGaugeCellNum; i++) {
        espDispOff(MgGauges[index].emptySprs[i]);
        espDispOff(MgGauges[index].fillSprs[i]);
    }
}

// Per-frame update, flashing a full gauge. Gauge flags: 1 hidden, 2 full.
void MgGaugeUpdate(void) {
    s32 i;
    s32 j;

    for (i = 0; i < MgGaugeNum; i++) {
        MgGauge *entry = &MgGauges[i];

        if (!(entry->flags & 1)) {
            if (entry->rate >= 1.0f) {
                if (!(entry->flags & 2)) {
                    entry->flags |= 2;
                    entry->flashTimer = 0;
                }
                if (entry->flashTimer < 2) {
                    for (j = 0; j < MgGaugeCellNum; j++) {
                        espDispOff(entry->fillSprs[j]);
                    }
                } else {
                    for (j = 0; j < MgGaugeCellNum; j++) {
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
