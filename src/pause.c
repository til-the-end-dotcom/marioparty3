#include "game/pause.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework_data.h"
#include "game/hmfman.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "mallocblock.h"
#include "include_asm.h"
#include "macros.h"
#include "input.h"

// 22EB0
s16 Hu3DObjIndexGet(HmfData *, const char *);

extern MinigameTable D_800A6D44_main[];

// LOCAL

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
} D_800B2350_main_Struct; // Size 8

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
} UnkPausePrcData; // Size 6

void PauseInfoProc(void);
void PauseInfoFacesSet(s16, s16);
s16 PauseInfoWindowCreate(s16, s16);
omObjData *CharVoicePlayEx(u32, s16, s16, s16);
void HuAuraProc(void);

extern u8 D_800A1590_main[];
extern s16 D_800A159C_main[];
extern u8 *D_800A1610_main[];
extern u8 D_800A1630_main[];
extern u8 D_800A1640_main[][4];
extern s16 D_800B2340_main[3];
extern s16 D_800B2344_main;
extern D_800B2350_main_Struct D_800B2350_main[];
extern omObjData *D_800B2390_main;
extern f32 D_800B23A0_main;
extern f32 D_800B23A4_main;
extern f32 D_800B23A8_main;
extern u16 D_800CE214_main;
extern Process *D_800CE298_main;
extern s16 D_800D0A38_main;
extern u8 D_800D2008_main;
extern s8 D_800D2132_main;
extern s16 D_800D6ADA_main;

// Clears every player's minigame coins, except in minigame type 6.
void MGCoinsReset(void) {
    s32 var_v1;

    if (D_800A6D44_main[GwSystem.minigame_index - 1].minigameType == 6) {
        return;
    }
    for (var_v1 = 0; var_v1 < 4; var_v1++) {
        GW_PLAYER *temp_v0 = &GwPlayer[var_v1];

        temp_v0->gameCoin = 0;
        temp_v0->bonusCoin = 0;
    }
}

// Starts the process that shows the minigame's information on the pause screen.
void PauseInfoCreate(void) {
    D_800CE298_main = omAddPrcObj(PauseInfoProc, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(D_800CE298_main, 0xA0);
}

// Draws the header image, two text windows and a button hint.
// With more than two text entries, pressing left or right on controller 1 changes the page.
void PauseInfoProc(void) {
    void *temp_v0_3;
    s16 sp18[4];
    s16 sp20[2];
    s16 var_s7 = 0;
    s16 var_s6;
    s16 var_s0_3;
    s16 var_s1;
    s16 var_s4;
    s16 var_s2;

    HuPrcSleep(2);
    D_800CB99C_main = 1;
    var_s6 = GwSystem.minigame_index - 1;
    sp18[0] = D_800A6D44_main[var_s6].unk_06;
    sp18[1] = D_800A6D44_main[var_s6].unk_08;
    sp18[2] = D_800A6D44_main[var_s6].unk_0A;
    sp18[3] = D_800A6D44_main[var_s6].unk_0C;
    for (var_s4 = 0; var_s4 < 4; var_s4++) {
        if (sp18[var_s4] == -1) {
            break;
        }
    }
    var_s1 = (var_s4 >= 2) ? 0x41 : 0x6E;
    if (D_800A6D44_main[var_s6].minigameType == 6) {
        var_s1 = 0x8C;
        var_s4 = 0;
    }
    temp_v0_3 = DataRead(0xC008F);
    D_800D0A38_main = HuSprResRead(temp_v0_3);
    D_800D6ADA_main = HuSprGrpCreate(1, 5);
    DataClose(temp_v0_3);
    HuSprResSet(D_800D6ADA_main, 0, D_800D0A38_main, 0);
    HuSprAttrSet(D_800D6ADA_main, 0, 0x01001000);
    HuSprPosSet(D_800D6ADA_main, 0, 0xA0, var_s1 - 20);
    HuSprPriSet(D_800D6ADA_main, 0, 1);
    for (var_s2 = 0; var_s2 < ARRAY_COUNT(D_800B2340_main) - 1; var_s2++) {
        D_800B2340_main[var_s2] = PauseInfoWindowCreate(0x3C, var_s1 + var_s2 * 0x41);
    }
    for (var_s2 = 0; var_s2 < ARRAY_COUNT(D_800B2340_main) - 1; var_s2++) {
        PauseInfoFacesSet(D_800B2340_main[var_s2], var_s6);
        if (var_s4 <= var_s2 + var_s7 * 2) {
            HuWinDispOff(D_800B2340_main[var_s2]);
        } else {
            HuWinDispOn(D_800B2340_main[var_s2]);
            HuWinMesSet(D_800B2340_main[var_s2], sp18[var_s2 + var_s7 * 2], -1, -1);
        }
    }
    if (var_s4 < 3) {
        HuWinMesMaxSizeGet(1, sp20, 0x3919);
        D_800B2344_main = var_s0_3 = HuWinCreate((0x140 - sp20[0]) / 2, 0xE0 - sp20[1], sp20[0], sp20[1], 0, 0);
        HuWinMesSet(var_s0_3, 0x3919, -1, -1);
    } else {
        HuWinMesMaxSizeGet(1, sp20, 0x3918);
        D_800B2344_main = var_s0_3 = HuWinCreate((0x140 - sp20[0]) / 2, 0xE0 - sp20[1], sp20[0], sp20[1], 0, 0);
        HuWinMesSet(var_s0_3, 0x3918, -1, -1);
    }
    HuWinMesColSet(var_s0_3, 0);
    HuWinMesSpeedSet(var_s0_3, 0);
    HuWinPriSet(var_s0_3, 0);
    HuWinBGTPLvlSet(var_s0_3, 0xD0);
    HuWinBGColSet(var_s0_3, 0xFF, 0xFF, 0xFF);
    HuPrcVSleep();
    HuAudFXPlay(6);
    D_800D2132_main = 1;
    while (omPauseChk() != 0) {
        if (var_s4 >= 3 && (D_800C9520_main[0] & 0x300)) {
            var_s7 ^= 1;
            for (var_s2 = 0; var_s2 < 2; var_s2++) {
                PauseInfoFacesSet(D_800B2340_main[var_s2], var_s6);
                if (var_s4 <= var_s2 + var_s7 * 2) {
                    HuWinDispOff(D_800B2340_main[var_s2]);
                } else {
                    HuWinDispOn(D_800B2340_main[var_s2]);
                    HuWinMesSet(D_800B2340_main[var_s2], sp18[var_s2 + var_s7 * 2], -1, -1);
                }
            }
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Sets a window's insert strings 0 to 3 to the players' character messages, ordered by team.
void PauseInfoFacesSet(s16 arg0, s16 arg1) {
    u8 sp10[4];
    s16 var_a2;
    s16 var_a1;
    s16 var_s0;

    var_a2 = 0;
    for (var_s0 = 0; var_s0 < 4; var_s0++) {
        for (var_a1 = 0; var_a1 < 4; var_a1++) {
            if (var_s0 == GwPlayer[var_a1].group) {
                sp10[var_a2] = var_a1;
                var_a2++;
            }
        }
        if (var_a2 >= 4) {
            break;
        }
    }
    for (var_s0 = 0; var_s0 < 4; var_s0++) {
        HuWinInsertMesSet(arg0, 0x1C00 + GwPlayer[sp10[var_s0]].chr, var_s0);
    }
}

// Removes the windows, sprite and process made by PauseInfoProc.
void PauseInfoKill(void) {
    s16 i;

    HuSprGrpKill(D_800D6ADA_main);
    HuSprKill(D_800D0A38_main);
    if (D_800CE214_main == 0) {
        for (i = 0; i < ARRAY_COUNT(D_800B2340_main); i++) {
            HuWinKill(D_800B2340_main[i]);
        }
    }
    omDelPrcObj(D_800CE298_main);
}

// Creates one of the pause screen's text windows and returns its id.
s16 PauseInfoWindowCreate(s16 arg0, s16 arg1) {
    TextWindow *temp_v0_2;
    s16 temp_v0;

    temp_v0 = HuWinCreate(arg0, arg1, 0xC8, 0x3C, 0, 0);
    HuWinPriSet(temp_v0, 0);
    temp_v0_2 = &D_800CC69C_main[temp_v0];
    temp_v0_2->unk_29 = 0;
    temp_v0_2->unk_2A = 1;
    HuWinMesSpeedSet(temp_v0, 0);
    HuWinBGTPLvlSet(temp_v0, 0xD0);
    HuWinBGColSet(temp_v0, 0x30, 0x40, 0x80);
    HuWinMesPalSet(temp_v0, 2, 0x40, 0xFF, 0xFF);
    return temp_v0;
}

// Finds the voice line matching the low byte of a sound code, or -1.
s32 CharVoiceLineFind(s32 arg0) {
    u32 var_v0;
    u32 var_v1;

    for (var_v1 = 0; var_v1 < 9; var_v1++) {
        if ((arg0 & 0xFF) == D_800A1590_main[var_v1]) {
            break;
        }
    }
    if (var_v1 >= 9) {
        var_v1 = -1;
    }
    return var_v1;
}

// Empties the pending voice slots.
void CharVoiceInit(void) {
    s32 var_v1;

    D_800B2390_main = NULL;
    for (var_v1 = 0; var_v1 < 8; var_v1++) {
        D_800B2350_main[var_v1].unk00 = -1;
    }
}

// Splits a sound code into a voice line (low byte) and a character (third byte), and looks up
// the base sound id and start delay. Returns the delay, or -1 if this character has no such line.
s16 CharVoiceDecode(u32 arg0, D_800B2350_main_Struct *arg1) {
    s32 temp_v0;
    s32 var_v1;
    s16 var_a2;
    s16 var_a1;
    s32 temp_a0;

    temp_v0 = CharVoiceLineFind(arg0);
    if (temp_v0 < 0) {
        return -1;
    }
    temp_a0 = (arg0 >> 16) & 0xFF;
    for (var_v1 = 0; var_v1 < 8; var_v1++) {
        if (temp_a0 == D_800A1630_main[var_v1]) {
            break;
        }
    }
    if (var_v1 >= 8) {
        return -1;
    }
    temp_a0 = var_v1;
    var_a2 = D_800A159C_main[temp_v0];
    var_a1 = D_800A1610_main[temp_a0][temp_v0];
    var_v1 = var_a1;
    if (var_v1 == 0xFF) {
        var_a1 = -1;
        var_a2 = -1;
    }
    if (arg1 != NULL) {
        arg1->unk00 = var_a2;
        arg1->unk06 = temp_a0;
        arg1->unk07 = var_a1 + 1;
    }
    return var_a1;
}

// https://decomp.me/scratch/TTLIZ
void CharVoiceUpdate(omObjData *);
void HuAudFXPanSet(s16 arg0, s16 arg1);

// Object function: counts down each character's delay, then plays the line with its pan and volume.
void CharVoiceUpdate(omObjData *obj) {
    s32 i;
    s16 id;
    u8 type;
    s32 sfx;

    for (i = 0; i < 8; i++) {
        if (D_800B2350_main[i].unk00 < 0) {
            continue;
        }
        if (D_800B2350_main[i].unk07 != 0) {
            D_800B2350_main[i].unk07--;
            continue;
        }
        type = D_800B2350_main[i].unk05;
        if (type < 4) {
            sfx = D_800B2350_main[i].unk00 + D_800B2350_main[i].unk06 + 1;
            id = HuAudFXPlayPlayerChecked(sfx, (s8)type);
        } else {
            sfx = D_800B2350_main[i].unk00 + D_800B2350_main[i].unk06 + 1;
            id = HuAudFXPlayPlayer(sfx, obj->work[0]);
            obj->work[0]++;
            if (obj->work[0] >= 4) {
                obj->work[0] = 0;
            }
        }
        if (id >= 0) {
            if (D_800B2350_main[i].unk02 >= 0) {
                HuAudFXPanSet(id, D_800B2350_main[i].unk02);
            }
            if (D_800B2350_main[i].unk04 >= 0) {
                HuAudFXVolSet(id, D_800B2350_main[i].unk04);
            }
        }
        D_800B2350_main[i].unk00 = -1;
    }
}

// Queues a character voice line with default pan, volume and channel.
omObjData *CharVoicePlay(u32 arg0) {
    return CharVoicePlayEx(arg0, -1, -1, -1);
}

// Queues a voice line with a pan.
omObjData *CharVoicePlayPan(u32 arg0, s16 arg1) {
    return CharVoicePlayEx(arg0, arg1, -1, -1);
}

// Queues a voice line with a pan on one player's channels.
omObjData *CharVoicePlayPanPlayer(u32 arg0, s16 arg1, s16 arg2) {
    return CharVoicePlayEx(arg0, arg1, -1, arg2);
}

// Queues a voice line with pan (arg1), volume (arg2) and player channel (arg3); -1 means default.
// One line can be pending per character. Returns the update object.
omObjData *CharVoicePlayEx(u32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_800B2350_main_Struct sp18;
    omObjData *temp_v0_2;

    if (CharVoiceDecode(arg0, &sp18) >= 0) {
        u8 temp_06 = sp18.unk06;

        D_800B2350_main[temp_06].unk00 = sp18.unk00;
        D_800B2350_main[temp_06].unk02 = arg1;
        D_800B2350_main[temp_06].unk04 = arg2;
        D_800B2350_main[temp_06].unk05 = arg3;
        D_800B2350_main[temp_06].unk06 = sp18.unk06;
        D_800B2350_main[temp_06].unk07 = sp18.unk07;
        if (D_800B2390_main == NULL) {
            D_800B2390_main = omAddObj(32000, 0, 0, -1, CharVoiceUpdate);
            D_800B2390_main->work[0] = 0;
        }
    }
    return D_800B2390_main;
}

// Starts a color animation on a model's "aura" part; arg1 is how fast the bands move.
void HuAuraCreate(s16 arg0, s16 arg1) {
    HmfData *temp_s0 = HmfModelData[arg0].hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *var_a0;
    Process *temp_v0_4;
    UnkPausePrcData *temp_v0_5;
    s16 temp_v0;
    s16 temp_v1;
    s16 var_a1;

    temp_v0 = Hu3DObjIndexGet(temp_s0, "aura");
    temp_v1 = temp_s0->unk60[temp_v0].unk22;
    var_a0 = temp_s0->unk60[temp_v0].unk54;
    for (var_a1 = 0; var_a1 < temp_v1; var_a1++, var_a0++) {
        var_a0->unk00 |= 0x80;
    }
    Hu3DModelRemakeStatic(arg0);
    Hu3DModelDynamicFree(arg0);
    Hu3DModelVtxBufferCopy(arg0);
    temp_v0_4 = omAddPrcObj(HuAuraProc, 0x3F00, 0x1000, 0);
    omPrcSetStatBit(temp_v0_4, 0xA0);
    temp_v0_4->user_data = temp_v0_5 = HuMemAllocTag(sizeof(UnkPausePrcData), 31000);
    temp_v0_5->unk00 = arg0;
    temp_v0_5->unk02 = temp_v0;
    temp_v0_5->unk04 = arg1;
    HmfModelData[arg0].unkBC = (void *)temp_v0_4; // TODO: is unkBC just a void* data?
    D_800B23A0_main = D_800B23A4_main = D_800B23A8_main = 1.0f;
}

// HuAuraCreate at speed 5.
void HuAuraCreateDefault(s16 arg0) {
    HuAuraCreate(arg0, 5);
}

// Every frame, colors each vertex by its distance from the origin, cycling through 8 colors.
void HuAuraProc(void) {
    s32 var_s1 = 0;
    UnkPausePrcData *temp_s4 = HuPrcCurrentGet()->user_data;
    HmfData *temp_s6 = HmfModelData[temp_s4->unk00].hmf;
    s16 temp_v0_2 = temp_s6->unk60[temp_s4->unk02].unk2A;
    s16 temp_v1_0 = temp_s6->unk60[temp_s4->unk02].unk28;

    while (TRUE) {
        Vtx *var_s0 = &temp_s6->unk44[D_800D2008_main][temp_v1_0];
        s16 var_s2;

        for (var_s2 = 0; var_s2 < temp_v0_2; var_s2++, var_s0++) {
            f32 temp_f12 = var_s0->v.ob[0];
            f32 temp_f0 = var_s0->v.ob[1];
            f32 temp_f2 = var_s0->v.ob[2];
            f32 temp_f0_2 = HuSqrtf(temp_f12 * temp_f12 + temp_f0 * temp_f0 + temp_f2 * temp_f2) + var_s1;
            f32 temp_f32 = (s16)temp_f0_2;
            f32 temp_f6 = ((s16)temp_f0_2 % 30) / 30.0f;
            s16 temp_v0_4 = (s16)(temp_f32 / 30.0f) % 8;
            s32 var_a1 = D_800A1640_main[temp_v0_4][0];
            s32 var_a2 = D_800A1640_main[temp_v0_4][1];
            s32 var_a3 = D_800A1640_main[temp_v0_4][2];
            s16 temp_v1 = (temp_v0_4 + 1) % 8;

            var_s0->v.cn[0] = (s32)((D_800A1640_main[temp_v1][0] * temp_f6 + (1.0f - temp_f6) * var_a1) * D_800B23A0_main);
            var_s0->v.cn[1] = (s32)((D_800A1640_main[temp_v1][1] * temp_f6 + (1.0f - temp_f6) * var_a2) * D_800B23A4_main);
            var_s0->v.cn[2] = (s32)((D_800A1640_main[temp_v1][2] * temp_f6 + (1.0f - temp_f6) * var_a3) * D_800B23A8_main);
        }
        var_s1 += temp_s4->unk04;
        if (var_s1 > 240) {
            var_s1 -= 240;
        } else if (var_s1 < 0) {
            var_s1 += 240;
        }
        HuPrcVSleep();
    }
}

// Stops the aura animation on a model.
void HuAuraKill(s16 arg0) {
    Process *temp_s0 = (void *)HmfModelData[arg0].unkBC; // TODO

    HuMemFree(temp_s0->user_data);
    omDelPrcObj(temp_s0);
}

// Scales the aura's red, green and blue (shared by every aura; the first argument is unused).
void HuAuraColorScaleSet(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    D_800B23A0_main = arg1;
    D_800B23A4_main = arg2;
    D_800B23A8_main = arg3;
}

const char D_800A7A28_main[] = "CAME";
const char D_800A7A30_main[] = "STAT";
