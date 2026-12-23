#include "common.h"
#include "mChar.h"

extern u16 mChar_ExitF;
void mChar_ExitWait(void);

extern Vec mChar_CameraRot;

extern s32 mChar_ModelId[][2];
extern s32 mChar_MotionId[][2];
void mChar_ModelLoad(s16);
void mChar_Control(void);
extern s16 mChar_LoadSet;
extern s16 mChar_ModelPart;
extern s16 mChar_ModelIndex;

void mChar_ModelSetup(omObjData *);
void mChar_CameraControl(omObjData *);
void mChar_CameraReset(void);
void mChar_ExitCheck(omObjData *);
void CharVoiceInit(void);
extern u16 omdispinfo;
extern s16 omDbgWinNo;

// Set up the viewer: camera, lights, models and objects.
void mChar_OverlayMain(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    if (omdispinfo != 0) {
        omdispinfo = 0;
        pfWinClose(omDbgWinNo);
        omDbgWinNo = -1;
    }
    omAddObj(0x2710, 0, 0, -1, mChar_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    mChar_CameraReset();
    omAddObj(0x7D0, 10, 10, -1, mChar_ModelSetup);
    omAddObj(0x7D0, 0, 0, -1, mChar_CameraControl);
    WipeCreateIn(0, 0x10);
    Hu3DBGColorF = 1;
    Hu3DBGColorSet(0xC0, 0xE0, 0xFF);
    CharVoiceInit();
}

// Load the models on the first frame.
void mChar_ModelSetup(omObjData *obj) {
    s16 i;
    s32(*b)[2];
    obj->model[0] = -1;
    for (i = 0, b; i < 8; i++) {
        mChar_ModelId[i][0] = (mChar_ModelId[i][1] = (mChar_MotionId[i][0] = (mChar_MotionId[i][1] = -1)));
    }

    mChar_LoadSet = 0;
    mChar_ModelLoad(0);
    Hu3DModelAttrChange((s16)mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 0);
    Hu3DMotionAttrChange((s16)mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 2, 2);
    obj->func = mChar_Control;
}

const char mChar_MotionName100[] = "C000_100";

const char mChar_MotionName524[] = "C000_524";

const char mChar_MotionName523[] = "C000_523";

const char mChar_MotionName522[] = "C000_522";

const char mChar_MotionName521[] = "C000_521";

const char mChar_MotionName520[] = "C000_520";

const char mChar_MotionName519[] = "C000_519";

const char mChar_MotionName518[] = "C000_518";

const char mChar_MotionName517[] = "C000_517";

const char mChar_MotionName516[] = "C000_516";

const char mChar_MotionName515[] = "C000_515";

const char mChar_MotionName514[] = "C000_514";

const char mChar_MotionName513[] = "C000_513";

const char mChar_MotionName512[] = "C000_512";

const char mChar_MotionName511[] = "C000_511";

const char mChar_MotionName510[] = "C000_510";

const char mChar_MotionName509[] = "C000_509";

const char mChar_MotionName508[] = "C000_508";

const char mChar_MotionName507[] = "C000_507";

const char mChar_MotionName506[] = "C000_506";

const char mChar_MotionName505[] = "C000_505";

const char mChar_MotionName504[] = "C000_504";

const char mChar_MotionName502[] = "C000_502";

const char mChar_MotionName501[] = "C000_501";

const char mChar_MotionName500[] = "C000_500";

const char mChar_MotionName499[] = "C000_499";

const char mChar_MotionName498[] = "C000_498";

const char mChar_MotionName497[] = "C000_497";

const char mChar_MotionName496[] = "C000_496";

const char mChar_MotionName495[] = "C000_495";

const char mChar_MotionName494[] = "C000_494";

const char mChar_MotionName493[] = "C000_493";

const char mChar_MotionName492[] = "C000_492";

const char mChar_MotionName491[] = "C000_491";

const char mChar_MotionName490[] = "C000_490";

const char mChar_MotionName489[] = "C000_489";

const char mChar_MotionName488[] = "C000_488";

const char mChar_MotionName487[] = "C000_487";

const char mChar_MotionName486[] = "C000_486";

const char mChar_MotionName485[] = "C000_485";

const char mChar_MotionName484[] = "C000_484";

const char mChar_MotionName483[] = "C000_483";

const char mChar_MotionName482[] = "C000_482";

const char mChar_MotionName481[] = "C000_481";

const char mChar_MotionName480[] = "C000_480";

const char mChar_MotionName479[] = "C000_479";

const char mChar_MotionName478[] = "C000_478";

const char mChar_MotionName477[] = "C000_477";

const char mChar_MotionName476[] = "C000_476";

const char mChar_MotionName474[] = "C000_474";

const char mChar_MotionName473[] = "C000_473";

const char mChar_MotionName472[] = "C000_472";

const char mChar_MotionName471[] = "C000_471";

const char mChar_MotionName470[] = "C000_470";

const char mChar_MotionName469[] = "C000_469";

const char mChar_MotionName468[] = "C000_468";

const char mChar_MotionName467[] = "C000_467";

const char mChar_MotionName466[] = "C000_466";

const char mChar_MotionName465[] = "C000_465";

const char mChar_MotionName464[] = "C000_464";

const char mChar_MotionName463[] = "C000_463";

const char mChar_MotionName462[] = "C000_462";

const char mChar_MotionName461[] = "C000_461";

const char mChar_MotionName460[] = "C000_460";

const char mChar_MotionName459[] = "C000_459";

const char mChar_MotionName458[] = "C000_458";

const char mChar_MotionName456[] = "C000_456";

const char mChar_MotionName455[] = "C000_455";

const char mChar_MotionName453[] = "C000_453";

const char mChar_MotionName451[] = "C000_451";

const char mChar_MotionName450[] = "C000_450";

const char mChar_MotionName449[] = "C000_449";

const char mChar_MotionName448[] = "C000_448";

const char mChar_MotionName447[] = "C000_447";

const char mChar_MotionName446[] = "C000_446";

const char mChar_MotionName445[] = "C000_445";

const char mChar_MotionName442[] = "C000_442";

const char mChar_MotionName441[] = "C000_441";

const char mChar_MotionName440[] = "C000_440";

const char mChar_MotionName439[] = "C000_439";

const char mChar_MotionName438[] = "C000_438";

const char mChar_MotionName437[] = "C000_437";

const char mChar_MotionName432[] = "C000_432";

const char mChar_MotionName431[] = "C000_431";

const char mChar_MotionName430[] = "C000_430";

const char mChar_MotionName429[] = "C000_429";

const char mChar_MotionName428[] = "C000_428";

const char mChar_MotionName427[] = "C000_427";

const char mChar_MotionName426[] = "C000_426";

const char mChar_MotionName424[] = "C000_424";

const char mChar_MotionName423[] = "C000_423";

const char mChar_MotionName422[] = "C000_422";

const char mChar_MotionName421[] = "C000_421";

const char mChar_MotionName420[] = "C000_420";

const char mChar_MotionName419[] = "C000_419";

const char mChar_MotionName418[] = "C000_418";

const char mChar_MotionName417[] = "C000_417";

const char mChar_MotionName416[] = "C000_416";

const char mChar_MotionName415[] = "C000_415";

const char mChar_MotionName414[] = "C000_414";

const char mChar_MotionName413[] = "C000_413";

const char mChar_MotionName411[] = "C000_411";

const char mChar_MotionName410[] = "C000_410";

const char mChar_MotionName409[] = "C000_409";

const char mChar_MotionName408[] = "C000_408";

const char mChar_MotionName407[] = "C000_407";

const char mChar_MotionName406[] = "C000_406";

const char mChar_MotionName405[] = "C000_405";

const char mChar_MotionName404[] = "C000_404";

const char mChar_MotionName403[] = "C000_403";

const char mChar_MotionName402[] = "C000_402";

const char mChar_MotionName401[] = "C000_401";

const char mChar_MotionName400[] = "C000_400";

const char mChar_MotionName323[] = "C000_323";

const char mChar_MotionName322[] = "C000_322";

const char mChar_MotionName308[] = "C000_308";

const char mChar_MotionName288[] = "C000_288";

const char mChar_MotionName277[] = "C000_277";

const char mChar_MotionName243[] = "C000_243";

const char mChar_MotionName228[] = "C000_228";

const char mChar_MotionName227[] = "C000_227";

const char mChar_MotionName178[] = "C000_178";

const char mChar_MotionName172[] = "C000_172";

const char mChar_MotionName123[] = "C000_123";

const char mChar_MotionName122[] = "C000_122";

const char mChar_MotionName121[] = "C000_121";

const char mChar_MotionName118[] = "C000_118";

const char mChar_MotionName117[] = "C000_117";

const char mChar_MotionName116[] = "C000_116";

const char mChar_MotionName115[] = "C000_115";

const char mChar_MotionName114[] = "C000_114";

const char mChar_MotionName113[] = "C000_113";

const char mChar_MotionName101[] = "C000_101";

const char mChar_MotionName078[] = "C000_078";

const char mChar_MotionName072[] = "C000_072";

const char mChar_MotionName068[] = "C000_068";

const char mChar_MotionName050[] = "C000_050";

const char mChar_MotionName049[] = "C000_049";

const char mChar_MotionName048[] = "C000_048";

const char mChar_MotionName047[] = "C000_047";

const char mChar_MotionName039[] = "C000_039";

const char mChar_MotionName036[] = "C000_036";

const char mChar_MotionName030[] = "C000_030";

const char mChar_MotionName029[] = "C000_029";

const char mChar_MotionName028[] = "C000_028";

const char mChar_MotionName024[] = "C000_024";

const char mChar_MotionName023[] = "C000_023";

const char mChar_MotionName022[] = "C000_022";

const char mChar_MotionName020[] = "C000_020";

const char mChar_MotionName013[] = "C000_013";

const char mChar_MotionName012[] = "C000_012";

const char mChar_MotionName011[] = "C000_011";

const char mChar_MotionName010[] = "C000_010";

const char mChar_MotionName009[] = "C000_009";

const char mChar_MotionName006[] = "C000_006";

const char mChar_MotionName005[] = "C000_005";

const char mChar_MotionName004[] = "C000_004";

const char mChar_MotionName003[] = "C000_003";

const char mChar_MotionName001[] = "C000_001";

const char mChar_MotionName000[] = "C000_000";

extern u8 mChar_DebugPrintF;
extern s16 mChar_CharIdTbl[];
extern char *mChar_MotionNameTbl[];
extern s16 mChar_MotionIndex;
extern u8 mChar_StartPressCount;
extern u8 mChar_ReloadTimer;
extern s16 mChar_MotionIdSlot[][4];
extern char mChar_PrintBuf[];
extern s32 fontcolor;
void mChar_MotionChange(s16);
f32 Hu3DMotionTimeNext(D_800CCF58_main_Struct *, u8, f32, f32, f32);
void CharVoicePlay(s32);

// Every frame: pick characters and motions and print the debug readout.
void mChar_Control(void) {
    HmfModel *model;
    HmfModel *other;

    if (mChar_ReloadTimer != 0) {
        mChar_ReloadTimer--;
        if (mChar_ReloadTimer == 0) {
            mChar_ModelLoad(mChar_LoadSet);
            Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 0);
            Hu3DMotionAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 2, 2);
        }
    }
    if ((u16)ContBtnRep[0] & 0x8000) {
        mChar_MotionIndex++;
        if (mChar_MotionIndex >= 160) {
            mChar_MotionIndex = 0;
        }
        mChar_MotionChange(mChar_MotionIndex);
        CharVoicePlay((mChar_CharIdTbl[mChar_ModelIndex] << 16) | mChar_MotionIndex);
    }
    if ((u16)ContBtnRep[0] & 0x4000) {
        mChar_MotionIndex--;
        if (mChar_MotionIndex < 0) {
            mChar_MotionIndex = 159;
        }
        mChar_MotionChange(mChar_MotionIndex);
        CharVoicePlay((mChar_CharIdTbl[mChar_ModelIndex] << 16) | mChar_MotionIndex);
    }
    if (HuPadBtnDown[0] & 0x1000) {
        mChar_StartPressCount++;
    }
    if (HuPadBtnDown[0] & 4) {
        Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 4);
        model = &HmfModelData[mChar_ModelId[mChar_ModelIndex][mChar_ModelPart]];
        mChar_ModelPart++;
        if (mChar_ModelPart >= 2) {
            mChar_ModelPart = 0;
        }
        Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 0);
        other = &HmfModelData[mChar_ModelId[mChar_ModelIndex][mChar_ModelPart]];
        other->motionNo = model->motionNo;
        other->motionTime = model->motionTime;
        other->motionAttr = model->motionAttr;
        other->nextMotionTime = model->nextMotionTime;
        other->nextMotionAttr = model->nextMotionAttr;
        other->nextMotionNo = model->nextMotionNo;
    }
    if (HuPadBtnDown[0] & 2) {
        Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 4);
        mChar_ModelIndex++;
        if (mChar_ModelIndex >= 8) {
            mChar_ModelIndex = 0;
        }
        Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 0);
        Hu3DMotionSet(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], mChar_MotionIdSlot[mChar_ModelIndex][0]);
        Hu3DMotionAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 2, 2);
        CharVoicePlay((mChar_CharIdTbl[mChar_ModelIndex] << 16) | mChar_MotionIndex);
    }
    if (HuPadBtnDown[0] & 1) {
        Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 4);
        mChar_ModelIndex--;
        if (mChar_ModelIndex < 0) {
            mChar_ModelIndex = 7;
        }
        Hu3DModelAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 4, 0);
        Hu3DMotionSet(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], mChar_MotionIdSlot[mChar_ModelIndex][0]);
        Hu3DMotionAttrChange(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], 2, 2);
        CharVoicePlay((mChar_CharIdTbl[mChar_ModelIndex] << 16) | mChar_MotionIndex);
    }
    if ((u16)ContBtnRep[1] & 0xC000) {
        model = &HmfModelData[mChar_ModelId[mChar_ModelIndex][mChar_ModelPart]];
        if ((u16)ContBtnRep[1] & 0x4000) {
            model->motionAttr |= 4;
        }
        model->motionAttr &= ~1;
        model->motionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->motionNo], model->motionAttr, model->motionTime, model->motionStart, 2.0f * model->motionSpeed);
        model->nextMotionTime = Hu3DMotionTimeNext(&Hu3DMotionData[model->nextMotionNo], model->nextMotionAttr, model->nextMotionTime, model->nextMotionStart, 2.0f * model->nextMotionSpeed);
        model->motionAttr = (model->motionAttr & ~4) | 1;
    }
    if (((u16)HuPadBtn[0] & 0x30) == 0x30) {
        mChar_ExitF = 1;
    }
    if (HuPadBtnDown[1] & 0x1000) {
        mChar_DebugPrintF = !mChar_DebugPrintF;
    }
    if (mChar_DebugPrintF != 0) {
        model = &HmfModelData[mChar_ModelId[mChar_ModelIndex][mChar_ModelPart]];
        fontcolor = 9;
        sprintf(mChar_PrintBuf, "MOTIONNO.%3d <%s>", mChar_MotionIndex, mChar_MotionNameTbl[mChar_MotionIndex]);
        print8(24, 182, mChar_PrintBuf);
        sprintf(mChar_PrintBuf, "CENTER:%3.3f,%3.3f,%3.3f", Center.x, Center.y, Center.z);
        print8(24, 190, mChar_PrintBuf);
        sprintf(mChar_PrintBuf, "ROTATE:%3.3f,%3.3f,%3.3f", CRot.x, CRot.y, CRot.z);
        print8(24, 198, mChar_PrintBuf);
        sprintf(mChar_PrintBuf, "ZOOM:  %3.3f", CZoom);
        print8(24, 206, mChar_PrintBuf);
        sprintf(mChar_PrintBuf, "M_TIME:%d", (u16)(u32)model->motionTime);
        print8(24, 214, mChar_PrintBuf);
    }
}

extern s32 mChar_ModelFileTbl[];
// DECLS_END
// Load both models of every character.
void mChar_ModelLoad(s16 loadSet) {
    s16 i;
    void *data;
    s16 tag = 0x2AC;

    for (i = 0; i < 8; i++) {
        mChar_ModelId[i][0] = ModelRead3(mChar_ModelFileTbl[(i + loadSet) * 2], tag);
        HuCharTexAnimLoad(mChar_ModelId[i][0], 0, i, HuCharDataIdGet(i, 0xA3));
        Hu3DModelDynamicFree(mChar_ModelId[i][0]);
        mChar_ModelId[i][1] = ModelRead3(mChar_ModelFileTbl[(i + loadSet) * 2 + 1], tag);
        HuCharTexAnimLoad(mChar_ModelId[i][1], 1, i, HuCharDataIdGet(i, 0xA4));
        Hu3DModelDynamicFree(mChar_ModelId[i][1]);
        if (mChar_MotionId[i][0] != -1) {
            Hu3DMotionKill(mChar_MotionId[i][0]);
        }
        if (mChar_MotionId[i][1] != -1) {
            Hu3DMotionKill(mChar_MotionId[i][1]);
        }
        data = DataReadTemp(HuCharDataIdGet(i, 0));
        mChar_MotionId[i][0] = Hu3DMotionCreate(data, 0);
        DataCloseTemp(data);
        mChar_MotionId[i][1] = -1;
        Hu3DMotionSet(mChar_ModelId[i][0], mChar_MotionId[i][0]);
    }
}

extern s32 mChar_ModelId[8][2];
extern s32 mChar_MotionId[8][2];
extern s16 mChar_ModelIndex;
extern s16 mChar_ModelPart;

// Load another motion and blend the shown model into it.
void mChar_MotionChange(s16 motionNo) {
    void *data;
    s16 i;

    for (i = 0; i < 8; i++) {
        if (mChar_MotionId[i][1] != -1) {
            Hu3DMotionKill(mChar_MotionId[i][1]);
        }
        mChar_MotionId[i][1] = mChar_MotionId[i][0];
        data = DataReadTemp(HuCharDataIdGet(i, motionNo));
        mChar_MotionId[i][0] = Hu3DMotionCreate(data, 0);
        DataCloseTemp(data);
    }
    Hu3DMotionShiftSet(mChar_ModelId[mChar_ModelIndex][mChar_ModelPart], mChar_MotionId[mChar_ModelIndex][0], 0, 10, 2);
}

// Move, turn and zoom the camera from the first controller.
void mChar_CameraControl(omObjData *obj) {
    f32 rx;
    f32 ry;
    f32 speed;
    f32 invLen;
    f32 sideZ;

    if (HuPadBtn[0] & 0x1000) {
        mChar_CameraReset();
    }
    if (HuPadBtn[0] & 0x20) {
        CZoom = (HuPadBtn[0] & 0x2000) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((HuPadBtn[0] & 0x10) && CZoom - 10.0f != 0.0f) {
        CZoom = (HuPadBtn[0] & 0x2000) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = mChar_CameraRot.x;
    ry = mChar_CameraRot.y;
    speed = (HuPadBtn[0] & 0x2000) ? 5.0f : 2.0f;
    ry += (-HuPadStkX[0] / 30) * speed;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    mChar_CameraRot.y = ry;
    rx += (s8)(HuPadStkY[0] / 30) * speed;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    mChar_CameraRot.x = rx;
    CRot.x = (s16)mChar_CameraRot.x;
    CRot.y = (s16)mChar_CameraRot.y;
    speed = (HuPadBtn[0] & 0x2000) ? 10.0f : 2.0f;
    if (HuPadBtn[0] & 0x800) {
        Center.x += sindf(ry) * sindf(rx) * -speed;
        Center.y += cosdf(rx) * -speed;
        Center.z += cosdf(ry) * sindf(rx) * -speed;
    } else if (HuPadBtn[0] & 0x400) {
        Center.x += sindf(ry) * sindf(rx) * speed;
        Center.y += cosdf(rx) * speed;
        Center.z += cosdf(ry) * sindf(rx) * speed;
    } else if (HuPadBtn[0] & 0x200) {
        rx = gCameraList->pos.z - Center.z;
        sideZ = -(gCameraList->pos.x - Center.x);
        invLen = 1.0f / HuSqrtf(rx * rx + sideZ * sideZ);
        Center.x += rx * invLen * speed;
        Center.y += 0.0f;
        Center.z += sideZ * invLen * speed;
    } else if (HuPadBtn[0] & 0x100) {
        rx = -(gCameraList->pos.z - Center.z);
        sideZ = gCameraList->pos.x - Center.x;
        invLen = 1.0f / HuSqrtf(rx * rx + sideZ * sideZ);
        Center.x += rx * invLen * speed;
        Center.y += 0.0f;
        Center.z += sideZ * invLen * speed;
    }
}

// Put the camera back to its starting position.
void mChar_CameraReset(void) {
    mChar_CameraRot.x = mChar_CameraRot.y = mChar_CameraRot.z = 0.0f;
    CRot.x = CRot.y = CRot.z = 0.0f;
    CZoom = 400.0f;
    Center.x = Center.z = 0.0f;
    Center.y = 64.0f;
    gCameraList->fov[0] = 45.0f;
}

// Start fading out when exit was asked for.
void mChar_ExitCheck(omObjData *obj) {
    if (mChar_ExitF != 0 || omSysExitReq != 0) {
        WipeCreateOut(0, 8);
        obj->func = (void *)mChar_ExitWait;
        HuAudSeqFadeOut(60);
    }
}

// Leave once the wipe is done.
void mChar_ExitWait(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}
