#include "common.h"
#include "mgResultBoard.h"

extern HmfModel *HmfModelData;
typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC
extern MotionLinkWork *HmfAnimTbl;



void mgResultBoard_FaceAnimate(omObjData *);
void mgResultBoard_PlaceAnimate(omObjData *);

typedef struct MgResultDigit {
    /* 0x00 */ u8 state;
    /* 0x01 */ char unk01;
    /* 0x02 */ s16 value;
    /* 0x04 */ s16 nextValue;
    /* 0x06 */ s16 front;
    /* 0x08 */ s16 back;
    /* 0x0A */ s16 gainF;
} MgResultDigit; // sizeof 0xC
extern MgResultDigit mgResultBoard_FaceCell[];

extern MgResultDigit mgResultBoard_DigitCell[][5];

extern MgResultRank mgResultBoard_Ranking[4];
s32 mgResultBoard_PlaceSet(s32, s8, s8);

s32 mgResultBoard_StarSet(omObjData *, s8, s16);
s32 mgResultBoard_CoinSet(omObjData *, s8, s16);

const char mgResultBoard_FaceAnimName[] = "ys04_04_DEF";
extern Vec mgResultBoard_FacePos[4];
extern u8 mgResultBoard_FaceFrameList[][3];
extern s32 mgResultBoard_FaceMotion[8];
extern s32 mgResultBoard_StartF;
extern omObjData *mgResultBoard_FaceObj;
extern void (*mgResultBoard_FaceFunc)(omObjData *);
void HmfAnimFlagSet(s16, s32, s32);
void mgResultBoard_FaceInit(void);
void mgResultBoard_FaceStart(omObjData *);
void mgResultBoard_FaceUpdate(omObjData *);
void mgResultBoard_FaceKill(void);

// Process: the character faces.
void mgResultBoard_FaceProc(void) {
    omObjData *obj;
    u8 *mdl;
    void *data;
    s32 anim;
    s32 i;

    anim = 0;
    obj = omAddObj(20, 12, 0, -1, NULL);
    mgResultBoard_FaceObj = obj;
    mdl = DataRead(0x180004);
    for (i = 0; i < 8; i++) {
        obj->model[i + 1] = Hu3DModelCreate(mdl, 0x2A0);
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
        Hu3DModelPosSet(obj->model[i + 1], mgResultBoard_FacePos[i & 3].x, mgResultBoard_FacePos[i & 3].y, mgResultBoard_FacePos[i & 3].z);
        Hu3DModelCameraSet(obj->model[i + 1], 2);
        if (i == 0) {
            data = DataRead(0x180008);
            anim = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mgResultBoard_FaceAnimName);
            mgResultBoard_FaceMotion[0] = anim;
            HuMemMemoryFreePerm(data);
        } else {
            mgResultBoard_FaceMotion[i] = HmfAnimLink(HmfModelData[obj->model[i + 1]].hmf, anim, 0, mgResultBoard_FaceAnimName);
        }
        Hu3DModelRemakeStatic(obj->model[i + 1]);
        Hu3DModelDynamicFree(obj->model[i + 1]);
        HmfAnimFlagSet(mgResultBoard_FaceMotion[i], 1, 1);
        HmfAnimBankSet((s16)mgResultBoard_FaceMotion[i], mgResultBoard_FaceFrameList[i][0]);
        if (i < 4) {
            Hu3DMotionTimeSet(obj->model[i + 1], 40.0f);
            HmfAnimBankSet((s16)mgResultBoard_FaceMotion[i], mgResultBoard_FaceFrameList[mgResultBoard_Ranking[i].character][mgResultBoard_Ranking[i].expression]);
        } else {
            Hu3DMotionTimeSet(obj->model[i + 1], 20.0f);
            HmfAnimBankSet((s16)mgResultBoard_FaceMotion[i], mgResultBoard_FaceFrameList[mgResultBoard_Ranking[rand8() & 3].character][rand8() % 3]);
        }
    }
    HuMemMemoryFreePerm(mdl);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    mgResultBoard_FaceInit();
    omPrcSetDestructor(0, mgResultBoard_FaceKill);
    while (mgResultBoard_StartF == 0) {
        HuPrcVSleep();
    }
    mgResultBoard_FaceFunc = mgResultBoard_FaceUpdate;
    mgResultBoard_FaceStart(obj);
    while (TRUE) {
        mgResultBoard_FaceFunc(obj);
        HuPrcVSleep();
    }
}

// Reset the face pairs.
void mgResultBoard_FaceInit(void) {
    s8 i;

    for (i = 0; i < 4; i++) {
        mgResultBoard_FaceCell[i].state = 0;
        mgResultBoard_FaceCell[i].value = 0;
        mgResultBoard_FaceCell[i].nextValue = -1;
        mgResultBoard_FaceCell[i].front = i;
        mgResultBoard_FaceCell[i].back = i + 4;
        mgResultBoard_FaceCell[i].gainF = 0;
    }
}

s32 mgResultBoard_FaceSet(omObjData *obj, s8 index, s8 row, s8 col);

// Put each row's player face in place.
void mgResultBoard_FaceStart(omObjData *obj) {
    s8 i;

    for (i = 0; i < 4; i++) {
        mgResultBoard_FaceSet(obj, i, mgResultBoard_Ranking[i].character, mgResultBoard_Ranking[i].expression);
    }
}

// Run the face turns.
void mgResultBoard_FaceUpdate(omObjData *obj) {
    mgResultBoard_FaceAnimate(obj);
}

// Nothing to free.
void mgResultBoard_FaceKill(void) {
}

// Set a row's face without turning.
s32 mgResultBoard_FaceSet(omObjData *obj, s8 row, s8 character, s8 expression) {
    mgResultBoard_FaceCell[row].value = character * 3 + expression;
    mgResultBoard_FaceCell[row].nextValue = -1;
    mgResultBoard_FaceCell[row].state = 0;
    return 1;
}

// Turn a row's face to a new one. Returns 0 while still turning.
s32 mgResultBoard_FaceTurn(omObjData *obj, s8 row, s8 character, s8 expression) {
    if (mgResultBoard_FaceCell[row].nextValue >= 0) {
        return 0;
    }

    mgResultBoard_FaceCell[row].nextValue = character * 3 + expression;

    if (mgResultBoard_FaceCell[row].back >= 0) {
        Hu3DModelAttrChange(obj->model[mgResultBoard_FaceCell[row].back + 1], 4, 0);
    }

    mgResultBoard_FaceCell[row].state = 1;
    return 1;
}

extern f32 mgResultBoard_Speed;

// Advance the face pairs.
void mgResultBoard_FaceAnimate(omObjData *obj) {
    s16 model;
    s16 front;
    s16 back;
    s16 tmp;
    f32 time;
    f32 end;
    s8 i;

    for (i = 0; i < 4; i++) {
        back = mgResultBoard_FaceCell[i].back;
        front = mgResultBoard_FaceCell[i].front;
        model = obj->model[front + 1];
        time = HmfModelData[model].motionTime;
        end = Hu3DMotionData[HmfModelData[model].motionNo].unk02;
        switch ((s8)mgResultBoard_FaceCell[i].state) {
            case 1:
                if (front >= 0) {
                    Hu3DMotionAttrChange(model, 1, 0);
                    Hu3DModelAttrChange(obj->model[front + 1], 4, 0);
                    Hu3DMotionSpeedSet(obj->model[front + 1], mgResultBoard_Speed);
                }
                if (back >= 0) {
                    Hu3DMotionAttrChange(obj->model[back + 1], 1, 0);
                    Hu3DModelAttrChange(obj->model[back + 1], 4, 0);
                    Hu3DMotionSpeedSet(obj->model[back + 1], mgResultBoard_Speed);
                }
                if (mgResultBoard_FaceCell[i].nextValue >= 0) {
                    if (time >= end) {
                        HmfAnimBankSet((s16)mgResultBoard_FaceMotion[back], mgResultBoard_FaceCell[i].nextValue);
                        mgResultBoard_FaceCell[i].value = mgResultBoard_FaceCell[i].nextValue;
                        mgResultBoard_FaceCell[i].nextValue = -1;
                        if (front >= 0) {
                            Hu3DMotionTimeSet(obj->model[front + 1], 0.0f);
                        }
                        if (back >= 0) {
                            Hu3DMotionTimeSet(obj->model[back + 1], 20.0f);
                        }
                        tmp = mgResultBoard_FaceCell[i].front;
                        mgResultBoard_FaceCell[i].front = mgResultBoard_FaceCell[i].back;
                        mgResultBoard_FaceCell[i].back = tmp;
                    }
                    break;
                }
                mgResultBoard_FaceCell[i].state = 0;
            case 0:
                if (time >= end) {
                    if (front >= 0) {
                        Hu3DMotionTimeSet(obj->model[back + 1], 20.0f);
                        Hu3DMotionAttrChange(obj->model[back + 1], 1, 1);
                        Hu3DModelAttrChange(obj->model[back + 1], 4, 4);
                        HmfAnimBankSet((s16)mgResultBoard_FaceMotion[back], mgResultBoard_FaceCell[i].value);
                    }
                    if (back >= 0) {
                        Hu3DMotionTimeSet(obj->model[front + 1], end);
                        Hu3DMotionAttrChange(obj->model[front + 1], 1, 1);
                    }
                }
                break;
        }
    }
}

const char mgResultBoard_DigitAnimName[12] = "zero_DEF";
extern Vec mgResultBoard_StarDigitPos[8];
extern Vec mgResultBoard_CoinDigitPos[12];
extern s32 mgResultBoard_DigitMotion[40];
extern s16 mgResultBoard_DigitMotion1;
extern s32 mgResultBoard_DigitColorMotion[2];
extern omObjData *mgResultBoard_DigitObj;
extern void (*mgResultBoard_DigitFunc)(omObjData *);
s16 ModelRead2(s32, s32);
s16 HuAnimDataRead(void *);
void mgResultBoard_DigitUpdate(void);
void mgResultBoard_DigitStart(omObjData *obj);
void mgResultBoard_DigitAnimate(omObjData *obj);
void mgResultBoard_DigitKill(void);
void mgResultBoard_DigitInit(void);

// Process: the star and coin digits.
void mgResultBoard_DigitProc(void) {
    omObjData *obj;
    void *data;
    s32 i;

    obj = omAddObj(20, 50, 0, -1, NULL);
    mgResultBoard_DigitObj = obj;
    obj->model[1] = ModelRead2(0x180000, 0x2A8);
    data = DataRead(0x180005);
    mgResultBoard_DigitMotion[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mgResultBoard_DigitAnimName);
    HuMemMemoryFreePerm(data);
    mgResultBoard_DigitColorMotion[0] = HmfAnimTbl[mgResultBoard_DigitMotion[0]].unk_00;
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mgResultBoard_DigitMotion1, 1, 1);
    HmfAnimBankSet(mgResultBoard_DigitMotion1, 0);
    Hu3DModelCameraSet(obj->model[1], 2);
    data = DataRead(0x180006);
    mgResultBoard_DigitColorMotion[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0x180000);
    for (i = 1; i < 40; i++) {
        obj->model[i + 1] = Hu3DModelCreate(data, 0x2A0);
        Hu3DModelCameraSet(obj->model[i + 1], 2);
        mgResultBoard_DigitMotion[i] = HmfAnimLink(HmfModelData[obj->model[i + 1]].hmf, mgResultBoard_DigitMotion1, 0, mgResultBoard_DigitAnimName);
        Hu3DModelRemakeStatic(obj->model[i + 1]);
        Hu3DModelDynamicFree(obj->model[i + 1]);
        HmfAnimFlagSet(mgResultBoard_DigitMotion[i], 1, 1);
        HmfAnimBankSet((s16)mgResultBoard_DigitMotion[i], 0);
    }
    HuMemMemoryFreePerm(data);
    for (i = 0; i < 8; i++) {
        Hu3DModelPosSet(obj->model[i + 1], mgResultBoard_StarDigitPos[i].x, mgResultBoard_StarDigitPos[i].y, mgResultBoard_StarDigitPos[i].z);
        Hu3DMotionTimeSet(obj->model[i + 1], 40.0f);
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
        Hu3DModelPosSet(obj->model[i + 21], mgResultBoard_StarDigitPos[i].x, mgResultBoard_StarDigitPos[i].y, mgResultBoard_StarDigitPos[i].z);
        Hu3DMotionTimeSet(obj->model[i + 21], 20.0f);
        Hu3DMotionAttrChange(obj->model[i + 21], 2, 0);
    }
    for (i = 0; i < 12; i++) {
        Hu3DModelPosSet(obj->model[i + 9], mgResultBoard_CoinDigitPos[i].x, mgResultBoard_CoinDigitPos[i].y, mgResultBoard_CoinDigitPos[i].z);
        Hu3DMotionTimeSet(obj->model[i + 9], 40.0f);
        Hu3DMotionAttrChange(obj->model[i + 9], 2, 0);
        Hu3DModelPosSet(obj->model[i + 29], mgResultBoard_CoinDigitPos[i].x, mgResultBoard_CoinDigitPos[i].y, mgResultBoard_CoinDigitPos[i].z);
        Hu3DMotionTimeSet(obj->model[i + 29], 20.0f);
        Hu3DMotionAttrChange(obj->model[i + 29], 2, 0);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    mgResultBoard_DigitInit();
    omPrcSetDestructor(0, mgResultBoard_DigitKill);
    while (mgResultBoard_StartF == 0) {
        HuPrcVSleep();
    }
    mgResultBoard_DigitFunc = (void (*)(omObjData *))mgResultBoard_DigitUpdate;
    mgResultBoard_DigitStart(obj);
    while (TRUE) {
        mgResultBoard_DigitFunc(obj);
        mgResultBoard_DigitAnimate(obj);
        HuPrcVSleep();
    }
}

// Nothing to do per frame.
void mgResultBoard_DigitUpdate(void) {
}

// Put each row's stars and coins in place.
void mgResultBoard_DigitStart(omObjData *obj) {
    s8 i;

    for (i = 0; i < 4; i++) {
        mgResultBoard_StarSet(obj, i, mgResultBoard_Ranking[i].star);
        mgResultBoard_CoinSet(obj, i, mgResultBoard_Ranking[i].coin);
    }
}

extern s16 mgResultBoard_DigitColorMotion1;
extern s16 mgResultBoard_DigitColorMotion3;
void mgResultBoard_DigitMotionSet(s16 model, s16 index, s16 motion);

// Advance the digit pairs.
void mgResultBoard_DigitAnimate(omObjData *obj) {
    s16 model;
    s16 front;
    s16 back;
    s16 tmp;
    f32 time;
    f32 end;
    s8 i;
    s8 j;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 5; i++) {
            back = mgResultBoard_DigitCell[j][i].back;
            front = mgResultBoard_DigitCell[j][i].front;
            model = obj->model[front + 1];
            time = HmfModelData[model].motionTime;
            end = Hu3DMotionData[HmfModelData[model].motionNo].unk02;
            switch ((s8)mgResultBoard_DigitCell[j][i].state) {
                case 1:
                    if (front >= 0) {
                        Hu3DMotionAttrChange(model, 1, 0);
                        Hu3DModelAttrChange(obj->model[front + 1], 4, 0);
                        Hu3DMotionSpeedSet(obj->model[front + 1], mgResultBoard_Speed);
                    }
                    if (back >= 0) {
                        Hu3DMotionAttrChange(obj->model[back + 1], 1, 0);
                        Hu3DModelAttrChange(obj->model[back + 1], 4, 0);
                        Hu3DMotionSpeedSet(obj->model[back + 1], mgResultBoard_Speed);
                    }
                    if (mgResultBoard_DigitCell[j][i].nextValue >= 0) {
                        if (time >= end) {
                            HmfAnimBankSet((s16)mgResultBoard_DigitMotion[back], mgResultBoard_DigitCell[j][i].nextValue);
                            mgResultBoard_DigitCell[j][i].value = mgResultBoard_DigitCell[j][i].nextValue;
                            mgResultBoard_DigitCell[j][i].nextValue = -1;
                            if (front >= 0) {
                                Hu3DMotionTimeSet(obj->model[front + 1], 0.0f);
                            }
                            if (back >= 0) {
                                Hu3DMotionTimeSet(obj->model[back + 1], 20.0f);
                            }
                            tmp = mgResultBoard_DigitCell[j][i].front;
                            mgResultBoard_DigitCell[j][i].front = mgResultBoard_DigitCell[j][i].back;
                            mgResultBoard_DigitCell[j][i].back = tmp;
                            if (mgResultBoard_DigitCell[j][i].gainF == 0) {
                                mgResultBoard_DigitMotionSet(obj->model[back + 1], mgResultBoard_DigitMotion[back], mgResultBoard_DigitColorMotion1);
                            } else {
                                mgResultBoard_DigitMotionSet(obj->model[back + 1], mgResultBoard_DigitMotion[back], mgResultBoard_DigitColorMotion3);
                            }
                        }
                        break;
                    }
                    mgResultBoard_DigitCell[j][i].state = 0;
                case 0:
                    if (time >= end) {
                        if (back >= 0) {
                            Hu3DMotionTimeSet(obj->model[back + 1], 20.0f);
                            Hu3DMotionAttrChange(obj->model[back + 1], 1, 1);
                            Hu3DModelAttrChange(obj->model[back + 1], 4, 4);
                        }
                        if (front >= 0) {
                            HmfAnimBankSet((s16)mgResultBoard_DigitMotion[front], mgResultBoard_DigitCell[j][i].value);
                            Hu3DMotionTimeSet(obj->model[front + 1], end);
                            Hu3DMotionAttrChange(obj->model[front + 1], 1, 1);
                        }
                    }
                    break;
            }
        }
    }
}

// Nothing to free.
void mgResultBoard_DigitKill(void) {
}

extern const u16 mgResultBoard_DigitCellList[][5];

// Reset the digit pairs.
void mgResultBoard_DigitInit(void) {
    s8 i;
    s8 j;
    u16 x;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            mgResultBoard_DigitCell[i][j].state = 0;
            mgResultBoard_DigitCell[i][j].value = 0;
            mgResultBoard_DigitCell[i][j].nextValue = -1;
            x = mgResultBoard_DigitCellList[i][j];
            mgResultBoard_DigitCell[i][j].front = x;
            mgResultBoard_DigitCell[i][j].back = x + 20;
            mgResultBoard_DigitCell[i][j].gainF = 0;
        }
        for (; j < 5; j++) {
            mgResultBoard_DigitCell[i][j].state = 0;
            mgResultBoard_DigitCell[i][j].value = 0;
            mgResultBoard_DigitCell[i][j].nextValue = -1;
            x = mgResultBoard_DigitCellList[i][j];
            mgResultBoard_DigitCell[i][j].front = x;
            mgResultBoard_DigitCell[i][j].back = x + 20;
            mgResultBoard_DigitCell[i][j].gainF = 0;
        }
    }
}

// Turn a row's two star digits (leading zero blank).
s32 mgResultBoard_StarTurn(omObjData *obj, s8 row, s16 num) {
    s16 digits[2];
    s8 i;

    if (mgResultBoard_DigitCell[row][0].nextValue >= 0) {
        return 0;
    }
    if (num >= 100) {
        num = 99;
    }
    if (num < 0) {
        num = 0;
    }
    digits[0] = (num / 10) % 10;
    digits[1] = num % 10;
    if (digits[0] == 0) {
        digits[0] = 11;
    }
    for (i = 0; i < 2; i++) {
        mgResultBoard_DigitCell[row][i].nextValue = digits[i];
        if (mgResultBoard_DigitCell[row][i].back >= 0) {
            Hu3DModelAttrChange(obj->model[mgResultBoard_DigitCell[row][i].back + 1], 4, 0);
        }
        mgResultBoard_DigitCell[row][i].state = 1;
    }
    return 1;
}

// As above with the other blank motion. Unused.
s32 mgResultBoard_StarGainTurn(omObjData *obj, s8 row, s16 num) {
    s16 digits[2];
    s8 i;

    if (mgResultBoard_DigitCell[row][0].nextValue >= 0) {
        return 0;
    }
    if (num >= 100) {
        num = 99;
    }
    if (num < 0) {
        num = 0;
    }
    digits[0] = (num / 10) % 10;
    digits[1] = num % 10;
    if (digits[0] == 0) {
        digits[0] = 10;
    }
    for (i = 0; i < 2; i++) {
        mgResultBoard_DigitCell[row][i].nextValue = digits[i];
        if (mgResultBoard_DigitCell[row][i].back >= 0) {
            Hu3DModelAttrChange(obj->model[mgResultBoard_DigitCell[row][i].back + 1], 4, 0);
        }
        mgResultBoard_DigitCell[row][i].state = 1;
    }
    return 1;
}

// Stop animating a row's star digits. Unused.
s32 mgResultBoard_StarStop(s32 unused, s8 row) {
    s8 i;

    if (mgResultBoard_DigitCell[row][0].nextValue >= 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        mgResultBoard_DigitCell[row][i].state = 0;
    }
    return 1;
}

// Animate a row's star digits again. Unused.
s32 mgResultBoard_StarStart(omObjData *obj, s8 row) {
    s8 i;

    for (i = 0; i < 2; i++) {
        mgResultBoard_DigitCell[row][i].state = 1;
    }
    return 1;
}

// Set a row's star digits without turning.
s32 mgResultBoard_StarSet(omObjData *obj, s8 row, s16 num) {
    s16 digits[2];
    s8 i;

    if (num >= 100) {
        num = 99;
    }
    if (num < 0) {
        num = 0;
    }
    digits[0] = (num / 10) % 10;
    digits[1] = num % 10;
    if (digits[0] == 0) {
        digits[0] = 11;
    }
    for (i = 0; i < 2; i++) {
        mgResultBoard_DigitCell[row][i].value = digits[i];
        mgResultBoard_DigitCell[row][i].nextValue = -1;
        mgResultBoard_DigitCell[row][i].state = 0;
    }
    return 1;
}

// Turn a row's three coin digits.
s32 mgResultBoard_CoinTurn(omObjData *obj, s8 row, s16 num) {
    s16 digits[3];
    s8 i;

    if (mgResultBoard_DigitCell[row][2].nextValue >= 0) {
        return 0;
    }
    if (num >= 1000) {
        num = 999;
    }
    if (num < 0) {
        num = 0;
    }
    digits[0] = (num / 100) % 10;
    digits[1] = (num / 10) % 10;
    digits[2] = num % 10;
    if (digits[0] == 0) {
        digits[0] = 11;
    }
    for (i = 0; i < 3; i++) {
        mgResultBoard_DigitCell[row][i + 2].nextValue = digits[i];
        mgResultBoard_DigitCell[row][i + 2].state = 1;
        if (mgResultBoard_DigitCell[row][i + 2].back >= 0) {
            Hu3DModelAttrChange(obj->model[mgResultBoard_DigitCell[row][i + 2].back + 1], 4, 0);
        }
        mgResultBoard_DigitCell[row][i + 2].gainF = 0;
    }
    return 1;
}

// Turn a row's three coin digits in the gain colour.
s32 mgResultBoard_CoinGainTurn(omObjData *obj, s8 row, s16 num) {
    s16 digits[3];
    s8 i;

    if (mgResultBoard_DigitCell[row][2].nextValue >= 0) {
        return 0;
    }
    if (num >= 1000) {
        num = 999;
    }
    if (num < 0) {
        num = 0;
    }
    digits[0] = (num / 100) % 10;
    digits[1] = (num / 10) % 10;
    digits[2] = num % 10;
    if (digits[0] == 0) {
        digits[0] = 10;
    }
    for (i = 0; i < 3; i++) {
        mgResultBoard_DigitCell[row][i + 2].nextValue = digits[i];
        mgResultBoard_DigitCell[row][i + 2].state = 1;
        if (mgResultBoard_DigitCell[row][i + 2].back >= 0) {
            Hu3DModelAttrChange(obj->model[mgResultBoard_DigitCell[row][i + 2].back + 1], 4, 0);
        }
        mgResultBoard_DigitCell[row][i + 2].gainF = 1;
    }
    return 1;
}

// Stop animating a row's coin digits. Unused. It loops over one cell too many.
s32 mgResultBoard_CoinStop(omObjData *obj, s8 row) {
    s8 i;

    if (mgResultBoard_DigitCell[row][2].nextValue >= 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        mgResultBoard_DigitCell[row][i + 2].state = 0;
    }
    return 1;
}

// Animate a row's coin digits again. Unused. It loops over one cell too many.
s32 mgResultBoard_CoinStart(omObjData *obj, s8 row) {
    s8 i;

    for (i = 0; i < 4; i++) {
        mgResultBoard_DigitCell[row][i + 2].state = 1;
    }
    return 1;
}

// Set a row's coin digits without turning.
s32 mgResultBoard_CoinSet(omObjData *obj, s8 row, s16 num) {
    s16 digits[3];
    s8 i;

    if (num >= 1000) {
        num = 999;
    }
    if (num < 0) {
        num = 0;
    }
    digits[0] = (num / 100) % 10;
    digits[1] = (num / 10) % 10;
    digits[2] = num % 10;
    if (digits[0] == 0) {
        digits[0] = 11;
    }
    for (i = 0; i < 3; i++) {
        mgResultBoard_DigitCell[row][i + 2].value = digits[i];
        mgResultBoard_DigitCell[row][i + 2].nextValue = -1;
        mgResultBoard_DigitCell[row][i + 2].state = 0;
    }
    return 1;
}

// Change a digit model's face motion, or stop it with -1.
void mgResultBoard_DigitMotionSet(s16 model, s16 link, s16 motion) {
    MotionLinkWork *work;

    if (link >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[link];
            work->unk_00 = motion;
        }
    }
}

const u16 mgResultBoard_DigitCellList[][5] = { { 0, 1, 8, 9, 10 }, { 2, 3, 11, 12, 13 }, { 4, 5, 14, 15, 16 }, { 6, 7, 17, 18, 19 } };
