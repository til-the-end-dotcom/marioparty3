// The full board map screen: the background picture, an icon for each thing registered
// by the board, a line from each player's box to their position, and the character icons.

#include "common.h"
#include "game/board.h"
#include "EC3B0.h"
#include "FA250.h"
#include "106A50.h"
#include "106640.h"
#include "105D50.h"
#include "EE660.h"
#include "F5B90.h"

typedef struct MBMapIcon {
    /* 0x00 */ s8 type;
    /* 0x04 */ Object* obj;
    /* 0x08 */ Process *process;
    /* 0x0C */ s16 ofsX;
    /* 0x0E */ s16 ofsY;
    /* 0x10 */ Vec pos;
} MBMapIcon;

typedef struct StarGlowData {
    s16 sprGrp;
    s16 memberNo;
} StarGlowData; //sizeof 0x4


extern s16 mbMapFullLineXTbl[];
extern s16 mbMapFullLineYTbl[];
extern s32 mbMapFullBackNo;
extern s16 mbMapFullIconNum;
extern MBMapIcon mbMapFullIconTbl[32];
extern s16 mbMapFullPlayerX[];
extern s16 mbMapFullPlayerY[];
extern MBSprSet* mbMapFullLineTbl[];
extern s16 mbMapFullSelPlayer;
extern s32 D_801007A0_shared_board[];
extern s16 D_801007D4_shared_board[][4];
extern s32 D_80100804_shared_board[];
extern s32 D_80100824_shared_board[];
extern s32 mbBackNo;

// Set the board's map picture and empty the icon list.
void MBMapFullInit(s32 backNo) {
    s32 i;

    mbMapFullBackNo = backNo;
    for (i = 0; i < ARRAY_COUNT(mbMapFullIconTbl); i++) {
        mbMapFullIconTbl[i].type = -1;
    }

    mbMapFullIconNum = 0;
}

// Empty.
void MBMapFullClose(void) {
}

// Register a map icon that follows an object, with a screen offset. Returns its index.
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY) {
    MBMapIcon* entry;

    entry = &mbMapFullIconTbl[mbMapFullIconNum++];
    entry->type = type;
    entry->obj = obj;
    entry->ofsX = ofsX;
    entry->ofsY = ofsY;
    return mbMapFullIconNum - 1;
}

// Remove a map icon.
void MBMapFullIconKill(s32 iconNo) {
    mbMapFullIconTbl[iconNo].type = -1;
}

// Register a map icon at a fixed board position.
void MBMapFullIconPosAdd(s8 type, Vec* pos, s16 ofsX, s16 ofsY) {
    MBMapIcon* entry;

    entry = &mbMapFullIconTbl[mbMapFullIconNum++];
    entry->type = type;
    entry->obj = 0;
    entry->ofsX = ofsX;
    entry->ofsY = ofsY;
    HuVecCopy3F(&entry->pos, pos);
}

// Delete the glow processes of the full map icons. Called by MBMapFullMain.
static void MBMapFullStarGlowKill(void) {
    MBMapIcon *entry;
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(mbMapFullIconTbl); i++) {
        entry = &mbMapFullIconTbl[i];
        if (entry->type >= 0) {
            if (entry->process != NULL) {
                omDelPrcObj(entry->process);
            }
            entry->process = NULL;
        }
    }
}

// Flash and pulse the star icon's glow.
static void MBMapFullStarGrow(void) {
    f32 wave;
    f32 scaleAngle;
    f32 flashAngle;
    StarGlowData* work;
    s32 green;

    work = HuPrcCurrentGet()->user_data;
    scaleAngle = 0.0f;
    flashAngle = 0.0f;
    while (1) {
        wave = sindf(flashAngle);
        wave = ((wave < 0.0f)) ? -wave : wave;

        green = (s32) (wave * 255.0f);
        flashAngle += 6.0f;
        
        if (flashAngle > 360.0f) {
            flashAngle -= 360.0f;
        }
        
        HuSprColorAlphaSet(work->sprGrp, work->memberNo, 0xFF, green, 0, 0xC0);

        wave = sindf(scaleAngle);
        wave = (wave < 0.0f) ? 0.0f : 0.2f;
        
        scaleAngle += 15.0f;
        if (scaleAngle > 360.0f) {
            scaleAngle -= 360.0f;
        }

        HuSprScaleSet(work->sprGrp, work->memberNo, wave + 1.0f, wave + 1.0f);
        HuPrcVSleep();        
    }
}

// Start a MBMapFullStarGrow process for one member of a sprite group and return it. Called by
// MBMapFullMain.
static Process* MBMapFullStarGlowCreate(s16 sprGrp, s16 memberNo) {
    StarGlowData* work;
    Process* proc;

    proc = omAddPrcObj(MBMapFullStarGrow, 0x1005, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(StarGlowData));
    proc->user_data = work;
    work->sprGrp = sprGrp;
    work->memberNo = memberNo;
    return proc;
}

// Stretch and turn a line so it runs from the player's box to their position.
static void MBMapFullLinePosFix(MBSprSet* line, s16 playerNo) {
    Vec diff;
    f32 vecAngle;

    HuSprPosSet(line->spriteGroup, 0, mbMapFullLineXTbl[playerNo], mbMapFullLineYTbl[playerNo]);
    HuSprPosSet(line->spriteGroup, 1, mbMapFullLineXTbl[playerNo], mbMapFullLineYTbl[playerNo]);
    diff.x = mbMapFullPlayerX[playerNo] - mbMapFullLineXTbl[playerNo];
    diff.y = 0;
    diff.z = mbMapFullPlayerY[playerNo] - mbMapFullLineYTbl[playerNo];
    vecAngle = MBVecAngleGet(&diff);
    HuSprScaleSet(line->spriteGroup, 0, 0.25f, HuSqrtf((diff.x * diff.x) + (diff.z * diff.z)) / 32.0f);
    HuSprZRotSet(line->spriteGroup, 0, vecAngle);
}

// Create a two-part sprite set for each of the four players, place it with MBMapFullLinePosFix and
// keep it in mbMapFullLineTbl. Called by MBMapFullMain.
void MBMapFullLineCreate(void) {
    MBSprSet* line;
    s32 i;
    void* data;
    void* data2;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        line = MBSprSetCreate(2, 0);
        data = DataRead(0x1301CE);
        line->model[0] = HuSprResRead(data);
        HuSprResSet(line->spriteGroup, 0, line->model[0], 0);
        HuSprAttrSet(line->spriteGroup, 0, 0x01001808);
        HuSprPriSet(line->spriteGroup, 0, 2);
        HuSprColorAlphaSet(line->spriteGroup, 0, 0, 0, 0xFF, 0x80);
        DataClose(data);
        data2 = DataRead(0x1301CD);
        line->model[1] = HuSprResRead(data2);
        HuSprResSet(line->spriteGroup, 1, line->model[1], 0);
        HuSprAttrSet(line->spriteGroup, 1, 0x01001808);
        HuSprPriSet(line->spriteGroup, 1, 2);
        HuSprColorAlphaSet(line->spriteGroup, 1, 0, 0, 0xFF, 0x80);
        DataClose(data2);
        MBMapFullLinePosFix(line, i);
        mbMapFullLineTbl[i] = line;
    }
}

// Delete the four sprite sets made by MBMapFullLineCreate.
void MBMapFullLineKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBSprSetKill(mbMapFullLineTbl[i]);
    }
}

// Flash the selected player's line and draw the others behind it.
static void MBMapFullLineFlash(void) {
    MBSprSet *line;
    s16 sel;
    s32 i;
    s16 alpha;
    f32 angle;

    sel = -1;
    angle = 90.0f;

    while (1) {
        //TODO: matching hack
        if (line->spriteGroup) {
            HuPrcVSleep();
        } else {
            HuPrcVSleep();
        }
        
        if (sel != mbMapFullSelPlayer) {
            sel = mbMapFullSelPlayer;
            for (i = 0; i < 4; i++) {
                line = mbMapFullLineTbl[i];
                if (i == sel) {
                    HuSprPriSet(line->spriteGroup, 0, 2);
                    HuSprPriSet(line->spriteGroup, 1, 2);
                } else {
                    HuSprColorAlphaSet(line->spriteGroup, 0, 0, 0, 0xFF, 0xA0);
                    HuSprColorAlphaSet(line->spriteGroup, 1, 0, 0, 0xFF, 0xFF);
                    HuSprPriSet(line->spriteGroup, 0, 3);
                    HuSprPriSet(line->spriteGroup, 1, 3);
                }
                
                HuSprAttrReset(line->spriteGroup, 0, 0x8000);
                HuSprAttrReset(line->spriteGroup, 1, 0x8000);
            }
        }

        line = mbMapFullLineTbl[sel];
        alpha = (sindf(angle) * 255.0f);
        alpha = (alpha < 0) ? -alpha : alpha;
        
        angle += 6.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
 
        HuSprColorAlphaSet(line->spriteGroup, 0, 0xFF, alpha, 0, 0xA0);
        HuSprColorAlphaSet(line->spriteGroup, 1, 0xFF, alpha, 0, 0xFF);
    }
}

// Show the map until a button is pressed, letting the stick pick a player, then
// restore the board view.
static void MBMapFullMain(void) {
    Vec2f camPos;
    f32 screenPos[2];
    s32 padNo;
    s32 savedBack;
    s16 sel;
    Process *lineFlash;
    GW_PLAYER *player;
    MBMapIcon *entry;
    MBSprSet *iconGrp;
    MBSprSet *charGrp;
    MBHelpWin *help0, *help1;
    f32 savedZoom;
    s16 x, y;
    s16 dir;
    s32 i, j;
    void *data;

    padNo = (s32)HuPrcCurrentGet()->user_data; //this is correct, usage is strange here
    savedBack = mbBackNo;
    sel = 0;

    for (i = 0; i < 4; i++) {
        if (MBPlayerComCheck(i) != 0) {
            continue;
        }
        if (GwPlayer[i].pad == padNo) {
            sel = i;
            break;
        }
    }

    mbMapFullSelPlayer = sel;
    savedZoom = MBCameraZoomGet();
    MBCameraPos2DGet(&camPos);
    WipeCreateOut(0, 8);
    HuPrcSleep(8);
    MBMasuSprDispOff();
    MBStatusHideAll();
    MBDiceBlockDispOff(padNo);
    HuPrcVSleep();
    HmfPauseF = 1;
    mbMapFullStat &= ~1;
    MBDiceNumberKill(GwSystem.current_player_index);
    MBDiceBlockDispOff(GwSystem.current_player_index);
    MBMasuBmpChange(1);
    MBBackKill();
    MBBackLoad(mbMapFullBackNo);
    iconGrp = MBSprSetCreate(0x20, 0);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        MBCamera3Dto2D(&MBMasuGet(MBMasuLinkMasuIdGet(player->clink, player->cidx))->coords, screenPos);
        mbMapFullPlayerX[i] = screenPos[0];
        mbMapFullPlayerY[i] = screenPos[1];
    }

    
    for (i = 0, j = 0; j < ARRAY_COUNT(mbMapFullIconTbl); i++, j++) {
        entry = &mbMapFullIconTbl[j];
        if (entry->type >= 0) {
            data = DataRead(D_801007A0_shared_board[entry->type]);
            iconGrp->model[i] = HuSprResRead(data);
            HuSprResSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
            HuSprAttrSet(iconGrp->spriteGroup, i, 0x01001000);
            if (entry->obj != NULL) {
                MBCamera3Dto2D(&entry->obj->coords, screenPos);
            } else {
                MBCamera3Dto2D(&entry->pos, screenPos);
            }
            
            x = (s32)screenPos[0] + entry->ofsX;
            y   = (s32)screenPos[1] + entry->ofsY;
            HuSprPosSet(iconGrp->spriteGroup, i, x, y);
            HuSprPriSet(iconGrp->spriteGroup, i, ~y);
            DataClose(data);
            if (entry->type == 0xB) {
                i++;
                data = DataRead(0x1301D3);
                iconGrp->model[i] = HuSprResRead(data);
                HuSprResSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
                HuSprAttrSet(iconGrp->spriteGroup, i, 0x01001808);
                HuSprPosSet(iconGrp->spriteGroup, i, x, y - 1);
                HuSprPriSet(iconGrp->spriteGroup, i, 0xFFFF);
                DataClose(data);
                entry->process = MBMapFullStarGlowCreate(iconGrp->spriteGroup, i);
            }
        }
    }

    MBMapFullLineCreate();
    lineFlash = omAddPrcObj(MBMapFullLineFlash, 0x1005, 0, 0);
    charGrp = MBSprSetCreate(8, 0);

    for (i = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        data = DataRead(D_80100804_shared_board[player->chr]);
        charGrp->model[i] = HuSprResRead(data);
        HuSprResSet(charGrp->spriteGroup, i, charGrp->model[i], 0);
        HuSprPriSet(charGrp->spriteGroup, i, 1);
        HuSprAttrSet(charGrp->spriteGroup, i, 0x01001000);
        HuSprPosSet(charGrp->spriteGroup, i,
                            mbMapFullLineXTbl[i] - 0x1E,
                            mbMapFullLineYTbl[i]);
        DataClose(data);

        data = DataRead(D_80100824_shared_board[player->chr]);
        charGrp->model[i+4] = HuSprResRead(data);
        HuSprResSet(charGrp->spriteGroup, i + 4, charGrp->model[i + 4], 0);
        HuSprPriSet(charGrp->spriteGroup, i + 4, 1);
        HuSprAttrSet(charGrp->spriteGroup, i + 4, 0x01001000);
        HuSprPosSet(charGrp->spriteGroup, i + 4,
                            mbMapFullLineXTbl[i] + 8,
                            mbMapFullLineYTbl[i]);
        DataClose(data);
    }

    HuAudSeqVolSet(0x60);
    WipeCreateIn(0, 8);
    HuPrcSleep(7);
    help0 = MBHelpWinCreate(0, 0xC0, 0);
    help1 = MBHelpWinCreate(4, 0xCE, 0);

    do {
        u16 pad;
        HuPrcVSleep();
        pad = ContBtnDown[padNo];
        dir = -((pad & 0x800) == 0);
        if (pad & 0x400) {
            dir = 1;
        }
        if (ContBtnDown[padNo] & 0x200) {
            dir = 2;
        }
        if (ContBtnDown[padNo] & 0x100) {
            dir = 3;
        }
        if (dir != -1) {
            sel += D_801007D4_shared_board[sel][dir];
        }
        mbMapFullSelPlayer = sel;
    } while (!(HuPadBtnDown[padNo] & 0xE010));

    WipeCreateOut(0, 8);
    HuPrcSleep(8);
    HmfPauseF = 0;
    MBBackKill();
    MBBackLoad(savedBack);
    MBCameraZoomSet(savedZoom);
    MBCameraPos2DSet(&camPos);
    HuPrcVSleep();
    mbMapFullStat |= 1;
    MBDiceNumberDisp(GwSystem.current_player_index);
    MBDiceBlockDispOn(GwSystem.current_player_index);
    MBHelpWinKill(help0);
    MBHelpWinKill(help1);
    omDelPrcObj(lineFlash);
    MBSprSetKill(charGrp);
    MBSprSetKill(iconGrp);
    MBMapFullLineKill();
    MBMapFullStarGlowKill();
    MBMasuSprDispOn();
    MBDiceBlockDispOn(padNo);
    MBStatusShowAll();
    MBMasuBmpChange(0);
    HuAudSeqVolSet(0x7F);
    WipeCreateIn(0, 8);
    HuPrcSleep(8);
    omDelPrcObj(NULL);
}

// Open the map for the given controller and wait until it is closed.
void MBMapFullExec(s32 playerPadNo) {
    Process* parent;
    Process* proc;

    HuWinPauseF = 1;
    omAllPause();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBMapFullMain, 0x1005, 0, 0);
    proc->user_data = (void*)playerPadNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    omAllResume();
    HuWinPauseF = 0;
}
