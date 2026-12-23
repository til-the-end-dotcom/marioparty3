#include "common.h"
#include "FA250.h"
#include "106A50.h"
#include "F5B90.h"
#include "10C230.h"
#include "106640.h"
#include "105D50.h"
#include "ECA50.h"
#include "EE660.h"

// Scrolling around the board with the camera ("view map").

extern omObjData* D_801056C0_shared_board;
extern UnkBoard8* D_801056C4_shared_board;
extern Object* D_801056D8_shared_board[];
extern f32 D_801056E8_shared_board;

// start of 113750 .data section
f32 D_80101E90_shared_board[] = {
    0.9f, 0.9f, 1.2f, 1.1f, 1.1f, 1.5f, 0.9f, 1.2f,
};

s16 D_80101EB0_shared_board[MB_MAX_PLAYERS][2] = {
    { 34, 128 },
    { 286, 128 },
    { 160, 24 },
    { 160, 216 }
};

s16 D_80101EC0_shared_board[MB_MAX_PLAYERS][2] = {
    {0x0092, 0x0080},
    {0x00AE, 0x0080},
    {0x00A0, 0x006C},
    {0x00A0, 0x0084}
};

s16 D_80101ED0_shared_board[MB_MAX_PLAYERS][2] = {
    { -16, 0 },
    { 16, 0 },
    { 0, -12 },
    { 0, 12 }
};

f32 D_80101EE0_shared_board[MB_MAX_PLAYERS] = {
    90.0f, -90.0f, 0.0f, 180.0f
};

s32 D_80101EF0_shared_board[] = {
    0x001300B3,
    0x001300B4,
    0x001300B5,
    0x001300B6,
    0x001300B7,
    0x001300B8,
    0x001300B9,
    0x001300BA
};

s32 D_80101F10_shared_board[] = {
    0x001300C7,
    0x001300C8,
    0x001300C9,
    0x001300CA,
    0x001300CB,
    0x001300CC,
    0x001300CD,
    0x001300CE
};

extern s16 D_801056C8_shared_board[][2];
extern Vec2f D_801056EC_shared_board;

// Slide the four arrows out to their places near the screen edges.
static void sMBMapScrollArrowMain(omObjData* obj) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_801056C8_shared_board[i][0] += D_80101ED0_shared_board[i][0];
        D_801056C8_shared_board[i][1] += D_80101ED0_shared_board[i][1];

        if (D_80101ED0_shared_board[i][0] < 0) {
            if (D_801056C8_shared_board[i][0] < D_80101EB0_shared_board[i][0]) {
                D_801056C8_shared_board[i][0] = D_80101EB0_shared_board[i][0];
            }
        }

        if (D_80101ED0_shared_board[i][0] > 0) {
            if (D_801056C8_shared_board[i][0] > D_80101EB0_shared_board[i][0]) {
                D_801056C8_shared_board[i][0] = D_80101EB0_shared_board[i][0];
            }
        }

        if (D_80101ED0_shared_board[i][1] < 0) {
            if (D_801056C8_shared_board[i][1] < D_80101EB0_shared_board[i][1]) {
                D_801056C8_shared_board[i][1] = D_80101EB0_shared_board[i][1];
            }
        }

        if (D_80101ED0_shared_board[i][1] > 0) {
            if (D_801056C8_shared_board[i][1] > D_80101EB0_shared_board[i][1]) {
                D_801056C8_shared_board[i][1] = D_80101EB0_shared_board[i][1];
            }
        }
        HuSprPosSet(D_801056C4_shared_board->spriteGroup, i, D_801056C8_shared_board[i][0], D_801056C8_shared_board[i][1]);
    }
}

static UnkBoard8* sMBMapScrollArrowCreate(void) {
    UnkBoard8* arrows;
    s32 i;
    void* data;

    arrows = MBSprSetCreate(5, 0);
    D_801056C4_shared_board = arrows;
    data = DataRead(0x1301D4);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        arrows->model[i] = HuSprResRead(data);
        HuSprResSet(arrows->spriteGroup, i, arrows->model[i], 0);
        HuSprPriSet(arrows->spriteGroup, i, 0U);
        HuSprAttrSet(arrows->spriteGroup, i, 0x8000);
        HuSprPosSet(arrows->spriteGroup, i, D_80101EC0_shared_board[i][0], D_80101EC0_shared_board[i][1]);
        D_801056C8_shared_board[i][0] = D_80101EC0_shared_board[i][0];
        D_801056C8_shared_board[i][1] = D_80101EC0_shared_board[i][1];
        HuSprZRotSet(arrows->spriteGroup, i, D_80101EE0_shared_board[i]);
    }

    DataClose(data);
    D_801056C0_shared_board = omAddObj(0x1000, 0U, 0U, -1, sMBMapScrollArrowMain);
    omSetStatBit(D_801056C0_shared_board, 0x20);
    return arrows;
}

static void sMBMapScrollArrowKill(UnkBoard8* arrows) {
    omDelObj(D_801056C0_shared_board);
    MBSprSetKill(arrows);
}

// Hide the arrows whose bit is set (directions the camera cannot move).
static void sMBMapScrollArrowDispSet(UnkBoard8* arrows, u16 hideMask) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((hideMask >> i) & 1) {
            HuSprAttrSet(arrows->spriteGroup, i, 0x8000);
        } else {
            HuSprAttrReset(arrows->spriteGroup, i, 0x8000);
        }
    }
}

// Swap each player's model for the one used while viewing the map.
void MBPlayerMapModelSet(void) {
    GW_PLAYER* player;
    s32 i;
    Object* model;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        if (GwPlayer[i].itemTurn != 0) {
            D_801056D8_shared_board[i] = MBModelFileCreate(D_80101F10_shared_board[player->chr], 9, 1.0f, D_80101E90_shared_board[player->chr], NULL);
        } else {
            D_801056D8_shared_board[i] = MBModelFileCreate(D_80101EF0_shared_board[player->chr], 9, 1.0f, D_80101E90_shared_board[player->chr], NULL);
        }

        Hu3DModelScaleSet(D_801056D8_shared_board[i]->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(D_801056D8_shared_board[i]->omObj2->model[0], 0.0f, 0.0f, 0.0f);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        model = player->player_obj;
        player->player_obj = D_801056D8_shared_board[i];
        D_801056D8_shared_board[i] = model;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBPlayerPosFixSet(i, 1);
    }

    
    HuPrcVSleep();

    if (D_801011FC_shared_board != NULL) {
        MBModelDispOff(D_801011FC_shared_board);
    }
    
    for (i = 0; i < MB_MAX_PLAYERS; i++){
        MBModelDispOff(D_801056D8_shared_board[i]);
    }
}

// Swap the normal player models back.
void MBPlayerMapModelReset(void) {
    GW_PLAYER* player;
    Object* model;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        model = player->player_obj;
        player->player_obj = D_801056D8_shared_board[i];
        D_801056D8_shared_board[i] = model;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        if (GwPlayer[i].itemTurn == 0) {
            MBModelDispOn(player->player_obj);
        }
        MBModelKill(D_801056D8_shared_board[i]);
    }
    
    if (D_801011FC_shared_board != NULL) {
        MBModelDispOn(D_801011FC_shared_board);
    }
}

static void sMBMapScrollStart(void) {
    MBPlayerMapModelSet();
}

static void sMBMapScrollEnd(void) {
    MBPlayerMapModelReset();
    MBStatusShowAll();
}

// Move the view with the D-pad/stick until the player leaves, then restore the camera.
static void sMBMapScrollProc(void) {
    Vec2f pos;
    Unk3* help0;
    Unk3* help1;
    UnkBoard8* arrows;
    f32 scrollDiv;
    f32 speed;
    s32 padNo;
    s16 moveTimer;
    s32 restoreF;
    s32 hideMask;

    help1 = NULL;
    padNo = (s32)HuPrcCurrentGet()->user_data;
    restoreF = 0;
    moveTimer = 0;
    
    speed = MBCameraSpeedGet();
    
    if (MBOvlReturnCheck() == 0) {
        restoreF = MBDiceNumberKill(GwSystem.current_player_index);
        MBDiceBlockDispOff(GwSystem.current_player_index);
        if (D_800C9930_main != -1) {
            HuSndMusVolSet(D_800C9930_main, 0x60);
        } else {
            HuAudSeqVolSet(0x60);
        }
    }
    
    sMBMapScrollStart();
    arrows = sMBMapScrollArrowCreate();
    help0 = MBHelpWinCreate(4, 0xA0, 0);
    
    if (mbWalkNum != 0) {
        help1 = MBHelpWinCreate(6, 0x3C, 0);
    }
    MBCameraSpeedSet(4.0f);
    while (1) {
        s16 step = 16;
        HuPrcVSleep();
        MBCameraPos2DGet(&pos);
        hideMask = MBCameraPos2DSet(&pos);
        sMBMapScrollArrowDispSet(arrows, hideMask);
        if (D_800D5546_main[padNo] & 0x200) {
            pos.x -= 16.0f;
            moveTimer = 0xF;
        }
        if (D_800D5546_main[padNo] & 0x100) {
            pos.x += step;
            moveTimer = 0xF;
        }
        if (D_800D5546_main[padNo] & 0x800) {
            pos.y -= step;
            moveTimer = 0xF;
        }
        if (D_800D5546_main[padNo] & 0x400) {
            pos.y += step;
            moveTimer = 0xF;
        }
        MBCameraPos2DSet(&pos);
        if (moveTimer != 0) {
            moveTimer -= 1;
            MBStatusHideAll();
        } else {
            MBStatusShowAll();
        }

        if (GwPlayer[GwSystem.current_player_index].stat & 1) {
            HuWinComKeyReset();
            break;
        }
        if (mbCameraBtnF == 0) {
            break;
        }
        if (D_800C9520_main[padNo] & 0xE010) {
            break;
        }
    }       
    
    MBHelpWinKill(help0);
    if (help1 != NULL) {
        MBHelpWinKill(help1);
    }
    sMBMapScrollArrowKill(arrows);
    WipeCreateOut(0, 4);
    HuPrcSleep(4);
    if ((MBOvlReturnCheck()) == 0) {
        MBBackDecodeStop();
        MBBackDecodeStart();
        MBCameraSpeedSet(-1.0f);
        scrollDiv = MBCameraScrollDivGet();
        MBCameraScrollDivSet(1.0f);
        MBBackDecodeFast();
        MBCameraZoomSet(D_801056E8_shared_board);
        MBCameraPos2DSet(&D_801056EC_shared_board);
        HuPrcVSleep();
        MBCameraScrollDivSet(scrollDiv);
        
        if (restoreF != 0) {
            MBDiceNumberDisp(GwSystem.current_player_index);
        }
        
        MBDiceBlockDispOn(GwSystem.current_player_index);
        sMBMapScrollEnd();
        
        if (D_800C9930_main != -1) {
            HuSndMusVolSet(D_800C9930_main, 0x7F);
        } else {
            HuAudSeqVolSet(0x7F);
        }
        
        WipeCreateIn(0, 4);
        HuPrcSleep(4);
    } else {
        sMBMapScrollEnd();
    }
    MBCameraSpeedSet(speed);
    omDelPrcObj(NULL);
}


// Keep the camera on the current player while zooming out.
static void sMBMapScrollFollowProc(void) {
    while (1) {
        MBCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
        HuPrcVSleep();        
    }
}

// Zoom out, let the player on padNo scroll the board, and wait until they leave.
void MBMapScrollExec(s32 padNo) {
    Process* parent;
    Process* proc;

    D_801056E8_shared_board = MBCameraZoomGet();
    MBCameraPos2DGet(&D_801056EC_shared_board);
    D_800CB99C_main = 1;
    omAllPause();
    MBBackDecodeSlow();
    proc = omAddPrcObj(sMBMapScrollFollowProc, 0x1005, 0, 0);
    omPrcSetStatBit(proc, 0x20);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.0f));
    HuPrcChildWait();
    omDelPrcObj(proc);
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(sMBMapScrollProc, 0x1005, 0, 0);
    proc->user_data = (void*)padNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    omAllResume();
    D_800CB99C_main = 0;
    MBBackDecodeFast();
}
