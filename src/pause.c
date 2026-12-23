// Pause screen information for a mini-game, character voice lines, and the color animation on a
// model's "aura" part. Start with PauseInfoProc (pause screen), CharVoicePlayEx (voice) and
// HuAuraCreate (aura).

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
    /* 0x00 */ s16 soundId;
    /* 0x02 */ s16 pan;
    /* 0x04 */ s8 vol;
    /* 0x05 */ u8 channel;
    /* 0x06 */ u8 chr;
    /* 0x07 */ u8 delay;
} CharVoicePending; // Size 8

typedef struct {
    /* 0x00 */ s16 modelNo;
    /* 0x02 */ s16 objNo;
    /* 0x04 */ s16 speed;
} PauseAuraWork; // Size 6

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
extern CharVoicePending D_800B2350_main[];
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
    s32 i;

    if (D_800A6D44_main[GwSystem.minigame_index - 1].minigameType == 6) {
        return;
    }
    for (i = 0; i < 4; i++) {
        GW_PLAYER *player = &GwPlayer[i];

        player->gameCoin = 0;
        player->bonusCoin = 0;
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
    void *data;
    s16 mes[4];
    s16 size[2];
    s16 page = 0;
    s16 gameNo;
    s16 win;
    s16 y;
    s16 mesNum;
    s16 i;

    HuPrcSleep(2);
    D_800CB99C_main = 1;
    gameNo = GwSystem.minigame_index - 1;
    mes[0] = D_800A6D44_main[gameNo].unk_06;
    mes[1] = D_800A6D44_main[gameNo].unk_08;
    mes[2] = D_800A6D44_main[gameNo].unk_0A;
    mes[3] = D_800A6D44_main[gameNo].unk_0C;
    for (mesNum = 0; mesNum < 4; mesNum++) {
        if (mes[mesNum] == -1) {
            break;
        }
    }
    y = (mesNum >= 2) ? 0x41 : 0x6E;
    if (D_800A6D44_main[gameNo].minigameType == 6) {
        y = 0x8C;
        mesNum = 0;
    }
    data = DataRead(0xC008F);
    D_800D0A38_main = HuSprResRead(data);
    D_800D6ADA_main = HuSprGrpCreate(1, 5);
    DataClose(data);
    HuSprResSet(D_800D6ADA_main, 0, D_800D0A38_main, 0);
    HuSprAttrSet(D_800D6ADA_main, 0, 0x01001000);
    HuSprPosSet(D_800D6ADA_main, 0, 0xA0, y - 20);
    HuSprPriSet(D_800D6ADA_main, 0, 1);
    for (i = 0; i < ARRAY_COUNT(D_800B2340_main) - 1; i++) {
        D_800B2340_main[i] = PauseInfoWindowCreate(0x3C, y + i * 0x41);
    }
    for (i = 0; i < ARRAY_COUNT(D_800B2340_main) - 1; i++) {
        PauseInfoFacesSet(D_800B2340_main[i], gameNo);
        if (mesNum <= i + page * 2) {
            HuWinDispOff(D_800B2340_main[i]);
        } else {
            HuWinDispOn(D_800B2340_main[i]);
            HuWinMesSet(D_800B2340_main[i], mes[i + page * 2], -1, -1);
        }
    }
    if (mesNum < 3) {
        HuWinMesMaxSizeGet(1, size, 0x3919);
        D_800B2344_main = win = HuWinCreate((0x140 - size[0]) / 2, 0xE0 - size[1], size[0], size[1], 0, 0);
        HuWinMesSet(win, 0x3919, -1, -1);
    } else {
        HuWinMesMaxSizeGet(1, size, 0x3918);
        D_800B2344_main = win = HuWinCreate((0x140 - size[0]) / 2, 0xE0 - size[1], size[0], size[1], 0, 0);
        HuWinMesSet(win, 0x3918, -1, -1);
    }
    HuWinMesColSet(win, 0);
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0);
    HuWinBGTPLvlSet(win, 0xD0);
    HuWinBGColSet(win, 0xFF, 0xFF, 0xFF);
    HuPrcVSleep();
    HuAudFXPlay(6);
    D_800D2132_main = 1;
    while (omPauseChk() != 0) {
        if (mesNum >= 3 && (D_800C9520_main[0] & 0x300)) {
            page ^= 1;
            for (i = 0; i < 2; i++) {
                PauseInfoFacesSet(D_800B2340_main[i], gameNo);
                if (mesNum <= i + page * 2) {
                    HuWinDispOff(D_800B2340_main[i]);
                } else {
                    HuWinDispOn(D_800B2340_main[i]);
                    HuWinMesSet(D_800B2340_main[i], mes[i + page * 2], -1, -1);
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
void PauseInfoFacesSet(s16 win, s16 gameNo) {
    u8 players[4];
    s16 n;
    s16 j;
    s16 team;

    n = 0;
    for (team = 0; team < 4; team++) {
        for (j = 0; j < 4; j++) {
            if (team == GwPlayer[j].group) {
                players[n] = j;
                n++;
            }
        }
        if (n >= 4) {
            break;
        }
    }
    for (team = 0; team < 4; team++) {
        HuWinInsertMesSet(win, 0x1C00 + GwPlayer[players[team]].chr, team);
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
s16 PauseInfoWindowCreate(s16 x, s16 y) {
    TextWindow *window;
    s16 win;

    win = HuWinCreate(x, y, 0xC8, 0x3C, 0, 0);
    HuWinPriSet(win, 0);
    window = &D_800CC69C_main[win];
    window->unk_29 = 0;
    window->unk_2A = 1;
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0xD0);
    HuWinBGColSet(win, 0x30, 0x40, 0x80);
    HuWinMesPalSet(win, 2, 0x40, 0xFF, 0xFF);
    return win;
}

// Finds the voice line matching the low byte of a sound code, or -1.
s32 CharVoiceLineFind(s32 code) {
    u32 unused;
    u32 i;

    for (i = 0; i < 9; i++) {
        if ((code & 0xFF) == D_800A1590_main[i]) {
            break;
        }
    }
    if (i >= 9) {
        i = -1;
    }
    return i;
}

// Empties the pending voice slots.
void CharVoiceInit(void) {
    s32 i;

    D_800B2390_main = NULL;
    for (i = 0; i < 8; i++) {
        D_800B2350_main[i].soundId = -1;
    }
}

// Splits a sound code into a voice line (low byte) and a character (third byte), and looks up
// the base sound id and start delay. Returns the delay, or -1 if this character has no such line.
s16 CharVoiceDecode(u32 code, CharVoicePending *out) {
    s32 line;
    s32 i;
    s16 soundId;
    s16 delay;
    s32 chr;

    line = CharVoiceLineFind(code);
    if (line < 0) {
        return -1;
    }
    chr = (code >> 16) & 0xFF;
    for (i = 0; i < 8; i++) {
        if (chr == D_800A1630_main[i]) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    chr = i;
    soundId = D_800A159C_main[line];
    delay = D_800A1610_main[chr][line];
    i = delay;
    if (i == 0xFF) {
        delay = -1;
        soundId = -1;
    }
    if (out != NULL) {
        out->soundId = soundId;
        out->chr = chr;
        out->delay = delay + 1;
    }
    return delay;
}

// https://decomp.me/scratch/TTLIZ
void CharVoiceUpdate(omObjData *);
void HuAudFXPanSet(s16 channel, s16 pan);

// Object function: counts down each character's delay, then plays the line with its pan and volume.
void CharVoiceUpdate(omObjData *obj) {
    s32 i;
    s16 voice;
    u8 channel;
    s32 soundNo;

    for (i = 0; i < 8; i++) {
        if (D_800B2350_main[i].soundId < 0) {
            continue;
        }
        if (D_800B2350_main[i].delay != 0) {
            D_800B2350_main[i].delay--;
            continue;
        }
        channel = D_800B2350_main[i].channel;
        if (channel < 4) {
            soundNo = D_800B2350_main[i].soundId + D_800B2350_main[i].chr + 1;
            voice = HuAudFXPlayPlayerChecked(soundNo, (s8)channel);
        } else {
            soundNo = D_800B2350_main[i].soundId + D_800B2350_main[i].chr + 1;
            voice = HuAudFXPlayPlayer(soundNo, obj->work[0]);
            obj->work[0]++;
            if (obj->work[0] >= 4) {
                obj->work[0] = 0;
            }
        }
        if (voice >= 0) {
            if (D_800B2350_main[i].pan >= 0) {
                HuAudFXPanSet(voice, D_800B2350_main[i].pan);
            }
            if (D_800B2350_main[i].vol >= 0) {
                HuAudFXVolSet(voice, D_800B2350_main[i].vol);
            }
        }
        D_800B2350_main[i].soundId = -1;
    }
}

// Queues a character voice line with default pan, volume and channel.
omObjData *CharVoicePlay(u32 code) {
    return CharVoicePlayEx(code, -1, -1, -1);
}

// Queues a voice line with a pan.
omObjData *CharVoicePlayPan(u32 code, s16 pan) {
    return CharVoicePlayEx(code, pan, -1, -1);
}

// Queues a voice line with a pan on one player's channels.
omObjData *CharVoicePlayPanPlayer(u32 code, s16 pan, s16 channel) {
    return CharVoicePlayEx(code, pan, -1, channel);
}

// Queues a voice line with a pan, volume and player channel; -1 means default.
// One line can be pending per character. Returns the update object.
omObjData *CharVoicePlayEx(u32 code, s16 pan, s16 vol, s16 channel) {
    CharVoicePending line;
    omObjData *unused;

    if (CharVoiceDecode(code, &line) >= 0) {
        u8 chr = line.chr;

        D_800B2350_main[chr].soundId = line.soundId;
        D_800B2350_main[chr].pan = pan;
        D_800B2350_main[chr].vol = vol;
        D_800B2350_main[chr].channel = channel;
        D_800B2350_main[chr].chr = line.chr;
        D_800B2350_main[chr].delay = line.delay;
        if (D_800B2390_main == NULL) {
            D_800B2390_main = omAddObj(32000, 0, 0, -1, CharVoiceUpdate);
            D_800B2390_main->work[0] = 0;
        }
    }
    return D_800B2390_main;
}

// Starts a color animation on a model's "aura" part; speed is how fast the bands move.
void HuAuraCreate(s16 modelNo, s16 speed) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *part;
    Process *process;
    PauseAuraWork *work;
    s16 objNo;
    s16 partNum;
    s16 i;

    objNo = Hu3DObjIndexGet(hmf, "aura");
    partNum = hmf->unk60[objNo].unk22;
    part = hmf->unk60[objNo].unk54;
    for (i = 0; i < partNum; i++, part++) {
        part->unk00 |= 0x80;
    }
    Hu3DModelRemakeStatic(modelNo);
    Hu3DModelDynamicFree(modelNo);
    Hu3DModelVtxBufferCopy(modelNo);
    process = omAddPrcObj(HuAuraProc, 0x3F00, 0x1000, 0);
    omPrcSetStatBit(process, 0xA0);
    process->user_data = work = HuMemAllocTag(sizeof(PauseAuraWork), 31000);
    work->modelNo = modelNo;
    work->objNo = objNo;
    work->speed = speed;
    HmfModelData[modelNo].unkBC = (void *)process; // TODO: is unkBC just a void* data?
    D_800B23A0_main = D_800B23A4_main = D_800B23A8_main = 1.0f;
}

// HuAuraCreate at speed 5.
void HuAuraCreateDefault(s16 modelNo) {
    HuAuraCreate(modelNo, 5);
}

// Every frame, colors each vertex by its distance from the origin, cycling through 8 colors.
void HuAuraProc(void) {
    s32 phase = 0;
    PauseAuraWork *work = HuPrcCurrentGet()->user_data;
    HmfData *hmf = HmfModelData[work->modelNo].hmf;
    s16 vtxNum = hmf->unk60[work->objNo].unk2A;
    s16 vtxStart = hmf->unk60[work->objNo].unk28;

    while (TRUE) {
        Vtx *vtx = &hmf->unk44[D_800D2008_main][vtxStart];
        s16 i;

        for (i = 0; i < vtxNum; i++, vtx++) {
            f32 x = vtx->v.ob[0];
            f32 y = vtx->v.ob[1];
            f32 z = vtx->v.ob[2];
            f32 dist = HuSqrtf(x * x + y * y + z * z) + phase;
            f32 whole = (s16)dist;
            f32 blend = ((s16)dist % 30) / 30.0f;
            s16 band = (s16)(whole / 30.0f) % 8;
            s32 r = D_800A1640_main[band][0];
            s32 g = D_800A1640_main[band][1];
            s32 b = D_800A1640_main[band][2];
            s16 next = (band + 1) % 8;

            vtx->v.cn[0] = (s32)((D_800A1640_main[next][0] * blend + (1.0f - blend) * r) * D_800B23A0_main);
            vtx->v.cn[1] = (s32)((D_800A1640_main[next][1] * blend + (1.0f - blend) * g) * D_800B23A4_main);
            vtx->v.cn[2] = (s32)((D_800A1640_main[next][2] * blend + (1.0f - blend) * b) * D_800B23A8_main);
        }
        phase += work->speed;
        if (phase > 240) {
            phase -= 240;
        } else if (phase < 0) {
            phase += 240;
        }
        HuPrcVSleep();
    }
}

// Stops the aura animation on a model.
void HuAuraKill(s16 modelNo) {
    Process *process = (void *)HmfModelData[modelNo].unkBC; // TODO

    HuMemFree(process->user_data);
    omDelPrcObj(process);
}

// Scales the aura's red, green and blue (shared by every aura; the first argument is unused).
void HuAuraColorScaleSet(s32 unused, f32 r, f32 g, f32 b) {
    D_800B23A0_main = r;
    D_800B23A4_main = g;
    D_800B23A8_main = b;
}

const char D_800A7A28_main[] = "CAME";
const char D_800A7A30_main[] = "STAT";
