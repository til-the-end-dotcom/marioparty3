// Game start-up: starts the engine systems and main processes, then the first overlay.
// Start with GameBootProc.

#include "common.h"
#include "common_structs.h"
#include "gameman.h"
#include "malloc.h"
#include "pad.h"
#include "process.h"
#include "game/object.h"
#include "game/util.h"

extern HuAudSettings HuAudConfig;
extern void *HuGameThreadMesgQ;
extern u8 GWComForceF[];
extern f32 CZoomM[];
extern u16 HuGfxBufNum;
extern s32 dmaPiHandle;
extern Process *D_800D0448_main;
extern u8 SLCommonBuf;
extern Process *D_800D170C_main;
extern u8 omVideoModeReq;
extern s16 HuBootPadNo;
extern u16 HuGfxVtxBufNum;
extern Vec CenterM[];
extern u16 HuGfxMtxBufNum;
extern Vec CRotM[];
extern u16 D_800A190C_main;
extern u16 D_800A190E_main;

// Boot process: sets the default cameras, starts the engine systems and main processes,
// enters the first overlay and configures sound.
void GameBootProc(void) {
    s32 i;

    HuPrcVSleep();
    SaveEncodedSizesCalc();

    CRot.x = 325.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;

    CZoom = 2250.0f;

    Center.x =
        Center.y =
            Center.z = CRot.y;

    for (i = 0; i < 4; i++) {
        CRotM[i].x = 325.0f;
        CRotM[i].y =
            CRotM[i].z = 0.0f;

        CZoomM[i] = 2250.0f;

        CenterM[i].x =
            CenterM[i].y =
                CenterM[i].z = 0.0f;
    }

    omVideoModeReq = 3;
    HuGfxVtxBufNum = 0x1000;
    HuGfxBufNum = 0x2004;
    HuGfxMtxBufNum = 0x180;
    WipeInit();
    Hu3DInit(&HuMemMemoryAllocPerm, &HuMemMemoryFreePerm, HuGfxVtxBufNum, HuGfxBufNum, HuGfxMtxBufNum, omVideoModeReq);
    Hu3DCamInit(1);
    pfInit();
    HuStrInit((u32)strings_japanese_ROM_START);
    HuBootPadNo = 0;

    do {
        if (CheckControllerRead(HuBootPadNo) != 0) {
            break;
        }
    } while (++HuBootPadNo < 4);

    if (HuBootPadNo == 4) {
        HuBootPadNo = -1;
    }

    HuMemHeapAllocPermSizeGet();
    D_800D0448_main = HuPrcCreate(&GameFrameDrawProc, 0xF000, 0x3000, 0);
    HuPrcCreate(&GameObjProc, 0x4000, 0x3000, 0);
    D_800D170C_main = HuPrcCreate(&GameAnimProc, 0x1000, 0x3000, 0);

    {
        s32 status = SLInit();
        GWInit();
        GWInitSaveData();
        HuSndConfigCopy(&HuAudConfig);
        SLCurBoxNoSet(0);
        SLLoadCommon();
        if (status != 0) {
            omOvlCallEx(slerror, 0, 0x82);
        } else {
            omOvlCallEx(ovl_boot, 0, 0x84);
        }
    }

    HuAudConfig.unk8 = audio_mbf0_ROM_START;
    HuAudConfig.unkC = audio_sbf0_ROM_START;
    D_800A190E_main = 0;
    D_800A190C_main = 0;
    HuAudConfig.unk0 = 0x70418F;
    HuAudConfig.unk10 = audio_fxd0_ROM_START;
    HuAudConfig.unk28 = 1;
    HuAudConfig.fxSettings = 0;
    HuAudConfig.unk14 = (void *)0x802E0000;
    HuAudConfig.unk18 = 0x80000;
    HuAudConfig.unk5C = 0x6E;
    HuAudConfig.unk60 = 0;
    HuAudConfig.unk64 = 0;
    HuAudConfig.unk68 = dmaPiHandle;
    HuAudConfig.unk44 = 0x3C;
    HuSndSysInit(&HuAudConfig);

    if ((SLCommonBuf & 1) != 0) {
        HuSndMonoSet(1);
    } else {
        HuSndMonoSet(0);
    }

    HuPrcKill(HuPrcCurrentGet());

    while (TRUE) {
        HuPrcVSleep();
    }
}

// Process run every frame for drawing setup and the debug font.
void GameFrameDrawProc(void) {
    while (TRUE) {
        HuPrcVSleep();
        Hu3DFrameBufferSwap();
        HmfSprBufferSet();
        Hu3DFrameBufferClear(0x2000000, 0x3D0800);
        pfClsScr();
    }
}

// Process that runs the object manager every frame.
void GameObjProc(void) {
    while (TRUE) {
        HuPrcVSleep();
        omMain();
    }
}

// Process that each frame stirs the random seed and updates sprites and models.
void GameAnimProc(void) {
    while (TRUE) {
        HuPrcVSleep();
        rand8();
        espUpdate(); // esprite
        HmfSprExec(2);
        Hu3DExec(&HuGameThreadMesgQ, 2); // hmfman
    }
}

/* Initialize Players */
// Resets all four players. A player without a controller is made a CPU.
void GWPlayerInit(void) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        memset(&GwPlayer[i], 0, sizeof(GW_PLAYER));
        if (CheckControllerRead(i) != PAD_NOT_INSERTED) {
            GWComForceF[i] = 0;
            GwPlayer[i].stat &= ~1;
        } else {
            GWComForceF[i] = 1;
            GwPlayer[i].stat |= 1;
        }

        GwPlayer[i].pad = i;
        GwPlayer[i].coin = 10;
        GwPlayer[i].gameCoin = 0;
        GwPlayer[i].group = i;
        GwPlayer[i].cpu_difficulty = 0;
        GwPlayer[i].star = 0;
        GwPlayer[i].gamePrize = 0;
        GwPlayer[i].stats.prize.bluePrize = 0;
        GwPlayer[i].stats.prize.redPrize = 0;
        GwPlayer[i].stats.prize.hatenaPrize = 0;
    }
}

/* Initialize Game Save Data */
// Resets the players and sets the default minigame records.
void GWInitSaveData(void) {
    GWPlayerInit();
    GWMgRecordSet(0, 0x64);
    GWMgRecordSet(1, 0xE10);
    GWMgRecordSet(2, 0xE10);
    GWMgRecordSet(3, 0x708);
    GWMgRecordSet(4, 0x3E8);
    GWMgRecordSet(5, 0xE10);
    GWMgRecordSet(6, 0xE10);
    GWMgRecordSet(7, 0xE10);
    GWMgRecordSet(8, 0);
    GWMgRecordSet(9, 0x1518);
}
