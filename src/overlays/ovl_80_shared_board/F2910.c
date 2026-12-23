// The minigame roulette shown at the end of a turn and for duel, item and battle games:
// a list of minigame names with a highlight that runs down it and slows to a stop.

#include "common.h"
#include "F2910.h"
#include "106A50.h"
#include "F5E80.h"
#include "105D50.h"
#include "1006F0.h"
#include "101840.h"
#include "10C230.h"
#include "ECA50.h"

extern u32 nnRetraceCount;
extern u32 mbMgCallCursorFXTime;
typedef struct MgCallRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MgCallRect;

typedef struct MgIdList {
    s8 id[100500];
} MgIdList;

typedef struct MgCallRectTable {
    MgCallRect *rects[6];
} MgCallRectTable; // sizeof 0x18

typedef struct MgIdListTable {
    MgIdList *lists[6];
} MgIdListTable; // sizeof 0x18

typedef struct MgCallTables {
    MgCallRectTable rectTable;
    MgIdListTable idTable;
    MgIdListTable idTable20;
} MgCallTables;

typedef struct MgCallWin {
    /* 0x00 */ s16 obj;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} MgCallWin; // sizeof 0xA

extern Vec mbCameraPos3D;
extern MgCallRectTable const mbMgCallRectTbl;
extern MgIdListTable const mbMgCallIdTbl;
extern MgIdListTable const mbMgCallIdTbl20;
extern MgCallWin mbMgCallWinTbl[5];
extern s8 mbMgCallMgTbl[5]; // generated minigame list
extern s8 mbMgCallType;
extern u8 mbMgCallListNumTbl[];
extern u8 mbMgCallNumTbl[];
extern u8 mbMgCallNumExtTbl[];
extern u8 mbMgCallRecentNumTbl[]; // recent minigames to skip for each type, flag 0x20 clear
extern u8 mbMgCallRecentNumExtTbl[]; // recent minigames to skip for each type, flag 0x20 set
extern u8 D_80100E9B_shared_board[];
extern u8 D_80100E30_shared_board[][3];
extern u8 D_80100DA0_shared_board[];
extern u8 D_80100DC0_shared_board[];
extern u8 D_80100DD4_shared_board[];
extern u8 D_80100DF4_shared_board[];
extern u8 D_80100DE8_shared_board[];
extern u8 D_80100E04_shared_board[];
extern u8 D_80100DB4_shared_board[];
extern u8 D_80100DCC_shared_board[];
extern u8 D_80100DE0_shared_board[];
extern u8 D_80100DFC_shared_board[];
extern u8 D_80100DF0_shared_board[];
extern u8 D_80100E10_shared_board[];

extern MgCallRect mbMgCallColorRect;
extern MgCallRect D_80100E5C_shared_board;

#define PREV_MINIGAME_LIST_LENGTH 10

typedef struct MBMgCallHis {
    s16 unk_00;
    char unk_02[6];
    // recent minigames of each type
    s8 recentMinigames[MINIGAME_TYPE_END][PREV_MINIGAME_LIST_LENGTH];
} MBMgCallHis;

typedef struct Unk800CC3DC {
    char unk_00[4];
    s8 unk_04[8]; // unknown size
} Unk800CC3DC;

extern Unk800CC3DC mbMgCallListSel;
extern MBMgCallHis mbdMgCallHis;
extern omObjData *mbMgCallListObj;
extern s16 mbMgCallListBgSprGrp;
extern s16 mbMgCallListBgSpr;
extern s16 mbMgCallCursorSpr;
extern u8 mbdMgCallHisNo[];
extern u8 mbMgCallRecentNumTbl[];
extern u8 mbMgCallRecentNumExtTbl[];
extern u8 mbMgCallListYTbl[];
extern u8 mbMgCallCursorYTbl[];
extern s8 mbMgCallCursorXTbl[][2];
extern u16 mbMgCallListY;
extern s16 mbMgCallCursorSprGrp;

static void MBMgCallCursorSprCreate(void);


// Tick sound, at most once every 4 frames.
static void MBMgCallCursorFXPlay(void) {
    if (nnRetraceCount >= (mbMgCallCursorFXTime + 4)) {
        HuAudFXPlay(0x104);
        mbMgCallCursorFXTime = nnRetraceCount;
    }
}

// State in work[0]: 0 unfold the list, 4 open it sideways, 1 run the highlight until it
// stops on the chosen entry, 2 remember the result and close, 3 wait.
static void MBMgCallListExec(omObjData *obj) {
    MgCallWin *win = NULL;
    s32 i;
    s16 ofsY;

    switch (obj->work[0]) {
        case 3:
            break;
        case 0:
            if (obj->work[1] == 0) {
                obj->scale.y += 0.1f;
                if (obj->scale.y > 1.0f) {
                    obj->scale.y = 1.0f;
                }
                for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                    ofsY = 0xE0;
                    win = &mbMgCallWinTbl[i];
                    HuWinPosSet(win->obj, (win->x + (win->w / 2)), (win->y + ((win->h / 2) - ofsY)));
                    HuWinScaleSet(win->obj, 0.0f, obj->scale.y);
                }

                ofsY = 0xE0;
                HuSprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, (mbMgCallListY + (mbMgCallListYTbl[mbMgCallType] - ofsY)));

                HuSprScaleSet(mbMgCallListBgSprGrp, 0, sindf(obj->scale.x), obj->scale.y);
                if (obj->scale.y >= 1.0f) {
                    obj->work[0] = 4;
                    obj->work[1] = 5;
                }
            } else {
                obj->work[1] -= 1;
            }
            break;
        case 4:
            if (obj->work[1] != 0) {
                obj->work[1] -= 1;
                break;
            }

            obj->scale.x += 10.0f;
            if (obj->scale.x > 90.0f) {
                obj->scale.x = 90.0f;
            }

            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                ofsY = 0xE0;
                win = &mbMgCallWinTbl[i];
                HuWinPosSet(win->obj, (win->x + (win->w / 2)), (win->y + ((win->h / 2) - ofsY)));
                HuWinScaleSet(win->obj, sindf(obj->scale.x), obj->scale.y);
            }

            ofsY = 0xE0;
            HuSprPosSet(mbMgCallListBgSprGrp, 0, 0xA0,
                                (mbMgCallListY + (mbMgCallListYTbl[mbMgCallType] - ofsY)));

            HuSprScaleSet(mbMgCallListBgSprGrp, 0, sindf(obj->scale.x), obj->scale.y);

            if (obj->scale.x >= 90.0f) {
                MBMgCallCursorFXPlay();
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = MBRand((f32)mbMgCallListNumTbl[mbMgCallType]);
                obj->work[3] = 0;
                MBMgCallCursorSprCreate();
            }
            break;
        case 1:
            obj->scale.z += obj->scale.x;

            if (obj->scale.z >= 1.0f) {
                if ((obj->work[3] != 0) && (obj->scale.x <= 0.08f)) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] = obj->work[1] % mbMgCallListNumTbl[mbMgCallType];
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80U) {
                        obj->work[1] = mbMgCallListNumTbl[mbMgCallType] - 1;
                    }
                }
                MBMgCallCursorFXPlay();
            }

            for (i = 0; i < mbMgCallListNumTbl[mbMgCallType]; i++) {
                win = &mbMgCallWinTbl[i];
                if (i == obj->work[1]) {
                    HuWinBGColSet(win->obj, 0, 0xC8, 0);
                    HuWinBGTPLvlSet(win->obj, 0x100);
                    HuWinPriSet(win->obj, 0x2328);
                } else {
                    HuWinBGColSet(win->obj, 0x40, 0x40, 0x80);
                    HuWinBGTPLvlSet(win->obj, 0);
                    HuWinPriSet(win->obj, 0x2710);
                }
            }

            if ((obj->work[1] == obj->work[2]) || (obj->scale.x < 1.0f)) {
                obj->scale.x -= 0.02;
            }

            if (obj->scale.x <= 0.08f) {
                obj->scale.x = 0.08f;
                if ((obj->work[1] == obj->work[2]) && (obj->work[3] == 0) && ((obj->scale.z + 0.08f) >= 1.0f)) {
                    if ((rand8() & 0xF) || (obj->scale.y == 1.0f) || (obj->work[1] == 0)) {
                        if ((GwSystem.show_minigame_explanations == FALSE) || (GwSystem.current_board_index == 6)) {
                            HuAudFXPlay(0x105);
                        } else {
                            HuAudFXPlay(0x112);
                        }

                        obj->work[0] = 2;
                        obj->work[3] = 0x3C;
                        HuWinNoWaitSet(win->obj);
                        HuWinMesClear(mbMgCallWinTbl[obj->work[1]].obj);
                        HuWinMesSet(mbMgCallWinTbl[obj->work[1]].obj,
                                            mbMgCallMgTbl[obj->work[1]] + FILE_FROM_OVL_ID(boardcall) - 1, -2, 4);
                        HuWinMesColSet(mbMgCallWinTbl[obj->work[1]].obj, 1);
                        HuWinMesPalFirstSet(mbMgCallWinTbl[obj->work[1]].obj, 0xA0, 0xA0, 0xA0);
                        HuWinBGColSet(mbMgCallWinTbl[obj->work[1]].obj, 0xFE, 0xFF, 0xD0);
                        HuWinMesSpeedSet(mbMgCallWinTbl[obj->work[1]].obj, 0);
                    } else {
                        obj->scale.y = 1.0f;
                        obj->work[2]--;
                        if (obj->work[2] >= 128) {
                            obj->work[2] = mbMgCallListNumTbl[mbMgCallType] - 1;
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                mbdMgCallHis.recentMinigames[mbMgCallType][mbMgCallListSel.unk_04[mbMgCallType]] = mbMgCallMgTbl[obj->work[2]];
                mbMgCallListSel.unk_04[mbMgCallType]++;

                if (_CheckFlag(0x20) != 0) {
                    mbMgCallListSel.unk_04[mbMgCallType] = (mbMgCallListSel.unk_04[mbMgCallType] % (s32)mbMgCallRecentNumExtTbl[mbMgCallType]);
                } else {
                    mbMgCallListSel.unk_04[mbMgCallType] = (mbMgCallListSel.unk_04[mbMgCallType] % (s32)mbMgCallRecentNumTbl[mbMgCallType]);
                }
                GWMgNoSet(mbMgCallMgTbl[obj->work[2]]);
                if (GwSystem.current_board_index != 6) {
                    MBTelopMgTypeKill();
                    MBMgCallClose();
                }
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
    }
    if (mbMgCallCursorSprGrp != -1) {

        for (i = 0; !(obj->rot.z < (f32)*mbMgCallCursorXTbl[i]); i++) {}

        HuSprPosSet(mbMgCallCursorSprGrp, 0,
                            (mbMgCallCursorXTbl[i][1] + 50),
                            (mbMgCallCursorYTbl[mbMgCallType] + (obj->work[1] * 20)));
    }
}

// Forget which minigames were played recently.
void MBMgCallHisInit(void) {
    s32 type;
    s32 slot;

    for (type = 0; type < MINIGAME_TYPE_END; type++) {
        for (slot = 0; slot < PREV_MINIGAME_LIST_LENGTH; slot++) {
            mbdMgCallHis.recentMinigames[type][slot] = -1;
        }
        mbdMgCallHisNo[type] = 0;
    }
}

// Forget all minigame roulette windows, sprites and the list object. Run at board setup.
void MBMgCallInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        mbMgCallWinTbl[i].obj = -1;
    }

    mbMgCallListObj = NULL;
    mbMgCallListBgSpr = -1;
    mbMgCallListBgSprGrp = -1;
    mbMgCallCursorSpr = -1;
    mbMgCallCursorSprGrp = -1;
}

// Delete the roulette windows, the list object and the list and cursor sprites. Safe to call when
// some are already gone.
void MBMgCallClose(void) {
    MgCallWin *win;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMgCallWinTbl); i++) {
        win = &mbMgCallWinTbl[i];
        if (win->obj != -1) {
            HuWinKill(win->obj);
            win->obj = -1;
        }
    }

    if (mbMgCallListObj != NULL) {
        omDelObj(mbMgCallListObj);
        mbMgCallListObj = NULL;
    }

    if (mbMgCallListBgSprGrp != -1) {
        HuSprGrpKill(mbMgCallListBgSprGrp);
        mbMgCallListBgSprGrp = -1;
    }

    if (mbMgCallListBgSpr != -1) {
        HuSprKill(mbMgCallListBgSpr);
        mbMgCallListBgSpr = -1;
    }

    if (mbMgCallCursorSprGrp != -1) {
        HuSprGrpKill(mbMgCallCursorSprGrp);
        mbMgCallCursorSprGrp = -1;
    }

    if (mbMgCallCursorSpr != -1) {
        HuSprKill(mbMgCallCursorSpr);
        mbMgCallCursorSpr = -1;
    }
}

// Make the picture behind the minigame list, at the height for this list type, if not made yet.
// Called when the list is created.
static void MBMgCallListBgSprCreate(void) {
    void *data;

    if (mbMgCallListBgSprGrp == -1) {
        mbMgCallListBgSprGrp = HuSprGrpCreate(1, 0);
        data = DataRead(0x130116);
        mbMgCallListBgSpr = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbMgCallListBgSprGrp, 0, mbMgCallListBgSpr, 0);
        HuSprPriSet(mbMgCallListBgSprGrp, 0, 0x4770);
        HuSprAttrSet(mbMgCallListBgSprGrp, 0, 0x1000);
        HuSprPosSet(mbMgCallListBgSprGrp, 0, 0xA0, mbMgCallListYTbl[mbMgCallType] + mbMgCallListY);
    }
}

// Make the list cursor sprite if it does not exist yet. Called from MBMgCallListExec.
static void MBMgCallCursorSprCreate(void) {
    void *data;

    if (mbMgCallCursorSprGrp == -1) {
        mbMgCallCursorSprGrp = HuSprGrpCreate(1, 4);
        data = DataRead(0x130210);
        mbMgCallCursorSpr = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mbMgCallCursorSprGrp, 0, mbMgCallCursorSpr, 0);
        HuSprPriSet(mbMgCallCursorSprGrp, 0, 0x100);
        HuSprAttrSet(mbMgCallCursorSprGrp, 0, 0);
        HuSprPosSet(mbMgCallCursorSprGrp, 0, 0x32, mbMgCallCursorYTbl[mbMgCallType]);
    }
}

// TODO: this function is a confusing mess. BUG_FIX macros should work to make it act correctly?
// Build the list: pick different minigames of the wanted type, skipping recent ones,
// and write their names (hidden names for ones not unlocked yet).
void MBMgCallListCreate(s32 typeNo) {
    MgCallTables tables;
    MgCallWin *win;
    omObjData *obj;
    s32 type;
    s32 minigame;
    s32 recentNum;
    s32 i;
    s32 j;
    s32 k;

    tables.rectTable = mbMgCallRectTbl;
    tables.idTable = mbMgCallIdTbl;
    tables.idTable20 = mbMgCallIdTbl20;

    switch (typeNo) {
        case -1:
            type = MBStatusMgTypeGet();
            if (type == -1) {
                type = 3;
            }
            break;
        case 0:
        default:
            type = 3;
            break;
        case 1:
            type = 4;
            break;
        case 2:
            type = 5;
            break;
    }

    mbMgCallType = type;

    for (i = 0; i < mbMgCallListNumTbl[type]; i++) {
        win = &mbMgCallWinTbl[i];

#ifdef BUG_FIX
        // new way to get xy and width/height. Original code crashes for some reason but this logic
        // works out the same
        win->x = mbMgCallRectTbl.rects[type]->x;
        win->y = mbMgCallRectTbl.rects[type]->y + (i * 20);
        win->w = mbMgCallRectTbl.rects[type]->w;
        win->h = mbMgCallRectTbl.rects[type]->h;
#else
        win->x = tables.rectTable.rects[type][i].x;
        win->y = tables.rectTable.rects[type][i].y;
        win->w = tables.rectTable.rects[type][i].w;
        win->h = tables.rectTable.rects[type][i].h;
#endif

        win->obj = HuWinCreate(
            (win->x + (win->w / 2)),
            (win->y + (win->h / 2)),
            win->w,
            win->h,
            0, 4);
        HuWinPriSet(win->obj, 0x2328);
        HuWinStub(win->obj);
        HuWinCenterPointSet(win->obj, win->w / 2, win->h / 2);
        HuWinBGTPLvlSet(win->obj, 0);

        while (1) {
#ifdef BUG_FIX
            if (_CheckFlag(0x20)) {
                mbMgCallMgTbl[i] = ((u8 *)mbMgCallIdTbl20.lists[type])[MBRand(mbMgCallNumExtTbl[type])];
            } else {
                mbMgCallMgTbl[i] = ((u8 *)mbMgCallIdTbl.lists[type])[MBRand(mbMgCallNumTbl[type])];
            }
#else
            if (_CheckFlag(0x20)) {
                mbMgCallMgTbl[i] = tables.idTable20.lists[type]->id[MBRand(mbMgCallNumExtTbl[type])];
            } else {
                mbMgCallMgTbl[i] = tables.idTable.lists[type]->id[MBRand(mbMgCallNumTbl[type])];
            }
#endif

            for (j = 0; j < i; j++) {
                if (j == i) {
                    continue;
                }
                if (mbMgCallMgTbl[j] == mbMgCallMgTbl[i]) {
                    break;
                }
            }

            if (j != i) {
                continue;
            }

            recentNum = _CheckFlag(0x20) ? mbMgCallRecentNumExtTbl[type] : mbMgCallRecentNumTbl[type];
            for (k = 0; k < recentNum; k++) {
                if (mbMgCallMgTbl[i] == mbdMgCallHis.recentMinigames[type][k]) {
                    break;
                }
            }

            if (k != recentNum) {
                continue;
            }

            if (BoardGetTurnTier(CUR_TURN) == TURN_TIER_EARLY_GAME) {
                minigame = mbMgCallMgTbl[i];
                if (minigame == puddle_paddle) {
                    continue;
                }

                if (minigame == ((minigame >= etch_n_catch) ? parasol_plummet : river_raiders)) {
                    continue;
                }
            }
            break;
        }

        HuWinNoWaitSet(win->obj);

        if (GWMgUnlockCheck(mbMgCallMgTbl[i] - 1) != FALSE) {
            HuWinMesSet(win->obj, mbMgCallMgTbl[i] + FILE_FROM_OVL_ID(boardcall) - 1, -2, 4);
        } else {
            HuWinMesSet(win->obj, 0x4748, -2, 4);
        }

        HuWinMesColSet(win->obj, D_80100E9B_shared_board[mbMgCallMgTbl[i]]);
        HuWinMesSpeedSet(win->obj, 0);
    }

    obj = omAddObj(-0x8000, 0, 0, -1, MBMgCallListExec);
    mbMgCallListObj = obj;
    obj->work[0] = 3;
    obj->work[1] = 5;
    obj->trans.y = 0.0f;
    obj->scale.x = 10.0f;
    obj->scale.y = 0.0f;
    obj->rot.z = 0.0f;
    MBMgCallListBgSprCreate();

    HuSprColorSet(mbMgCallListBgSprGrp, 0,
                        D_80100E30_shared_board[mbMgCallType][0],
                        D_80100E30_shared_board[mbMgCallType][1],
                        D_80100E30_shared_board[mbMgCallType][2]);
}

// Start the list opening.
void MBMgCallListStart(void) {
    mbMgCallListObj->work[0] = 0;
}

// Fisher–Yates shuffle via selection with removal
// Write the numbers 0..count in random order.
void MBArrayShuffle(u8 *output, s32 count) {
    s8 pool[256];
    s32 i;
    s32 j;
    s32 randIndex;

    for (i = 0; i <= count; i++) {
        pool[i] = i;
    }

    for (i = 0; i <= count; i++) {
        randIndex = MBRand((f32)(count - i + 1));
        output[i] = pool[randIndex];

        /* Remove picked element by shifting the rest down */
        for (j = randIndex; j < count; j++) {
            pool[j] = pool[j + 1];
        }
    }
}

// Decide each player's final panel color: green ones are turned into blue or red,
// with odds that depend on how the others are split.
static void MBMgCallColorGet(u8 *outSpaceTypes) {
    s32 redAssignmentFlags[MB_MAX_PLAYERS];
    u8 shuffledOrder[MB_MAX_PLAYERS];
    s32 greenCount;
    s32 blueCount;
    s32 i;
    s32 greenIndex;
    s32 randPercent;

    /* Zero out redAssignmentFlags array */
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        redAssignmentFlags[i] = 0;
    }

    /* Count how many players are BLUE and HAPPENING */
    greenCount = 0;
    blueCount = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (MBStatusColorGet(i) == SPACE_BLUE) {
            blueCount++;
        } else if (MBStatusColorGet(i) != SPACE_RED) {
            greenCount += MBStatusColorGet(i) == SPACE_GREEN;
        }
    }

    randPercent = MBRand(100.0f);

    /* Decide which green slots become SPACE_RED */
    switch (greenCount) {
        case 1:
            switch (blueCount) {
                case 3:
                    if (randPercent < 30) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 2:
                    if (randPercent < 50) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 1:
                    if (randPercent < 50) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
            }
            break;

        case 2:
            switch (blueCount) {
                case 2:
                    if (randPercent < 15) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 1:
                    if (randPercent < 25) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 75) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 85) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
            }
            break;

        case 3:
            switch (blueCount) {
                case 1:
                    if (randPercent < 7) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 22) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 78) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 93) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
            }
            break;

        case 4:
            if (randPercent < 35) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
                redAssignmentFlags[0] = 1;
            } else if (randPercent < 42) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
            } else if (randPercent < 57) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
            } else if (randPercent < 65) {
                redAssignmentFlags[3] = 1;
            }
            break;
    }

    /* Shuffle Happening player indices */
    MBArrayShuffle(shuffledOrder, greenCount - 1);

    greenIndex = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (MBStatusColorGet(i)) {
            case SPACE_RED:
                outSpaceTypes[i] = SPACE_RED;
                break;
            case SPACE_BLUE:
                outSpaceTypes[i] = SPACE_BLUE;
                break;
            case SPACE_GREEN:
                if (redAssignmentFlags[shuffledOrder[greenIndex++]] == FALSE) {
                    outSpaceTypes[i] = SPACE_BLUE;
                } else {
                    outSpaceTypes[i] = SPACE_RED;
                }
                break;
        }
    }
}

MgCallRectTable const mbMgCallRectTbl = {
    { &D_80100E5C_shared_board,
      &mbMgCallColorRect,
      &mbMgCallColorRect,
      &mbMgCallColorRect,
      &mbMgCallColorRect,
      &D_80100E5C_shared_board }
};

MgIdListTable const mbMgCallIdTbl = {
    { (MgIdList *)D_80100DA0_shared_board,
      (MgIdList *)D_80100DC0_shared_board,
      (MgIdList *)D_80100DD4_shared_board,
      (MgIdList *)D_80100DF4_shared_board,
      (MgIdList *)D_80100DE8_shared_board,
      (MgIdList *)D_80100E04_shared_board }
};

MgIdListTable const mbMgCallIdTbl20 = {
    { (MgIdList *)D_80100DB4_shared_board,
      (MgIdList *)D_80100DCC_shared_board,
      (MgIdList *)D_80100DE0_shared_board,
      (MgIdList *)D_80100DFC_shared_board,
      (MgIdList *)D_80100DF0_shared_board,
      (MgIdList *)D_80100E10_shared_board }
};

// The whole end-of-turn sequence: colors, roulette and the VS screen.
static void MBMgCallExec(void) {
    u8 greenF[MB_MAX_PLAYERS];
    u8 spaceTypes[MB_MAX_PLAYERS];
    u32 motionList[2];
    s32 playedF;
    Object *guide;
    Process *proc;
    s32 anyGreenF;
    s32 counter;
    u32 guideState;
    u32 *state;
    s32 j, k;

    proc = HuPrcCurrentGet();
    motionList[0] = 1;
    motionList[1] = (0x000A << 16) | 0x007C;
    guideState = 0;
    counter = 0;
    playedF = 0;
    do {
        guide = MBModelCreate(0x3B, motionList);
        MBModelTempAllocFree(guide);
        HuVecCopy3F(&guide->coords, &mbCameraPos3D);
    } while (0);
    HuVecCopyXYZ(&guide->scale, 1.2f, 1.2f, 1.2f);
    guide->velocity.x = 120.0f;
    MBMotionSet(guide, 0, 0);
    HuPrcVSleep();
    Hu3DMotionAttrChange(guide->omObj1->model[0], 2, 1);
    state = proc->user_data;

    for (;;) {
        switch (guideState) {
            case 0:
                break;
            case 1:
                if ((playedF == 0) && (guide->velocity.x < 100.0f)) {
                    playedF = 1;
                    HuAudFXPlay(0x156);
                }
                if ((guide->velocity.x > 30.0f)) {
                    guide->velocity.x -= 10.0f;
                } else {
                    guideState = 2;
                    counter = 0;
                    Hu3DMotionAttrChange(guide->omObj1->model[0], 1, 0);
                }
                break;
            case 2:
                if (counter++ >= 0xA) {
                    counter = 5;
                    guideState = 3;
                }
                break;
            case 3:
                if (counter != 0) {
                    guide->velocity.x += (f32)counter;
                    counter -= 1;
                    break;
                }

                guideState = 4;
                break;

            case 4:
                if (counter++ >= 0xF) {
                    MBModelDispOff(guide);
                }
                break;
        }

        switch (*state) {
            case 0:
                MBStatusDispMoveSet(4);
                *state = 0xAU;
                break;
            case 10:
                if (MBStatusMoveCheck() == 0) {
                    *state = 0xBU;
                }
                break;
            case 11:
                for (anyGreenF = 0, j = 0; j < MB_MAX_PLAYERS; j++) {
                    if (MBStatusColorGet(j) == SPACE_HAPPENING) {
                        anyGreenF = 1;
                        greenF[j] = 1;
                    } else {
                        greenF[j] = 0;
                    }
                }

                if (anyGreenF) {
                    *state = 0xC;
                } else {
                    *state = 1;
                    guideState = 1;
                }
                break;
            case 12:
                MBMgCallColorGet(spaceTypes);
                HuAudFXPlay(0x13F);
                for (j = 0; j < 24; j++) {
                    for (k = 0; k < MB_MAX_PLAYERS; k++) {
                        s16 changeF = greenF[k] != 0; // TODO: regalloc hack
                        if (changeF) {
                            MBStatusColorSet(k, j + 5);
                        }
                    }
                    HuPrcVSleep();
                }

                for (j = 0; j < MB_MAX_PLAYERS; j++) {
                    if (MBStatusColorGet(j) != spaceTypes[j]) {
                        MBStatusColorSet(j, spaceTypes[j]);
                    }
                }

                *state = 1;
                guideState = 1;
                break;
            case 1:
                if (MBStatusMoveCheck() == 0) {
                    HuPrcSleep(1);
                    MBTelopMgTypeCreate(0, 0x25);
                    HuPrcSleep(5);
                    *state += 1;
                }
                break;
            case 2:
                MBStatusDispMoveSet(2);
                MBVsSprCreate();
                *state = *state + 1;
                break;
            case 3:
                if (MBStatusMoveCheck() == 0) {
                    for (j = 0; j < MB_MAX_PLAYERS; j++) {
                        if (!(GwPlayer[j].stat & PLAYER_IS_CPU)) {
                            break;
                        }
                    }

                    if (j != MB_MAX_PLAYERS) {
                        for (j = 0; j < MB_MAX_PLAYERS; j++) {
                            if ((HuPadBtnDown[GwPlayer[j].pad] & A_BUTTON) && !(GwPlayer[j].stat & PLAYER_IS_CPU)) {
                                break;
                            }
                        }
                        if (j == MB_MAX_PLAYERS) {
                            break;
                        }
                    }
                    if (MBStatusMgTypeGet() != -1) {
                        MBMgCallListStart();
                        MBStatusDispMoveSet(5);
                    } else {
                        GWMgNoSet(-1);
                    }
                    *state += 1;
                    break;
                }
                break;
            case 4:
                if ((MBStatusMgTypeGet() == -1) || (MBTelopMgTypeStatGet() == 0)) {
                    MBVsSprKill();
                    MBModelKill(guide);
                    omDelPrcObj(NULL);
                }
                break;
        }

        HuPrcVSleep();
    }
}

typedef struct MgCallData {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 curPlayerNo;
    /* 0x08 */ char unk_08[0x08];
} MgCallData;

// TODO: this and MBMgCallBattleCreate might potentially use different structs that happen to be the
// same size. unsure
Process *MBMgCallCreate(void) {
    Process *proc;
    MgCallData *data;

    proc = omAddPrcObj(&MBMgCallExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallData));
    proc->user_data = data;
    data->state = 0;
    return proc;
}

// Battle minigame sequence: show the type banner and VS picture, wait for a human to press A (no
// wait if all are CPUs), then close the list and end.
static void MBMgCallBattleExec(void) {
    MgCallData *data;
    s32 i;

    data = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (data->state) {
            case 0:
                MBStatusDispMoveSet(4);
                HuPrcSleep(0x14);
                data->state++;
                break;
            case 1:
                if (MBStatusMoveCheck() == 0) {
                    HuPrcSleep(1);
                    MBTelopMgTypeCreate(data->curPlayerNo, 7);
                    HuPrcSleep(5);
                    data->state++;
                }
                /* fallthrough */
            case 2:
                MBStatusDispMoveSet(2);
                MBVsSprCreate();
                data->state++;
                break;
            case 3:
                if (MBStatusMoveCheck() == 0) {
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if (!(GwPlayer[i].stat & PLAYER_IS_CPU)) {
                            break;
                        }
                    }
                    if (i == MB_MAX_PLAYERS) {
                        MBMgCallListStart();
                        MBStatusDispMoveSet(5);
                        data->state++;
                        break;
                    } else {
                        for (i = 0; i < MB_MAX_PLAYERS; i++) {
                            if (!(HuPadBtnDown[GwPlayer[i].pad] & A_BUTTON) || (GwPlayer[i].stat & PLAYER_IS_CPU)) {
                                continue;
                            } else {
                                break;
                            }
                        }
                        if (i != MB_MAX_PLAYERS) {
                            MBMgCallListStart();
                            MBStatusDispMoveSet(5);
                            data->state++;
                            break;
                        }
                    }
                }
                break;
            case 4:
                if (mbMgCallListBgSprGrp == -1) {
                    MBVsSprKill();
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Start the battle minigame sequence as a new process. Called from MBMain.
Process *MBMgCallBattleCreate(void) {
    Process *proc;
    MgCallData *data;

    proc = omAddPrcObj(&MBMgCallBattleExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallData));
    proc->user_data = data;
    data->state = 0;
    data->curPlayerNo = 2;
    return proc;
}

// Roulette for an item minigame.
static void sMBMgCallItemExec(void) {
    u32 motionList[2];
    Object *toad;
    Process *proc;
    s32 counter;
    u32 toadState;
    MgCallData *data;

    proc = HuPrcCurrentGet();
    motionList[0] = 1;
    motionList[1] = (0x000A << 16) | 0x001B;
    toadState = 1;
    counter = 0;

    toad = MBModelCreate(9, motionList);
    MBModelTempAllocFree(toad);
    HuVecCopy3F(&toad->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);

    toad->velocity.x = 120.0f;
    MBMotionSet(toad, 0, 0);
    HuPrcVSleep();
    Hu3DMotionAttrChange(toad->omObj1->model[0], 2, 1);
    data = proc->user_data;
    HuAudFXPlay(0x156);

    for (;;) {
        switch (toadState) {
            case 0:
                break;
            case 1:
                if ((toad->velocity.x > 30.0f)) {
                    toad->velocity.x -= 10.0f;
                } else {
                    toadState = 2;
                    counter = 0;
                    Hu3DMotionAttrChange(toad->omObj1->model[0], 1, 0);
                }
                break;
            case 2:
                if (counter++ >= 0xA) {
                    counter = 5;
                    toadState = 3;
                }
                break;
            case 3:
                if (counter != 0) {
                    toad->velocity.x += (f32)counter;
                    counter -= 1;
                    break;
                }

                toadState = 4;
                break;

            case 4:
                if (counter++ >= 0xF) {
                    MBModelDispOff(toad);
                }
                break;
        }

        switch (data->state) {
            case 0:
                MBStatusDispMoveSet(data->curPlayerNo + 6);
                MBTelopMgTypeCreate(1, 0x1F);
                data->state++;
                break;
            case 1:
                if ((MBStatusMoveCheck() == 0) &&
                    (((HuPadBtnDown[GwPlayer[data->curPlayerNo].pad] & 0x8000) && !(GwPlayer[data->curPlayerNo].stat & 1)) || (GwPlayer[data->curPlayerNo].stat & 1))) {
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                    data->state++;
                    break;
                }
                break;
            case 2:
                if (mbMgCallListBgSprGrp == -1) {
                    MBModelKill(toad);
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Start the item minigame roulette for the current player. Called from MBMain.
Process *MBMgCallItemCreate(void) {
    Process *proc;
    MgCallData *data;

    proc = omAddPrcObj(sMBMgCallItemExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallData));
    proc->user_data = data;
    data->state = 0;
    data->curPlayerNo = GwSystem.current_player_index;
    return proc;
}

typedef struct MgCallDuelData {
    s32 state;
    s32 curPlayerNo;
    s32 rivalNo;
    char unk_0C[4];
} MgCallDuelData;

// Roulette for a duel between two players.
static void sMBMgCallDuelExec(void) {
    MgCallDuelData *data;

    data = HuPrcCurrentGet()->user_data;
    while (1) {
        switch (data->state) {
            case 0:
                MBTelopMgTypeCreate(3, 7);
                MBStatusVsPlayerSet(data->curPlayerNo, data->rivalNo);
                MBStatusDispMoveSet(0x1B);
                MBVsSprCreate();
                data->state++;
                break;
            case 1:
                if ((MBStatusMoveCheck() == 0) &&
                    (((GwPlayer[data->curPlayerNo].stat & PLAYER_IS_CPU) && (GwPlayer[data->rivalNo].stat & PLAYER_IS_CPU)) || ((HuPadBtnDown[GwPlayer[data->curPlayerNo].pad] & A_BUTTON) && !(GwPlayer[data->curPlayerNo].stat & PLAYER_IS_CPU)) || ((HuPadBtnDown[GwPlayer[data->rivalNo].pad] & A_BUTTON) && !(GwPlayer[data->rivalNo].stat & PLAYER_IS_CPU)))) {
                    MBMgCallListStart();
                    MBStatusDispMoveSet(5);
                    data->state++;
                    break;
                }
                break;
            case 2:
                if (mbMgCallListBgSprGrp == -1) {
                    MBVsSprKill();
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Start the duel roulette between playerNo and rivalNo. Called from MBKettouExec.
Process *MBMgCallDuelCreate(s32 playerNo, s32 rivalNo) {
    Process *proc;
    MgCallDuelData *data;

    proc = omAddPrcObj(sMBMgCallDuelExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallDuelData));
    proc->user_data = data;
    data->state = 0;
    data->curPlayerNo = playerNo;
    data->rivalNo = rivalNo;
    return proc;
}

// Tutorial version of the panel colors: if any panel shows the Happening color, run those panels
// through colors for 24 frames, then set the final ones.
static void MBMgCallTutorialExec(void) {
    u8 happeningPlayers[MB_MAX_PLAYERS];
    u8 spaceTypes[MB_MAX_PLAYERS];
    s32 i;
    s32 j;
    s32 *state;

    state = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (*state) {
            case 10:
                if (MBStatusMoveCheck() == 0) {
                    *state = 0xB;
                }
                break;
            case 11:
                for (j = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (MBStatusColorGet(i) == SPACE_HAPPENING) {
                        j = 1;
                        happeningPlayers[i] = 1;
                    } else {
                        happeningPlayers[i] = 0;
                    }
                }
                if (j == 0) {
                    *state = 1;
                } else {
                    *state = 0xC;
                }
                break;
            case 12:
                MBMgCallColorGet(spaceTypes);
                HuAudFXPlay(0x13F);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < MB_MAX_PLAYERS; j++) {
                        if (happeningPlayers[j] != 0) {
                            MBStatusColorSet(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (MBStatusColorGet(i) != spaceTypes[i]) {
                        MBStatusColorSet(i, spaceTypes[i]);
                    }
                }
                *state = 1;
                break;
            case 1:
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Start MBMgCallTutorialExec as a new process. Called from the w10 tutorial.
Process *MBMgCallTutorialCreate(void) {
    Process *proc;
    MgCallDuelData *data;

    proc = omAddPrcObj(MBMgCallTutorialExec, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(MgCallDuelData));
    proc->user_data = data;
    data->state = 0xA;
    return proc;
}
