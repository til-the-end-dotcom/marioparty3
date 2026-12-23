#include "common.h"
#include "mchar2.h"

void CharVoiceInit(void);
extern u16 omdispinfo;
extern s16 D_800A1786_main;

// Load a character model from its file number.
static inline u16 LoadCharModel(s32 *file, s32 tag) {
    return ModelRead3(*file, tag);
}

// Sets up the motion viewer: camera, lights, models and objects.
void MChar2_OverlayMain(void) {
    s16 i;

    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    if (omdispinfo != 0) {
        omdispinfo = 0;
        pfWinClose(D_800A1786_main);
        D_800A1786_main = -1;
    }
    omAddObj(0x2710, 0, 0, -1, MChar2_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    MChar2_CameraReset();
    omAddObj(0x7D0, 10, 10, -1, MChar2_ModelSetup);
    omAddObj(0x7D0, 0, 0, -1, MChar2_CameraControl);
    WipeCreateIn(0, 0x10);
    D_800CD280_main = 1;
    Hu3DBGColorSet(0xC0, 0xE0, 0xFF);
    for (i = 0; mchar2_MotionIdTbl[i] != 0xFFFF; i++) {
    }
    mchar2_MotionCount = i;
    CharVoiceInit();
}

// Loads the two models on the first frame.
void MChar2_ModelSetup(omObjData *obj) {
    s16 i;

    obj->model[0] = -1;
    for (i = 0; i < 8; i++) {
        mchar2_ModelId[i][0] = mchar2_ModelId[i][1] = mchar2_MotionId[i][0] = mchar2_MotionId[i][1] = -1;
    }
    mchar2_LoadSet = 0;
    MChar2_ModelLoad(0);
    Hu3DModelAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 4, 0);
    Hu3DMotionAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 2, 2);
    obj->func = MChar2_Control;
}

const char mchar2_MotionName0[] = "C000_407";

const char mchar2_MotionName1[] = "C000_400";

const char mchar2_MotionName2[] = "C000_004";

const char mchar2_MotionName3[] = "C000_003";

const char mchar2_MotionName4[] = "C000_001";

const char mchar2_MotionName5[] = "C000_000";

extern s32 fontcolor;
f32 Hu3DMotionTimeNext(D_800CCF58_main_Struct *, u8, f32, f32, f32);
void CharVoicePlay(s32);

// Every frame: pick motions and models from the controller and print the debug readout.
void MChar2_Control(void) {
    HmfModel *model;

    if (mchar2_ReloadTimer != 0) {
        mchar2_ReloadTimer--;
        if (mchar2_ReloadTimer == 0) {
            MChar2_ModelLoad(mchar2_LoadSet);
            Hu3DModelAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 4, 0);
            Hu3DMotionAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 2, 2);
        }
    }
    if ((u16)D_800D0590_main[0] & 0x8000) {
        mchar2_MotionIndex++;
        if (mchar2_MotionIdTbl[mchar2_MotionIndex] == 0xFFFF) {
            mchar2_MotionIndex = 0;
        }
        MChar2_MotionChange((s16)mchar2_MotionIdTbl[mchar2_MotionIndex]);
    }
    if (D_800D0590_main[0] & 0x4000) {
        mchar2_MotionIndex--;
        if (mchar2_MotionIndex < 0) {
            mchar2_MotionIndex = mchar2_MotionCount - 1;
        }
        MChar2_MotionChange((s16)mchar2_MotionIdTbl[mchar2_MotionIndex]);
    }
    if (D_800D5558_main[0] & 0x1000) {
        mchar2_StartPressCount++;
    }
    if (D_800D5558_main[0] & 2) {
        Hu3DModelAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 4, 4);
        mchar2_ModelIndex++;
        if (mchar2_ModelIndex >= 2) {
            mchar2_ModelIndex = 0;
        }
        Hu3DModelAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 4, 0);
        Hu3DMotionSet(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], mchar2_MotionIdSlot[mchar2_ModelIndex][0]);
        Hu3DMotionAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 2, 2);
        CharVoicePlay((mchar2_CharIdTbl[mchar2_ModelIndex] << 16) | mchar2_MotionIndex);
    }
    if (D_800D5558_main[0] & 1) {
        Hu3DModelAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 4, 4);
        mchar2_ModelIndex--;
        if (mchar2_ModelIndex < 0) {
            mchar2_ModelIndex = 1;
        }
        Hu3DModelAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 4, 0);
        Hu3DMotionSet(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], mchar2_MotionIdSlot[mchar2_ModelIndex][0]);
        Hu3DMotionAttrChange(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], 2, 2);
        CharVoicePlay((mchar2_CharIdTbl[mchar2_ModelIndex] << 16) | mchar2_MotionIndex);
    }
    if ((u16)D_800D0590_main[1] & 0xC000) {
        model = &HmfModelData[mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart]];
        if ((u16)D_800D0590_main[1] & 0x4000) {
            model->unk03 |= 4;
        }
        model->unk03 &= ~1;
        model->unk40 = Hu3DMotionTimeNext(&D_800CCF58_main[model->unk02], model->unk03, model->unk40, model->unk48, 2.0f * model->unk44);
        if (model->unk04 != 0xFF) {
            model->unk4C = Hu3DMotionTimeNext(&D_800CCF58_main[model->unk04], model->unk05, model->unk4C, model->unk54, 2.0f * model->unk50);
        }
        model->unk03 = (model->unk03 & ~4) | 1;
    }
    if (((u16)D_800CDA7C_main[0] & 0x30) == 0x30) {
        mchar2_ExitF = 1;
    }
    if (D_800D5558_main[1] & 0x1000) {
        mchar2_DebugPrintF = !mchar2_DebugPrintF;
    }
    if (mchar2_DebugPrintF != 0) {
        model = &HmfModelData[mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart]];
        fontcolor = 9;
        sprintf(mchar2_PrintBuf, "MOTIONNO.%3d <%s>", mchar2_MotionIndex, mchar2_MotionNameTbl[mchar2_MotionIndex]);
        print8(24, 182, mchar2_PrintBuf);
        sprintf(mchar2_PrintBuf, "CENTER:%3.3f,%3.3f,%3.3f", Center.x, Center.y, Center.z);
        print8(24, 190, mchar2_PrintBuf);
        sprintf(mchar2_PrintBuf, "ROTATE:%3.3f,%3.3f,%3.3f", CRot.x, CRot.y, CRot.z);
        print8(24, 198, mchar2_PrintBuf);
        sprintf(mchar2_PrintBuf, "ZOOM:  %3.3f", CZoom);
        print8(24, 206, mchar2_PrintBuf);
        sprintf(mchar2_PrintBuf, "M_TIME:%d", (u16)(u32)model->unk40);
        print8(24, 214, mchar2_PrintBuf);
    }
}

// DECLS_END
// Loads both character models and their first motion.
void MChar2_ModelLoad(s32 loadSet) {
    s16 i = 0;
    s16 tag = 0x2AC;
    s16 chr;
    void *data;

    for (; i < 2; i++) {
        mchar2_ModelId[i][0] = ModelRead3(mchar2_ModelFileTbl[0][i * 2], tag);
        chr = i + 6;
        HuCharTexAnimLoad(mchar2_ModelId[i][0], 0, chr, HuCharDataIdGet(chr, 0xA3));
        Hu3DModelDynamicFree(mchar2_ModelId[i][0]);
        mchar2_ModelId[i][1] = ModelRead3(mchar2_ModelFileTbl[0][i * 2 + 1], tag);
        HuCharTexAnimLoad(mchar2_ModelId[i][1], 1, chr, HuCharDataIdGet(chr, 0xA4));
        Hu3DModelDynamicFree(mchar2_ModelId[i][1]);
        if (mchar2_MotionId[i][0] != -1) {
            Hu3DMotionKill(mchar2_MotionId[i][0]);
        }
        if (mchar2_MotionId[i][1] != -1) {
            Hu3DMotionKill(mchar2_MotionId[i][1]);
        }
        data = DataReadTemp(HuCharDataIdGet(i + 6, 0));
        mchar2_MotionId[i][0] = Hu3DMotionCreate(data, 0);
        DataCloseTemp(data);
        mchar2_MotionId[i][1] = -1;
        Hu3DMotionSet(mchar2_ModelId[i][0], mchar2_MotionIdSlot[i][0]);
    }
}

// Loads another motion and blends the shown model into it. Bit 0x8000 of the number plays it once.
void MChar2_MotionChange(s32 motionNo) {
    void *data;
    s16 i;

    for (i = 0; i < 2; i++) {
        if (mchar2_MotionId[i][1] != -1) {
            Hu3DMotionKill(mchar2_MotionId[i][1]);
        }
        mchar2_MotionId[i][1] = mchar2_MotionId[i][0];
        data = DataReadTemp(HuCharDataIdGet(i + 6, motionNo & 0x7FFF));
        mchar2_MotionId[i][0] = Hu3DMotionCreate(data, 0);
        DataCloseTemp(data);
    }
    if (motionNo & 0x8000) {
        Hu3DMotionShiftSet(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], mchar2_MotionId[mchar2_ModelIndex][0], 0, 10, 0);
    } else {
        Hu3DMotionShiftSet(mchar2_ModelId[mchar2_ModelIndex][mchar2_ModelPart], mchar2_MotionId[mchar2_ModelIndex][0], 0, 10, 2);
    }
}

// Moves, turns and zooms the camera from the first controller.
void MChar2_CameraControl(omObjData *obj) {
    f32 rx;
    f32 ry;
    f32 speed;
    f32 invLen;
    f32 sideZ;

    if (D_800CDA7C_main[0] & 0x1000) {
        MChar2_CameraReset();
    }
    if (D_800CDA7C_main[0] & 0x20) {
        CZoom = (D_800CDA7C_main[0] & 0x2000) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((D_800CDA7C_main[0] & 0x10) && CZoom - 10.0f != 0.0f) {
        CZoom = (D_800CDA7C_main[0] & 0x2000) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = mchar2_CameraRot.x;
    ry = mchar2_CameraRot.y;
    speed = (D_800CDA7C_main[0] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800CBB6E_main[0] / 30) * speed;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    mchar2_CameraRot.y = ry;
    rx += (s8)(D_800D20A1_main[0] / 30) * speed;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    mchar2_CameraRot.x = rx;
    CRot.x = (s16)rx;
    CRot.y = (s16)mchar2_CameraRot.y;
    speed = (D_800CDA7C_main[0] & 0x2000) ? 10.0f : 2.0f;
    if (D_800CDA7C_main[0] & 0x800) {
        Center.x += sindf(ry) * sindf(rx) * -speed;
        Center.y += cosdf(rx) * -speed;
        Center.z += cosdf(ry) * sindf(rx) * -speed;
    } else if (D_800CDA7C_main[0] & 0x400) {
        Center.x += sindf(ry) * sindf(rx) * speed;
        Center.y += cosdf(rx) * speed;
        Center.z += cosdf(ry) * sindf(rx) * speed;
    } else if (D_800CDA7C_main[0] & 0x200) {
        rx = gCameraList->pos.z - Center.z;
        sideZ = -(gCameraList->pos.x - Center.x);
        invLen = 1.0f / HuSqrtf(rx * rx + sideZ * sideZ);
        Center.x += rx * invLen * speed;
        Center.y += 0.0f;
        Center.z += sideZ * invLen * speed;
    } else if (D_800CDA7C_main[0] & 0x100) {
        rx = -(gCameraList->pos.z - Center.z);
        sideZ = gCameraList->pos.x - Center.x;
        invLen = 1.0f / HuSqrtf(rx * rx + sideZ * sideZ);
        Center.x += rx * invLen * speed;
        Center.y += 0.0f;
        Center.z += sideZ * invLen * speed;
    }
}

// Put the camera back to its starting position.
void MChar2_CameraReset(void) {
    mchar2_CameraRot.x = mchar2_CameraRot.y = mchar2_CameraRot.z = 0.0f;
    CRot.x = CRot.y = CRot.z = 0.0f;
    CZoom = 400.0f;
    Center.x = Center.z = 0.0f;
    Center.y = 64.0f;
    gCameraList->fov[0] = 45.0f;
}

// Starts fading out when the exit buttons were pressed.
void MChar2_ExitCheck(omObjData *obj) {
    if (mchar2_ExitF != 0 || D_800D530C_main != 0) {
        WipeCreateOut(0, 8);
        obj->func = (void *)MChar2_ExitWait;
        HuAudSeqFadeOut(60);
    }
}

// Leave once the wipe is done.
void MChar2_ExitWait(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}
