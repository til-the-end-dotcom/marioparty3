#include "common.h"
#include "mgResultBoard.h"

typedef struct MgResultCell {
    /* 0x00 */ u8 state;
    /* 0x01 */ char unk_01;
    /* 0x02 */ s16 value;
    /* 0x04 */ s16 nextValue;
    /* 0x06 */ s16 front;
    /* 0x08 */ s16 back;
    /* 0x0A */ s16 gainF;
} MgResultCell; // sizeof 0xC

extern MgResultCell mgResultBoard_PlaceCell[];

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

void mgResultBoard_StarSet(omObjData *, s8, s16);
void mgResultBoard_CoinSet(omObjData *, s8, s16);

extern Vec mgResultBoard_PlacePos[4];
const char mgResultBoard_PlaceAnimName[] = "y004_010_DEF";
extern s32 mgResultBoard_PlaceMotion[8];
extern s32 mgResultBoard_StartF;
extern omObjData *mgResultBoard_PlaceObj;
extern void (*mgResultBoard_PlaceFunc)(omObjData *);
void HmfAnimFlagSet(s16, s32, s32);
void mgResultBoard_PlaceUpdate(omObjData *);
void mgResultBoard_PlaceKill(void);
void mgResultBoard_PlaceInit(void);
void mgResultBoard_PlaceStart(s32);

// Process: the place numbers.
void mgResultBoard_PlaceProc(void) {
    omObjData *obj;
    u8 *mdl;
    void *data;
    s32 anim;
    s32 i;

    anim = 0;
    obj = omAddObj(20, 12, 0, -1, NULL);
    mgResultBoard_PlaceObj = obj;
    mdl = DataRead(0x180003);
    for (i = 0; i < 8; i++) {
        obj->model[i + 1] = Hu3DModelCreate(mdl, 0x2A0);
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
        Hu3DMotionAttrChange(obj->model[i + 1], 1, 0);
        Hu3DModelCameraSet(obj->model[i + 1], 2);
        Hu3DModelPosSet(obj->model[i + 1], mgResultBoard_PlacePos[i & 3].x, mgResultBoard_PlacePos[i & 3].y, mgResultBoard_PlacePos[i & 3].z);
        if (i == 0) {
            data = DataRead(0x180007);
            anim = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mgResultBoard_PlaceAnimName);
            mgResultBoard_PlaceMotion[0] = anim;
            HuMemMemoryFreePerm(data);
        } else {
            mgResultBoard_PlaceMotion[i] = HmfAnimLink(HmfModelData[obj->model[i + 1]].hmf, anim, 0, mgResultBoard_PlaceAnimName);
        }
        HmfAnimFlagSet(mgResultBoard_PlaceMotion[i], 1, 1);
        Hu3DModelRemakeStatic(obj->model[i + 1]);
        Hu3DModelDynamicFree(obj->model[i + 1]);
        if (i < 4) {
            Hu3DMotionTimeSet(obj->model[i + 1], 40.0f);
            HmfAnimBankSet((s16)mgResultBoard_PlaceMotion[i], mgResultBoard_Ranking[i].place);
        } else {
            Hu3DMotionTimeSet(obj->model[i + 1], 20.0f);
            HmfAnimBankSet((s16)mgResultBoard_PlaceMotion[i], rand8() & 3);
        }
    }
    HuMemMemoryFreePerm(mdl);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    mgResultBoard_PlaceInit();
    omPrcSetDestructor(0, mgResultBoard_PlaceKill);
    while (mgResultBoard_StartF == 0) {
        HuPrcVSleep();
    }
    mgResultBoard_PlaceStart((s32)obj);
    mgResultBoard_PlaceFunc = mgResultBoard_PlaceUpdate;
    while (TRUE) {
        mgResultBoard_PlaceFunc(obj);
        HuPrcVSleep();
    }
}

// Run the place turns.
void mgResultBoard_PlaceUpdate(omObjData *arg0) {
    mgResultBoard_PlaceAnimate(arg0);
}

// Nothing to free.
void mgResultBoard_PlaceKill(void) {
}

// Reset the place pairs.
void mgResultBoard_PlaceInit(void) {
    s8 i;

    for (i = 0; i < 4; i++) {
        mgResultBoard_PlaceCell[i].state = 0;
        mgResultBoard_PlaceCell[i].value = 0;
        mgResultBoard_PlaceCell[i].nextValue = -1;
        mgResultBoard_PlaceCell[i].front = i;
        mgResultBoard_PlaceCell[i].back = i + 4;
        mgResultBoard_PlaceCell[i].gainF = 0;
    }
}

// Put each row's place in place.
void mgResultBoard_PlaceStart(s32 arg0) {
    s8 i;

    for (i = 0; i < 4; i++) {
        mgResultBoard_PlaceSet(arg0, i, mgResultBoard_Ranking[i].place);
    }
}

// Set a row's place without turning.
s32 mgResultBoard_PlaceSet(s32 unused, s8 index, s8 value) {
    mgResultBoard_PlaceCell[index].value = value;
    mgResultBoard_PlaceCell[index].nextValue = -1;
    mgResultBoard_PlaceCell[index].state = 0;
    return 1;
}

extern f32 mgResultBoard_Speed;

// Advance the place pairs.
void mgResultBoard_PlaceAnimate(omObjData *obj) {
    s16 model;
    s16 a;
    s16 b;
    s16 tmp;
    f32 cur;
    f32 len;
    s8 i;

    for (i = 0; i < 4; i++) {
        b = mgResultBoard_PlaceCell[i].back;
        a = mgResultBoard_PlaceCell[i].front;
        model = obj->model[a + 1];
        cur = HmfModelData[model].unk40;
        len = D_800CCF58_main[HmfModelData[model].unk02].unk02;
        switch ((s8)mgResultBoard_PlaceCell[i].state) {
            case 1:
                if (a >= 0) {
                    Hu3DMotionAttrChange(model, 1, 0);
                    Hu3DModelAttrChange(obj->model[a + 1], 4, 0);
                    Hu3DMotionSpeedSet(obj->model[a + 1], mgResultBoard_Speed);
                }
                if (b >= 0) {
                    Hu3DMotionAttrChange(obj->model[b + 1], 1, 0);
                    Hu3DModelAttrChange(obj->model[b + 1], 4, 0);
                    Hu3DMotionSpeedSet(obj->model[b + 1], mgResultBoard_Speed);
                }
                if (mgResultBoard_PlaceCell[i].nextValue >= 0) {
                    if (cur >= len) {
                        HmfAnimBankSet((s16)mgResultBoard_PlaceMotion[b], mgResultBoard_PlaceCell[i].nextValue);
                        mgResultBoard_PlaceCell[i].value = mgResultBoard_PlaceCell[i].nextValue;
                        mgResultBoard_PlaceCell[i].nextValue = -1;
                        if (a >= 0) {
                            Hu3DMotionTimeSet(obj->model[a + 1], 0.0f);
                        }
                        if (b >= 0) {
                            Hu3DMotionTimeSet(obj->model[b + 1], 20.0f);
                        }
                        tmp = mgResultBoard_PlaceCell[i].front;
                        mgResultBoard_PlaceCell[i].front = mgResultBoard_PlaceCell[i].back;
                        mgResultBoard_PlaceCell[i].back = tmp;
                    }
                    break;
                }
                mgResultBoard_PlaceCell[i].state = 0;
            case 0:
                if (cur >= len) {
                    if (b >= 0) {
                        Hu3DMotionTimeSet(obj->model[b + 1], 20.0f);
                        Hu3DMotionAttrChange(obj->model[b + 1], 1, 1);
                        Hu3DModelAttrChange(obj->model[b + 1], 4, 4);
                    }
                    if (a >= 0) {
                        HmfAnimBankSet((s16)mgResultBoard_PlaceMotion[a], mgResultBoard_PlaceCell[i].value);
                        Hu3DMotionTimeSet(obj->model[a + 1], len);
                        Hu3DMotionAttrChange(obj->model[a + 1], 1, 1);
                    }
                }
                break;
        }
    }
}

// Turn a row's place to a new one. Returns 0 while still turning.
s32 mgResultBoard_PlaceTurn(omObjData *arg0, s8 arg1, s8 arg2) {
    if (mgResultBoard_PlaceCell[arg1].nextValue >= 0) {
        return 0;
    }

    mgResultBoard_PlaceCell[arg1].nextValue = arg2;

    if (mgResultBoard_PlaceCell[arg1].back >= 0) {
        Hu3DModelAttrChange(arg0->model[mgResultBoard_PlaceCell[arg1].back + 1], 4, 0);
    }

    mgResultBoard_PlaceCell[arg1].state = 1;
    return 1;
}
