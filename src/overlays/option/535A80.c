#include "common.h"
#include "option.h"

typedef struct OptWinRect {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 w;
    /* 0x0C */ f32 h;
} OptWinRect; // sizeof 0x10
typedef struct OptRecPageMsgs {
    s32 v[6];
} OptRecPageMsgs;
extern s32 option_DuelWinsChrs[8];
extern OptWinRect option_DuelWinsWinRects[6];
extern const OptRecPageMsgs option_DuelWinsMesIds;
s32 option_StickButtonsGet(s32 pad);
extern u8 SLCommonBuf;
extern Vec option_Screen1ViewPos1;
extern Vec option_Screen1ViewTarget1;
extern Vec option_Screen1ViewPos2;
extern Vec option_Screen1ViewTarget2;
extern Vec option_Screen1ViewPos3;
extern Vec option_Screen1ViewTarget3;
extern Vec option_Screen1ViewPos4;
extern Vec option_Screen1ViewTarget4;
extern const Vec option_Screen1StartPos;
extern const Vec option_Screen1StartTarget;
extern const Vec option_Screen1Up;
extern const Vec option_Screen1Point1;
extern const Vec option_Screen1Point2;
extern const Vec option_Screen1Point3;
extern const Vec option_Screen1Point4;
extern const Vec option_Screen1Point5;
extern const Vec option_Screen1Point6;
extern const Vec option_Screen1Point7;
extern const Vec option_Screen1Point8;
extern const Vec option_Screen1Point9;
extern const Vec option_Screen1Point10;
extern const Vec option_Screen1Point11;
void option_CameraRotate(Vec *, Vec *, Vec *);
omObjData *option_CameraEaseStart(Vec *, Vec *, s32);
u32 option_HallMenuRun(void);
void option_FollowStart(s32, s32);
void option_HallSceneCreate(void);
void option_SceneModelMotionShift(s32, s32, s32, s32, u16);
typedef struct OptRecKinds {
    u8 v[10];
} OptRecKinds;
typedef struct OptRecGames {
    s8 v[10];
} OptRecGames;
typedef struct OptRecMsgs {
    s32 v[10];
} OptRecMsgs;
extern OptRecKinds option_RecordKinds;
extern OptRecGames option_RecordGames;
extern const OptRecMsgs option_RecordMesIds;
u16 GWMgRecordGet(s16);
void espScaleSet(u16, f32, f32);
typedef struct OptionObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 arg;
} OptionObjCtl;
extern OptionObjCtl option_Voice;
void option_HallStart(void);
void option_SoundRoomStart(void);
void option_RecordRoomStart(void);
void option_FollowInit(void);
void espDispOn(u16);
void espDispOff(u16);
void HuWinDispOn(s16);
void HuWinDispOff(s16);
void espPriSet(u16, s32);
void espPosSet(u16, s16, s16);
void espAnimTypeSet(u16, s32);
void espAnimFrameSet(u16, s32, s32);
omObjData *option_CameraPanStart(Vec *pos, Vec *target, s32 time);
extern s32 option_RumbleTimer;
void option_RumbleUpdate(omObjData *);
extern Process *option_MainProcess;
void option_HallProc(void);
void option_SoundRoomProc(void);
void option_RecordRoomProc(void);
typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C
extern OptionObjSlot option_FollowObjs[2];
typedef struct OptionFollow {
    /* 0x00 */ Vec unk00;
    /* 0x0C */ Vec unk0C;
    /* 0x18 */ Vec pos;
    /* 0x24 */ s32 model;
    /* 0x28 */ omObjData *obj; // same as option_FollowObjs[].obj
} OptionFollow;             // sizeof 0x2C
extern OptionFollow option_Follow[2];
typedef struct OptionCursorHome {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 unused;
    /* 0x0C */ s32 counter;
} OptionCursorHome;
extern OptionCursorHome option_CursorBobState;
void option_SoundRoomCursorPosGet(s32, s32 *, s32 *);
void option_CursorBob(s32);
s32 HuSndSeStateGet(s32);
void option_VoiceWait(omObjData *);
s32 option_HelpWinChoiceWait(s32 slot);
s32 option_CameraGet(Vec *, Vec *, Vec *);
void option_CameraFovSet(f32 fov);
s32 option_CameraGet(Vec *pos, Vec *at, Vec *up);
void option_CameraRotate(Vec *pos, Vec *at, Vec *up);
void option_CameraMoveStop(void);
omObjData *option_CameraEaseStart(Vec *pos, Vec *target, s32 time);
omObjData *option_CameraArcStartA(Vec *pos, Vec *target, s32 time);
omObjData *option_CameraSwingStartA(Vec *pos, Vec *target, s32 time);

const OptRecMsgs option_RecordMesIds = { { 17665, 17666, 17667, 17668, 17669, 17670, 17671, 17672, 17673, 17674 } };

const char option_RecordFormat3[] = "%3d";
const char option_RecordFormat1[] = "%d";
const char option_RecordFormat2[] = "%2d";
const char option_RecordFormat4[] = "%4d";

// Show the list of mini-game records until A or B is pressed.
void option_MgRecordShow(s32 dataNum, s16 x, s16 centerY) {
    s16 win[10];
    u8 buf0[32];
    u8 buf1[32];
    u8 buf2[32];
    OptRecKinds kinds = option_RecordKinds;
    OptRecGames games = option_RecordGames;
    OptRecMsgs msgs = option_RecordMesIds;
    s16 spr;
    s16 esp;
    s16 cur;
    s16 rec;
    s16 g;
    s32 y;
    s16 y2;
    s16 i;
    s16 j;
    f32 f;
    f32 s;

    HuPrcSleep(3);
    spr = espFileLoad(dataNum);
    esp = InitEspriteSlot(spr, 0, 1);
    espPosSet(esp, x, centerY);
    espPriSet(esp, 0x8000);
    espScaleSet(esp, 0.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        y = i * 14 - 71;
        win[i] = HuWinPortraitCreate(-1, x - 104, centerY + y, 0xD5, 0x14, 0);
        HuWinBGTPLvlSet(win[i], 0);
    }
    cur = HuWinPortraitCreate(-1, 0, 0, 0xD2, 0xE, 1);
    HuWinBGColSet(cur, 0xFF, 0xFF, 0xFF);
    HuAudFXPlay(0x2E7);
    for (i = 1; i < 11; i++) {
        f = i;
        s = cosdf(f * 36.0f) * 0.5f + 0.5f;
        espScaleSet(esp, s, sindf(f * 9.0f));
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        rec = GWMgRecordGet(kinds.v[i]);
        if (rec < 0) {
            rec = 0;
        }
        switch (kinds.v[i]) {
            case 0:
                sprintf((char *)buf0, option_RecordFormat3, rec);
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                break;
            case 1:
            case 2:
            case 5:
            case 6:
            case 7:
                sprintf((char *)buf0, option_RecordFormat1, (s16)(rec / 3600));
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                rec = rec % 3600;
                sprintf((char *)buf1, option_RecordFormat2, (s16)(rec / 60));
                if (buf1[0] == ' ') {
                    buf1[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf1, 1);
                sprintf((char *)buf2, option_RecordFormat2, (s16)((s16)(rec % 60) / 60.0f * 100.0f));
                if (buf2[0] == ' ') {
                    buf2[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf2, 2);
                break;
            case 4:
                sprintf((char *)buf0, option_RecordFormat3, (s16)(rec / 100));
                g = rec % 100;
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                sprintf((char *)buf1, option_RecordFormat2, g);
                if (buf1[0] == ' ') {
                    buf1[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf1, 1);
                break;
            case 3:
            case 9:
                sprintf((char *)buf0, option_RecordFormat1, (s16)(rec / 1800));
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                rec = rec % 1800;
                sprintf((char *)buf1, option_RecordFormat2, (s16)(rec / 30));
                if (buf1[0] == ' ') {
                    buf1[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf1, 1);
                sprintf((char *)buf2, option_RecordFormat2, (s16)((s16)(rec % 30) * 0.033333335f * 99.0f));
                if (buf2[0] == ' ') {
                    buf2[0] = '0';
                }
                HuWinInsertMesSet(win[i], (u32)buf2, 2);
                break;
            case 8:
                sprintf((char *)buf0, option_RecordFormat4, rec);
                HuWinInsertMesSet(win[i], (u32)buf0, 0);
                break;
        }
        HuWinDispOn(win[i]);
        rec = games.v[i] - 1;
        if (rec == 70 && _CheckFlag(0x2B)) {
            HuWinMesSet(win[i], msgs.v[i], -1, -1);
        } else if (rec >= 0 && GWMgUnlockCheck(rec)) {
            HuWinMesSet(win[i], msgs.v[i], -1, -1);
        } else if (rec == -1 && _CheckFlag(0x1E)) {
            HuWinMesSet(win[i], msgs.v[i], -1, -1);
        } else if (rec == -2 && _CheckFlag(0x1F)) {
            HuWinMesSet(win[i], msgs.v[i], -1, -1);
        } else {
            HuWinMesSet(win[i], 0x4500, -1, -1);
        }
        HuWinPosSet(cur, x, centerY + (y2 = i * 14 - 62));
        HuWinDispOn(cur);
        HuAudFXPlay(0x2E8);
        for (j = 1; j < 4; j++) {
            HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
            HuPrcVSleep();
        }
    }
    HuWinKill(cur);
    do {
        HuPrcVSleep();
    } while (!(HuPadBtnDown[0] & 0xC000));
    for (i = 0; i < 10; i++) {
        HuWinDispOff(win[i]);
    }
    HuAudFXPlay(0x2E9);
    for (i = 1; i < 11; i++) {
        s = 1.0f - sindf(i * 9.0f);
        espScaleSet(esp, s, s);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        HuWinKill(win[i]);
    }
    espKill(esp);
    HuSprKill(spr);
}

// Start the hall, the first screen.
void option_HallStart(void) {
    option_TablesInit();
    option_SceneStateInit();
    option_MainProcess = omAddPrcObj(option_HallProc, 0x5000, 0x2000, 0);
}

// Start the sound room.
void option_SoundRoomStart(void) {
    option_TablesInit();
    option_SceneStateInit();
    option_MainProcess = omAddPrcObj(option_SoundRoomProc, 0x5000, 0x2000, 0);
}

// Start the records room.
void option_RecordRoomStart(void) {
    option_TablesInit();
    option_SceneStateInit();
    option_MainProcess = omAddPrcObj(option_RecordRoomProc, 0x5000, 0x2000, 0);
}

// Clear the menu tables and the sound state.
void option_TablesInit(void) {
    option_FollowInit();
    option_VoiceClear();
}

const Vec option_Screen1StartPos = { 0.0f, 271.19f, 1191.11f };

const Vec option_Screen1StartTarget = { 0.0f, 228.72f, -550.0f };

const Vec option_Screen1Up = { 0.0f, 1.0f, 0.0f };

const Vec option_Screen1Point1 = { 0.0f, 271.19f, 350.0f };

const Vec option_Screen1Point2 = { -535.0f, 228.72f, -550.0f };

const Vec option_Screen1Point3 = { 0.0f, 228.72f, 350.0f };

const Vec option_Screen1Point4 = { -160.0f, 228.72f, 50.0f };

const Vec option_Screen1Point5 = { 450.0f, 228.72f, 1191.11f };

const Vec option_Screen1Point6 = { 535.0f, 228.72f, -550.0f };

const Vec option_Screen1Point7 = { 160.0f, 228.72f, 50.0f };

const Vec option_Screen1Point8 = { -450.0f, 228.72f, 1191.11f };

const Vec option_Screen1Point9 = { 0.0f, 410.0f, -550.0f };

const Vec option_Screen1Point10 = { 0.0f, 228.72f, 50.0f };

const Vec option_Screen1Point11 = { 0.0f, 228.72f, 1191.11f };

// Run the hall: bring the camera in from wherever the player came from, then go on to the room
// behind the chosen door, or leave.
void option_HallProc(void) {
    Vec pos;
    Vec target;
    Vec v38, v48, v58;
    Vec v68, v78, v88, v98, vA8, vB8, vC8;
    Vec vD8, vE8, vF8, v108, v118, v128, v138;
    Vec v148, v158, v168, v178, v188, v198, v1A8, v1B8, v1C8;
    Vec v1D8, v1E8;
    u32 sel;
    u32 ret;

    ret = 1;
    Hu3DBGColorSet(0, 0x40, 0x40);
    option_HallSceneCreate();
    option_FollowStart(0, 9);
    option_FollowStart(1, 10);
    switch (omovlevtno) {
        case 0:
            HuAudSubSeqPlay(7);
            WipeCreateIn(11, 16);
            pos = option_Screen1StartPos;
            target = option_Screen1StartTarget;
            v38 = option_Screen1Up;
            option_CameraRotate(&pos, &target, &v38);
            v48 = option_Screen1Point1;
            v58 = option_Screen1StartTarget;
            option_CameraEaseStart(&v48, &v58, 45);
            HuPrcSleep(45);
            break;
        case 1:
            HuAudSubSeqPlay(7);
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateIn(11, 16);
            v68 = option_Screen1Point2;
            v78 = option_Screen1Point3;
            v88 = option_Screen1Up;
            option_CameraRotate(&v68, &v78, &v88);
            v98 = option_Screen1Point4;
            vA8 = option_Screen1Point5;
            option_CameraSwingStartA(&v98, &vA8, 46);
            HuPrcSleep(46);
            vB8 = option_Screen1Point1;
            vC8 = option_Screen1StartTarget;
            option_CameraArcStartA(&vB8, &vC8, 45);
            HuPrcSleep(45);
            break;
        case 2:
            HuAudSubSeqPlay(7);
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateIn(11, 16);
            vD8 = option_Screen1Point6;
            vE8 = option_Screen1Point3;
            vF8 = option_Screen1Up;
            option_CameraRotate(&vD8, &vE8, &vF8);
            v108 = option_Screen1Point7;
            v118 = option_Screen1Point8;
            option_CameraSwingStartA(&v108, &v118, 46);
            HuPrcSleep(46);
            v128 = option_Screen1Point1;
            v138 = option_Screen1StartTarget;
            option_CameraArcStartA(&v128, &v138, 45);
            HuPrcSleep(45);
            break;
        case 3:
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateIn(11, 16);
            v148 = option_Screen1Point9;
            v158 = option_Screen1Point3;
            v168 = option_Screen1Up;
            option_CameraRotate(&v148, &v158, &v168);
            v178 = option_Screen1Point10;
            v188 = option_Screen1Point3;
            option_CameraPanStart(&v178, &v188, 50);
            HuPrcSleep(50);
            v198 = option_Screen1Point3;
            v1A8 = option_Screen1Point11;
            option_CameraEaseStart(&v198, &v1A8, 25);
            HuPrcSleep(25);
            v1B8 = option_Screen1Point3;
            v1C8 = option_Screen1StartTarget;
            option_CameraArcStartA(&v1B8, &v1C8, 35);
            HuPrcSleep(35);
            break;
        default:
            HuAudSubSeqPlay(7);
            WipeCreateIn(11, 16);
            v1D8 = option_Screen1StartPos;
            v1E8 = option_Screen1StartTarget;
            option_CameraArcStartA(&v1D8, &v1E8, 45);
            HuPrcSleep(16);
            break;
    }
    sel = option_HallMenuRun();
    option_CursorDispOff(0);
    switch (sel) {
        case 0:
            HuVecCopy3F(&pos, &option_Screen1ViewPos1);
            pos.y += 20.0f;
            HuVecCopy3F(&target, &option_Screen1ViewTarget1);
            target.y += 20.0f;
            HuAudFXPlay(0x2EB);
            option_SceneModelAttrSet(0, 0);
            option_SceneModelFrameSet(0, 0);
            option_SceneModelMotionWait(0);
            option_CameraPanStart(&pos, &target, 20);
            option_RumbleStart();
            WipeCreateOut(11, 20);
            HuPrcSleep(20);
            break;
        case 1:
            HuVecCopy3F(&pos, &option_Screen1ViewPos2);
            pos.z += 200.0f;
            HuVecCopy3F(&target, &option_Screen1ViewTarget2);
            option_SceneModelMotionShift(9, 12, 0, 8, 0);
            HuAudFXPlay(0x2EB);
            option_SceneModelMotionChange(0, 6, 0);
            option_SceneModelMotionWait(0);
            pos.z -= 200.0f;
            target.z -= 200.0f;
            option_CameraPanStart(&pos, &target, 20);
            option_RumbleStart();
            WipeCreateOut(11, 20);
            HuAudSeqFadeOut(20);
            HuPrcSleep(20);
            break;
        case 2:
            HuVecCopy3F(&pos, &option_Screen1ViewPos3);
            pos.z += 200.0f;
            HuVecCopy3F(&target, &option_Screen1ViewTarget3);
            option_SceneModelMotionShift(10, 11, 0, 8, 0);
            HuAudFXPlay(0x2EB);
            option_SceneModelMotionChange(0, 7, 0);
            option_SceneModelFrameSet(0, 0);
            option_SceneModelMotionWait(0);
            pos.z -= 200.0f;
            target.z -= 200.0f;
            option_CameraPanStart(&pos, &target, 20);
            option_RumbleStart();
            WipeCreateOut(11, 20);
            HuAudSeqFadeOut(20);
            HuPrcSleep(20);
            break;
        case 3:
        case 4:
            HuVecCopy3F(&pos, &option_Screen1ViewPos4);
            HuVecCopy3F(&target, &option_Screen1ViewTarget4);
            option_CameraPanStart(&pos, &target, 30);
            HuPrcSleep(20);
            option_CameraMoveStop();
            HuAudFXPlay(0x2E1);
            option_SceneModelAttrSet(1, 0);
            option_SceneModelFrameSet(1, 0);
            option_SceneModelMotionWait(1);
            option_CameraPanStart(&pos, &target, 20);
            option_RumbleStart();
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(11, 20);
            HuAudSeqFadeOut(20);
            HuPrcSleep(20);
            break;
        case 9:
        default:
            sel = 9;
            break;
    }
    ret = sel;
    option_FollowKill();
    option_HallSceneKill();
    HuWinAllKill();
    omOvlKill();
    switch (ret) {
        case 0:
            omOvlHisChg(0, 0x7B, 3, 0x91);
            omOvlCallEx(0x7B, 6, 0x91);
            break;
        case 1:
            omOvlGotoEx(0x7B, 4, 0x91);
            break;
        case 2:
            omOvlGotoEx(0x7B, 5, 0x91);
            break;
        case 3:
            omOvlReturnEx(1);
            omOvlHisChg(0, 0x77, 3, 0x91);
            break;
        case 9:
        default:
            omOvlReturnEx(1);
            break;
    }
    omDelPrcObj(option_MainProcess);
    while (1) {
        HuPrcVSleep();
    }
}

s32 HuModeSelIntroShownGet(void);
void HuModeSelIntroShownSet(s32);
void option_HallCursorSet(s32, s32);
s32 option_StickButtonsGet(s32);
s32 option_HallDoorExec(s32, s32);
s32 option_HallMove(s32, s32);
omObjData *option_CameraArcStartA(Vec *, Vec *, s32);
void option_ScreenPosGet(f32, f32, f32, s32 *, s32 *);
extern Vec option_SoundMenuMesIds[];

// Let the player look around the hall and return the door they chose.
u32 option_HallMenuRun(void) {
    Vec pos;
    s32 x;
    s32 y;
    s32 btn;
    s32 sel;
    s32 ret;
    Vec *p;

    sel = 0;
    if (HuModeSelIntroShownGet() != 0) {
        HuModeSelIntroShownSet(1);
        option_HelpWinCreate(0, 0x4E00);
        option_HelpWinMesWait(0);
        option_HelpWinMesSet(0, 0x4E02);
    } else {
        option_HelpWinCreate(0, 0x4E02);
    }
    option_CursorDispOn(0);
    option_HallCursorSet(sel, 0);
    p = option_SoundMenuMesIds;
    while (TRUE) {
        btn = HuPadBtnDown[0];
        btn |= option_StickButtonsGet(0);
        if (btn & 0x8000) {
            ret = option_HallDoorExec(sel, btn);
            if (ret != -1) {
                sel = ret;
                break;
            }
        } else if (btn & 0xF00) {
            sel = option_HallMove(sel, btn);
        } else if (btn & 0x4000) {
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            if (sel == 2) {
                goto copy;
            }
            if (sel < 3) {
                if (sel >= 0) {
                copy:
                    HuVecCopy3F(&pos, p);
                    option_CameraArcStartA(p - 1, &pos, 30);
                    HuPrcSleep(30);
                }
            }
            sel = 3;
            option_ScreenPosGet(0.0f, 100.0f, 1275.0f, &x, &y);
            option_SprPosSetB(0, x, y);
            option_HelpWinDispOn(0);
            option_HelpWinMesSet(0, 0x4E03);
            option_CursorDispOn(0);
        }
        HuPrcVSleep();
    }
    option_HelpWinKill(0);
    return sel;
}

// Put a cursor somewhere and remember the place.
void option_CursorHomeSet(s32 slot, s32 x, s32 y) {
    option_CursorBobState.x = x;
    option_CursorBobState.y = y;
    option_SprPosSetB(slot, 0xA0, y);
}

// Put the cursor back on its place. A frame counter runs here but nothing moves with it.
void option_CursorBob(s32 slot) {
    if (++option_CursorBobState.counter >= 21) {
        option_CursorBobState.counter = 0;
    }
    option_CursorBobState.unused = 0;
    option_SprPosSetB(slot, option_CursorBobState.x, option_CursorBobState.y);
}

// Get the screen position of a point for a given camera.
void option_ProjectPoint(Vec *eye, Vec *at, Vec *up, f32 fov, Vec *p, f32 *sx, f32 *sy) {
    f32 m[4][4];
    f32 a;
    f32 b;
    f32 dz;
    f32 s;
    f32 cx;
    f32 cy;
    f32 cz;

    HuMtxLookAtF(m, eye->x, eye->y, eye->z, at->x, at->y, at->z, up->x, up->y, up->z);
    a = p->x;
    b = p->y;
    dz = p->z;
    a -= eye->x;
    b -= eye->y;
    dz -= eye->z;
    cx = a * m[0][0] + b * m[1][0] + dz * m[2][0];
    cy = a * m[0][1] + b * m[1][1] + dz * m[2][1];
    cz = a * m[0][2] + b * m[1][2] + dz * m[2][2];
    fov = fov / 2.0f;
    b = sindf(fov);
    a = b / cosdf(fov) * cz * 1.3333334f;
    s = sindf(fov);
    b = s / cosdf(fov) * cz;
    *sx = cx * (160.0f / -a) + 160.0f;
    *sy = cy * (120.0f / b) + 120.0f;
}

void option_ProjectPoint(Vec *, Vec *, Vec *, f32, Vec *, f32 *, f32 *);

// Get the screen position of a point for the game camera.
void option_ScreenPosGet(f32 x, f32 y, f32 z, s32 *outX, s32 *outY) {
    Vec pos;
    f32 sx;
    f32 sy;
    HuCamera *cam;

    cam = gCameraList;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    option_ProjectPoint(&cam->pos, &cam->at, &cam->up, cam->fov[0], &pos, &sx, &sy);
    *outX = sx;
    *outY = sy;
}

// Get the screen position of a point for a camera given by its vectors.
void option_ScreenPosGetFrom(Vec *eye, Vec *at, Vec *up, f32 x, f32 y, f32 z, s32 *outX, s32 *outY) {
    Vec pos;
    f32 sx;
    f32 sy;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    option_ProjectPoint(eye, at, up, gCameraList->fov[0], &pos, &sx, &sy);
    *outX = sx;
    *outY = sy;
}

void option_SprPosSetB(s32, s32, s32);
// Move a sprite along a line in the scene.
void option_SprPathMove3D(s32 spr, Vec *from, Vec *to, s32 n) {
    s32 sx;
    s32 sy;
    f32 f[2];
    f32 g[2];
    f32 t;
    s32 i;

    for (i = 0; i <= n; i++) {
        option_ScreenPosGet(from->x, from->y, from->z, &sx, &sy);
        f[0] = sx;
        f[1] = sy;
        option_ScreenPosGet(to->x, to->y, to->z, &sx, &sy);
        g[0] = sx;
        g[1] = sy;
        t = (1.0f / n) * i;
        option_SprPosSetB(spr, t * (g[0] - f[0]) + f[0], t * (g[1] - f[1]) + f[1]);
        HuPrcVSleep();
    }
    option_SprPosSetB(spr, g[0], g[1]);
}

void option_SprPosSetB(s32, s32, s32);
// Slide a sprite between two screen points.
void option_SprMove(s32 spr, s32 x0, s32 y0, s32 x1, s32 y1, s32 n) {
    s32 i;
    f32 t;

    for (i = 0; i <= n; i++) {
        t = (1.0f / n) * i;
        option_SprPosSetB(spr, x0 + t * (x1 - x0), y0 + t * (y1 - y0));
        HuPrcVSleep();
    }
    option_SprPosSetB(spr, x1, y1);
}

// Get the cursor position of a menu entry.
void option_MenuCursorPosGetA(s32 mode, s32 *x, s32 *y) {
    s32 posX = 160;
    s32 posY = 120;

    switch (mode) {
        case 0:
            posX = 160;
            posY = 80;
            break;
        case 1:
        case 2:
            posX = 160;
            posY = 130;
            break;
        case 3:
        case 4:
            posX = 160;
            posY = 110;
            break;
        case 5:
            break;
    }
    *x = posX;
    *y = posY;
}

// Move the camera up to the chosen door, or ask whether to leave (-1 if the answer is no).
s32 option_HallDoorExec(s32 sel, s32 btn) {
    switch (sel) {
        case 0:
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            {
                Vec pos = { 0.0f, 430.0f, -150.0f };
                Vec at = { 0.0f, 430.0f, -550.0f };

                option_CameraEaseStart(&pos, &at, 30);
                option_SceneModelMotionShift(9, 11, 0, 8, 0);
                option_SceneModelMotionShift(10, 12, 0, 8, 0);
                HuPrcSleep(30);
            }
            break;
        case 1:
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            {
                Vec pos = { -535.0f, 128.72f, -150.0f };
                Vec at = { -535.0f, 78.72f, -550.0f };

                option_CameraEaseStart(&pos, &at, 20);
                HuPrcSleep(20);
            }
            break;
        case 2:
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            {
                Vec pos = { 535.0f, 128.72f, -150.0f };
                Vec at = { 535.0f, 78.72f, -550.0f };

                option_CameraEaseStart(&pos, &at, 20);
                HuPrcSleep(20);
            }
            break;
        case 3:
            option_CursorDispOff(0);
            option_HelpWinMesSet(0, 0x4E04);
            if (option_HelpWinChoiceWait(0)) {
                option_HelpWinMesSet(0, 0x4E03);
                option_CursorDispOn(0);
                return -1;
            }
            sel = 3;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
    }
    return sel;
}

extern Vec option_ViewItemPos1[];
extern Vec option_ViewItemPos2;
extern Vec option_ViewItemPos3;
extern Vec option_ViewItemPos4;
extern Vec option_ViewCamera1[];
extern Vec option_ViewCamera2[];
extern Vec option_ViewCamera3[];
extern Vec option_ViewCamera4[];
void option_ScreenPosGet(f32, f32, f32, s32 *, s32 *);
void option_ScreenPosGetFrom(Vec *, Vec *, Vec *, f32, f32, f32, s32 *, s32 *);

// Turn to the next door of the hall on left or right.
s32 option_HallMove(s32 state, s32 btn) {
    Vec base;
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    base = option_Screen1Up;
    switch (state) {
        case 0:
            if (btn & 0x200) {
                state = 1;
                option_CameraArcStartA(&option_ViewCamera3[0], &option_ViewCamera3[1], 7);
                option_CursorPosGet(0, &x, &y);
                option_ScreenPosGetFrom(&option_ViewCamera3[0], &option_ViewCamera3[1], &base, option_ViewItemPos2.x, option_ViewItemPos2.y, option_ViewItemPos2.z, &w, &h);
                option_SprMove(0, x, y, w, h, 7);
                option_HelpWinMesSet(0, 0x4E01);
            } else if (btn & 0x100) {
                state = 2;
                option_CameraArcStartA(&option_ViewCamera4[0], &option_ViewCamera4[1], 7);
                option_CursorPosGet(0, &x, &y);
                option_ScreenPosGetFrom(&option_ViewCamera4[0], &option_ViewCamera4[1], &base, option_ViewItemPos3.x, option_ViewItemPos3.y, option_ViewItemPos3.z, &w, &h);
                option_SprMove(0, x, y, w, h, 7);
                option_HelpWinMesSet(0, 0x4E01);
            }
            break;
        case 1:
            if (btn & 0x200) {
                state = 3;
                option_CameraArcStartA(&option_ViewCamera2[0], &option_ViewCamera2[1], 0x14);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x14);
                option_ScreenPosGet(option_ViewItemPos4.x, option_ViewItemPos4.y, option_ViewItemPos4.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_SceneModelDispOff(0);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E03);
            } else if (btn & 0x100) {
                state = 0;
                option_CameraArcStartA(&option_ViewCamera1[0], &option_ViewCamera1[1], 7);
                option_CursorPosGet(0, &x, &y);
                option_ScreenPosGetFrom(&option_ViewCamera1[0], &option_ViewCamera1[1], &base, option_ViewItemPos1[0].x, option_ViewItemPos1[0].y, option_ViewItemPos1[0].z, &w, &h);
                option_SprMove(0, x, y, w, h, 7);
                option_HelpWinMesSet(0, 0x4E02);
            }
            break;
        case 2:
            if (btn & 0x200) {
                state = 0;
                option_CameraArcStartA(&option_ViewCamera1[0], &option_ViewCamera1[1], 7);
                option_CursorPosGet(0, &x, &y);
                option_ScreenPosGetFrom(&option_ViewCamera1[0], &option_ViewCamera1[1], &base, option_ViewItemPos1[0].x, option_ViewItemPos1[0].y, option_ViewItemPos1[0].z, &w, &h);
                option_SprMove(0, x, y, w, h, 7);
                option_HelpWinMesSet(0, 0x4E02);
            } else if (btn & 0x100) {
                state = 3;
                option_CameraArcStartA(&option_ViewCamera2[0], &option_ViewCamera2[1], 0x14);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x14);
                option_ScreenPosGet(option_ViewItemPos4.x, option_ViewItemPos4.y, option_ViewItemPos4.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_SceneModelDispOff(0);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E03);
            }
            break;
        case 3:
            if (btn & 0x200) {
                state = 2;
                option_CameraArcStartA(&option_ViewCamera4[0], &option_ViewCamera4[1], 0x14);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                option_SceneModelDispOn(0);
                HuPrcSleep(0x14);
                option_ScreenPosGet(option_ViewItemPos3.x, option_ViewItemPos3.y, option_ViewItemPos3.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E01);
            } else if (btn & 0x100) {
                state = 1;
                option_CameraArcStartA(&option_ViewCamera3[0], &option_ViewCamera3[1], 0x14);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                option_SceneModelDispOn(0);
                HuPrcSleep(0x14);
                option_ScreenPosGet(option_ViewItemPos2.x, option_ViewItemPos2.y, option_ViewItemPos2.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E01);
            }
            break;
        case 4:
            break;
    }
    return state;
}

// Put the cursor on a door of the hall.
void option_HallCursorSet(s32 sel, s32 unused) {
    s32 x;
    s32 y;
    s32 i;

    i = 0;
    switch (sel) {
        case 0:
            i = 0;
            break;
        case 1:
            i = 1;
            break;
        case 2:
            i = 2;
            break;
        case 3:
            i = 3;
            break;
    }
    option_ScreenPosGet(option_ViewItemPos1[i].x, option_ViewItemPos1[i].y, option_ViewItemPos1[i].z, &x, &y);
    option_SprPosSetB(0, x, y);
}

s32 option_StickButtonsGet(s32);
s32 option_SoundRoomExec(s32, s32);
s32 option_SoundRoomMove(s32, s32);
void option_SoundRoomCursorSet(s32, s32);
extern Vec option_Menu2ViewA[];
extern Vec option_Menu2ViewB[];

// Let the player walk around the sound room and return the way out they chose.
s32 option_SoundRoomRun(void) {
    Vec pos;
    Vec at;
    s32 btn;
    s32 sel;
    s32 ret;

    sel = 0;
    option_CameraFovSet(41.539f);
    option_HelpWinCreate(0, 0x4E05);
    option_HelpWinMesWait(0);
    option_HelpWinMesSet(0, 0x4E06);
    option_CursorDispOn(0);
    option_SoundRoomCursorSet(0, 0);
    while (TRUE) {
        btn = HuPadBtnDown[0];
        btn |= option_StickButtonsGet(0);
        if (btn & 0x8000) {
            ret = option_SoundRoomExec(sel, btn);
            if (ret != -1) {
                sel = ret;
                break;
            }
        } else if (btn & 0xF00) {
            sel = option_SoundRoomMove(sel, btn);
        } else if (btn & 0x4000) {
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            switch (sel) {
                case 0:
                case 1:
                case 2:
                    sel = 4;
                    HuVecCopy3F(&pos, &option_Menu2ViewA[0]);
                    HuVecCopy3F(&at, &option_Menu2ViewA[1]);
                    option_CameraArcStartA(&pos, &at, 20);
                    HuPrcSleep(20);
                    break;
                case 3:
                    sel = 5;
                    HuVecCopy3F(&pos, &option_Menu2ViewB[0]);
                    HuVecCopy3F(&at, &option_Menu2ViewB[1]);
                    option_CameraArcStartA(&pos, &at, 20);
                    HuPrcSleep(20);
                    break;
                case 4:
                case 5:
                    break;
            }
            option_HelpWinDispOn(0);
            option_HelpWinMesSet(0, 0x4E0B);
            option_CursorDispOn(0);
        }
        option_SoundRoomCursorSet(sel, btn);
        HuPrcVSleep();
    }
    option_HelpWinKill(0);
    return sel;
}

s32 option_SoundRoomRun(void);
void option_SoundRoomSceneKill(void);
void option_RumbleStart(void);
extern Vec option_Screen2ViewPos1;
extern Vec option_Screen2ViewTarget1;
extern Vec option_Screen2ViewPos2;
extern Vec option_Screen2ViewTarget2;

// Run the sound room until the player walks out by one of its two doors.
void option_SoundRoomProc(void) {
    Vec pos;
    Vec at;
    s32 sel;
    s32 ret;

    Hu3DBGColorSet(0, 0x40, 0x40);
    option_SoundRoomSceneCreate();
    HuAudSeqPlay(0x4A);
    WipeCreateIn(11, 16);
    HuPrcSleep(16);
    sel = option_SoundRoomRun();
    option_CursorDispOff(0);
    switch (sel) {
        case 4:
            HuVecCopy3F(&pos, &option_Screen2ViewPos1);
            HuVecCopy3F(&at, &option_Screen2ViewTarget1);
            pos.z -= 200.0f;
            option_CameraPanStart(&pos, &at, 20);
            HuPrcSleep(20);
            HuAudFXPlay(0x2EB);
            option_SceneModelAttrSet(1, 0);
            option_SceneModelFrameSet(1, 0);
            option_SceneModelMotionWait(1);
            pos.z += 200.0f;
            option_CameraPanStart(&pos, &at, 20);
        case 0:
        case 1:
        case 2:
        case 3:
            ret = sel;
            option_RumbleStart();
            WipeColorSet(255, 255, 255);
            WipeCreateOut(11, 20);
            HuAudSeqFadeOut(20);
            HuPrcSleep(20);
            break;
        case 5:
            HuVecCopy3F(&pos, &option_Screen2ViewPos2);
            HuVecCopy3F(&at, &option_Screen2ViewTarget2);
            pos.z -= 200.0f;
            option_CameraPanStart(&pos, &at, 20);
            HuPrcSleep(20);
            HuAudFXPlay(0x2EB);
            option_SceneModelAttrSet(1, 0);
            option_SceneModelMotionChange(1, 12, 0);
            option_SceneModelFrameSet(1, 0);
            option_SceneModelMotionWait(1);
            pos.z += 200.0f;
            option_CameraPanStart(&pos, &at, 20);
            ret = sel;
            option_RumbleStart();
            WipeColorSet(255, 255, 255);
            WipeCreateOut(11, 20);
            HuAudSeqFadeOut(20);
            HuPrcSleep(20);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            sel = 9;
            break;
    }
    ret = sel;
    option_SoundRoomSceneKill();
    HuWinAllKill();
    omOvlKill();
    switch (ret) {
        case 4:
            omOvlGotoEx(0x7B, 1, 0x91);
            break;
        case 5:
            omOvlGotoEx(0x7B, 2, 0x91);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            omOvlReturnEx(1);
            break;
    }
    omDelPrcObj(option_MainProcess);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Get the cursor position of a thing in the sound room.
void option_SoundRoomCursorPosGet(s32 mode, s32 *x, s32 *y) {
    s32 posX = 160;
    s32 posY = 120;

    switch (mode) {
        case 0:
            if (!(SLCommonBuf & 1)) {
                posX = 224;
                posY = 56;
            } else {
                posX = 184;
                posY = 56;
            }
            break;
        case 1:
        case 2:
            posX = 160;
            posY = 130;
            break;
        case 3:
        case 4:
            posX = 160;
            posY = 130;
            break;
        case 5:
            posX = 160;
            posY = 130;
            break;
        case 6:
            break;
    }
    *x = posX;
    *y = posY;
}

extern Vec option_RoomViews[];
void option_SprMove(s32, s32, s32, s32, s32, s32);
void option_CursorPosGet(s32 slot, s32 *x, s32 *y);
void option_HelpWinMesSet(s32 slot, u32 mesNum);
void option_SceneModelDispOn(s32 slot);
void option_SceneModelDispOff(s32 slot);
void option_CursorDispOff(s32 slot);
void option_HelpWinDispOff(s32 slot);
void option_CursorDispOn(s32 slot);
void option_HelpWinDispOn(s32 slot);

// Move to the next thing in the sound room on left or right.
s32 option_SoundRoomMove(s32 mode, s32 btn) {
    Vec pos;
    Vec at;
    s32 x;
    s32 y;
    s32 tx;
    s32 ty;
    Vec *p;

    switch (mode) {
        case 0:
            if (btn & 0x200) {
                mode = 2;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[4]);
                HuVecCopy3F(&at, &p[5]);
                option_CameraArcStartA(&pos, &at, 8);
                option_SceneModelDispOff(6);
                option_SceneModelDispOff(7);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(2, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 8);
                option_HelpWinMesSet(0, 0x4E0A);
            } else if (btn & 0x100) {
                mode = 3;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[6]);
                HuVecCopy3F(&at, &p[7]);
                option_CameraArcStartA(&pos, &at, 8);
                option_SceneModelDispOff(6);
                option_SceneModelDispOff(7);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(3, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 8);
                option_HelpWinMesSet(0, 0x4E09);
            }
            break;
        case 2:
            if (btn & 0x200) {
                mode = 4;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[8]);
                HuVecCopy3F(&at, &p[9]);
                option_CameraArcStartA(&pos, &at, 20);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(4, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 20);
                HuPrcSleep(12);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E0B);
            } else if (btn & 0x100) {
                mode = 0;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[0]);
                HuVecCopy3F(&at, &p[1]);
                option_CameraArcStartA(&pos, &at, 8);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(0, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 8);
                option_HelpWinMesSet(0, 0x4E06);
                option_SceneModelDispOn(6);
                option_SceneModelDispOn(7);
            }
            break;
        case 3:
            if (btn & 0x200) {
                mode = 0;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[0]);
                HuVecCopy3F(&at, &p[1]);
                option_CameraArcStartA(&pos, &at, 8);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(0, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 8);
                option_HelpWinMesSet(0, 0x4E06);
                option_SceneModelDispOn(6);
                option_SceneModelDispOn(7);
            } else if (btn & 0x100) {
                mode = 5;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[10]);
                HuVecCopy3F(&at, &p[11]);
                option_CameraArcStartA(&pos, &at, 20);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(5, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 20);
                HuPrcSleep(12);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E0B);
            }
            break;
        case 4:
            if (btn & 0x200) {
                mode = 5;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[10]);
                HuVecCopy3F(&at, &p[11]);
                option_CameraArcStartA(&pos, &at, 8);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(5, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 8);
                option_HelpWinMesSet(0, 0x4E0B);
            } else if (btn & 0x100) {
                mode = 2;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[4]);
                HuVecCopy3F(&at, &p[5]);
                option_CameraArcStartA(&pos, &at, 20);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(2, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 20);
                HuPrcSleep(12);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E0A);
            }
            break;
        case 5:
            if (btn & 0x200) {
                mode = 3;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[6]);
                HuVecCopy3F(&at, &p[7]);
                option_CameraArcStartA(&pos, &at, 20);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(3, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 20);
                HuPrcSleep(12);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E09);
            } else if (btn & 0x100) {
                mode = 4;
                p = option_RoomViews;
                HuVecCopy3F(&pos, &p[8]);
                HuVecCopy3F(&at, &p[9]);
                option_CameraArcStartA(&pos, &at, 8);
                option_CursorPosGet(0, &x, &y);
                option_SoundRoomCursorPosGet(4, &tx, &ty);
                option_SprMove(0, x, y, tx, ty, 8);
                option_HelpWinMesSet(0, 0x4E0B);
            }
            break;
    }
    return mode;
}

void RepeatVibrator(s32, s32, s32, s32);
void SLWriteCommonBlock(void);
s16 option_SceneModelIdGet(s32);
void option_VoiceTestRun(void);
void option_MusicTestRun(void);
extern Vec option_RoomItemView1[2];
extern Vec option_RoomItemView2[2];
extern Vec option_RoomItemView3[2];
extern Vec option_RoomItemView4[2];

// Use what the cursor is on: the sound setting (probably stereo or mono), the voice test, the
// music test or a way out. Returns -1 to stay in the room.
s32 option_SoundRoomExec(s32 item, s32 btn) {
    s32 ret = -1;
    s32 sel;
    s16 model;
    u8 *flag;

    switch ((u32)item) {
        case 0: {
            Vec cam[2] = { { 0.0f, 264.899994f, 164.269989f }, { 0.0f, 184.599991f, -138.699997f } };
            option_SceneModelDispOff(6);
            option_SceneModelDispOff(7);
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            option_CameraPanStart(&cam[0], &cam[1], 8);
            HuPrcSleep(8);
            option_HelpWinKill(0);
            do {
                flag = &SLCommonBuf;
                if (!(*flag & 1)) {
                    option_HelpWinCreate(0, 0x4E07);
                    option_HelpWinMesSet(0, 0x4E07);
                    sel = option_HelpWinChoiceWait(0);
                    if (sel == 0) {
                        option_CursorDispOff(0);
                        HuPrcVSleep();
                        *flag |= 1;
                        HuSndMonoSet(1);
                        RepeatVibrator(0, 5, 0, 5);
                        SLWriteCommonBlock();
                        option_HelpWinDispOff(0);
                        option_HelpWinKill(0);
                        option_SceneModelMotionShift(8, 0xB, 0, 8, 0);
                        option_SceneModelMotionAttrReset(0x15, 1);
                        option_SceneModelFrameSet(0x15, 0);
                        option_SceneModelMotionWait(8);
                        option_SceneModelMotionShift(8, 0xA, 0, 8, 2);
                        option_SceneModelMotionAttrReset(4, 7);
                        option_SceneModelMotionWait(4);
                        option_SceneModelMotionChange(4, 0x11, 0);
                        option_SceneModelFrameSet(4, 0x28);
                        option_SceneModelAttrSet(4, 4);
                        HuAudFXPlay(0x2F5);
                        option_SceneModelMotionChange(5, 0x13, 0);
                        option_SceneModelMotionAttrReset(5, 7);
                        option_SceneModelFrameSet(5, 0);
                        option_SceneModelMotionWait(5);
                        option_SceneModelMotionChange(5, 0x14, 2);
                        option_SceneModelAttrSet(5, 2);
                    }
                } else {
                    option_HelpWinCreate(0, 0x4E08);
                    option_HelpWinMesSet(0, 0x4E08);
                    sel = option_HelpWinChoiceWait(0);
                    if (sel == 0) {
                        option_CursorDispOff(0);
                        HuPrcVSleep();
                        *flag &= 0xFE;
                        HuSndMonoSet(0);
                        RepeatVibrator(0, 5, 0, 5);
                        SLWriteCommonBlock();
                        option_HelpWinKill(0);
                        option_SceneModelMotionShift(8, 0xB, 0, 2, 0);
                        option_SceneModelMotionAttrReset(0x15, 1);
                        option_SceneModelFrameSet(0x15, 0);
                        option_SceneModelMotionWait(8);
                        option_SceneModelMotionShift(8, 0xA, 0, 8, 2);
                        option_SceneModelMotionAttrReset(5, 7);
                        option_SceneModelMotionWait(5);
                        option_SceneModelMotionChange(5, 0x13, 0);
                        option_SceneModelFrameSet(5, 0x28);
                        option_SceneModelAttrSet(5, 4);
                        HuAudFXPlay(0x2F5);
                        option_SceneModelMotionChange(4, 0x11, 0);
                        option_SceneModelMotionAttrReset(4, 7);
                        option_SceneModelFrameSet(4, 0);
                        option_SceneModelMotionWait(4);
                        option_SceneModelMotionChange(4, 0x12, 2);
                        option_SceneModelAttrSet(4, 2);
                    }
                }
                option_SoundRoomCursorSet(item, 0);
            } while (sel == 0);
            option_HelpWinMesSet(0, 0x4E06);
            {
                Vec cam2[2] = { { 0.0f, 264.899994f, 364.269989f }, { 0.0f, 184.599991f, 61.3000031f } };
                option_HelpWinDispOff(0);
                option_CameraPanStart(&cam2[0], &cam2[1], 8);
            }
            HuPrcSleep(8);
            option_CursorDispOn(0);
            option_HelpWinDispOn(0);
            option_SceneModelDispOn(6);
            option_SceneModelDispOn(7);
        } break;
        case 2:
            option_CursorDispOff(0);
            option_CameraPanStart(&option_RoomItemView1[0], &option_RoomItemView1[1], 8);
            HuAudFXPlay(0x2EA);
            option_SceneModelFrameSet(2, 0);
            option_SceneModelMotionAttrReset(2, 7);
            option_SceneModelAttrSet(2, 0);
            option_SceneModelMotionWait(2);
            option_HelpWinDispOff(0);
            HuAudSeqVolSet(0x60);
            option_VoiceTestRun();
            HuAudSeqVolSet(0x7F);
            option_CameraPanStart(&option_RoomItemView2[0], &option_RoomItemView2[1], 8);
            option_SceneModelFrameSet(2, 0x28);
            option_SceneModelMotionAttrReset(2, 7);
            option_SceneModelAttrSet(2, 4);
            model = option_SceneModelIdGet(2);
            while (HmfModelData[model].motionTime != 0.0f) {
                HuPrcVSleep();
            }
            option_HelpWinDispOn(0);
            option_CursorDispOn(0);
            break;
        case 3:
            option_HelpWinDispOff(0);
            option_CursorDispOff(0);
            option_CameraPanStart(&option_RoomItemView3[0], &option_RoomItemView3[1], 8);
            HuAudFXPlay(0x2EA);
            option_SceneModelFrameSet(3, 0);
            option_SceneModelMotionAttrReset(3, 7);
            option_SceneModelAttrSet(3, 0);
            option_SceneModelMotionWait(3);
            option_MusicTestRun();
            HuAudSeqPlay(0x4A);
            option_CameraPanStart(&option_RoomItemView4[0], &option_RoomItemView4[1], 8);
            option_SceneModelFrameSet(3, 0x28);
            option_SceneModelMotionAttrReset(3, 7);
            option_SceneModelAttrSet(3, 4);
            // The next two lines are needed to match (register allocation).
            ret++;
            ret--;
            model = option_SceneModelIdGet(3);
            while (HmfModelData[model].motionTime != 0.0f) {
                HuPrcVSleep();
            }
            option_HelpWinDispOn(0);
            option_CursorDispOn(0);
            break;
        case 4:
        case 5:
            option_CursorDispOff(0);
            option_HelpWinMesSet(0, 0x4E0C);
            if (option_HelpWinChoiceWait(0) != 0) {
                option_HelpWinMesSet(0, 0x4E0B);
                option_CursorDispOn(0);
                return -1;
            }
        case 9:
        default:
            ret = item;
        case 1:
            break;
    }
    return ret;
}

// Put the cursor on a thing in the sound room.
void option_SoundRoomCursorSet(s32 item, s32 btn) {
    s32 x;
    s32 y;

    option_SoundRoomCursorPosGet(item, &x, &y);
    option_CursorHomeSet(0, x, y);
    option_CursorBob(0);
}

extern Vec option_StateCamera1[];
extern Vec option_StateCamera2[];
extern Vec option_StateTarget;
extern Vec option_StateItemPos1;
extern Vec option_StateItemPos2;
extern Vec option_StateItemPos3;

// Move to the next thing in the records room on left or right.
s32 option_RecordRoomMove(s32 state, s32 btn) {
    Vec from;
    Vec to;
    Vec base;
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    base = option_Screen1Up;
    switch (state) {
        case 0:
            if (btn & 0x200) {
                state = 1;
            } else if (btn & 0x100) {
                state = 2;
            }
            break;
        case 1:
            if (btn & 0x200) {
                state = 3;
                HuVecCopy3F(&from, &option_StateCamera2[0]);
                HuVecCopy3F(&to, &option_StateTarget);
                option_CameraArcStartA(&from, &to, 0x1E);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x1E);
                option_ScreenPosGet(option_StateItemPos3.x, option_StateItemPos3.y, option_StateItemPos3.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E12);
            } else if (btn & 0x100) {
                state = 2;
                option_CameraArcStartA(&option_StateCamera2[0], &option_StateCamera2[1], 7);
                option_CursorPosGet(0, &x, &y);
                option_ScreenPosGetFrom(&option_StateCamera2[0], &option_StateCamera2[1], &base, option_StateItemPos2.x, option_StateItemPos2.y, option_StateItemPos2.z, &w, &h);
                option_SprMove(0, x, y, w, h, 7);
                option_HelpWinMesSet(0, 0x4E0E);
            }
            break;
        case 2:
            if (btn & 0x200) {
                state = 1;
                option_CameraArcStartA(&option_StateCamera1[0], &option_StateCamera1[1], 7);
                option_CursorPosGet(0, &x, &y);
                option_ScreenPosGetFrom(&option_StateCamera1[0], &option_StateCamera1[1], &base, option_StateItemPos1.x, option_StateItemPos1.y, option_StateItemPos1.z, &w, &h);
                option_SprMove(0, x, y, w, h, 7);
                option_HelpWinMesSet(0, 0x4E10);
            } else if (btn & 0x100) {
                state = 3;
                HuVecCopy3F(&from, &option_StateCamera2[0]);
                HuVecCopy3F(&to, &option_StateTarget);
                option_CameraArcStartA(&from, &to, 0x1E);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x1E);
                option_ScreenPosGet(option_StateItemPos3.x, option_StateItemPos3.y, option_StateItemPos3.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E12);
            }
            break;
        case 3:
            if (btn & 0x200) {
                state = 2;
                option_CameraArcStartA(&option_StateCamera2[0], &option_StateCamera2[1], 0x1E);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x1E);
                option_ScreenPosGet(option_StateItemPos2.x, option_StateItemPos2.y, option_StateItemPos2.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E0E);
            } else if (btn & 0x100) {
                state = 1;
                option_CameraArcStartA(&option_StateCamera1[0], &option_StateCamera1[1], 0x1E);
                option_CursorDispOff(0);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x1E);
                option_ScreenPosGet(option_StateItemPos1.x, option_StateItemPos1.y, option_StateItemPos1.z, &x, &y);
                option_SprPosSetB(0, x, y);
                option_CursorDispOn(0);
                option_HelpWinDispOn(0);
                option_HelpWinMesSet(0, 0x4E10);
            }
            break;
        case 4:
            break;
    }
    return state;
}

void option_BoardWinsShow(s32, s16, s16);
void option_DuelWinsShow(s32, s16, s16);
s16 option_SceneModelIdGet(s32);

// Use what the cursor is on: the board or duel win counts, the mini-game records or the exit.
// Returns -1 to stay in the room.
s32 option_RecordRoomExec(s32 sel, s32 btn) {
    Vec pos;
    Vec target;
    s16 model;
    s32 ret;
    s32 res;

    ret = -1;
    switch (sel) {
        case 0:
            break;
        case 1:
            option_CursorDispOff(0);
            HuAudFXPlay(0x2E6);
            option_SceneModelMotionShift(8, 0xC, 0, 8, 2);
            option_SceneModelFrameSet(4, 0);
            option_SceneModelMotionAttrReset(4, 7);
            option_SceneModelMotionWait(4);
            option_HelpWinMesSet(0, 0x4E11);
            res = option_HelpWinChoiceWait(0);
            if (res == 0) {
                HuVecCopyXYZ(&pos, -195.0f, 160.0f, -595.0f);
                HuVecCopyXYZ(&target, -195.0f, 160.0f, -680.0f);
                option_CameraPanStart(&pos, &target, 0x14);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x14);
                option_BoardWinsShow(0xE002E, 0xA0, 0x78);
            } else if (res == 1) {
                HuVecCopyXYZ(&pos, -195.0f, 160.0f, -595.0f);
                HuVecCopyXYZ(&target, -195.0f, 160.0f, -680.0f);
                option_CameraPanStart(&pos, &target, 0x14);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x14);
                option_DuelWinsShow(0xE002E, 0xA0, 0x78);
            }
            option_HelpWinMesSet(0, 0x4E10);
            option_CameraPanStart(&option_StateCamera1[0], &option_StateCamera1[1], 0x1E);
            option_SceneModelMotionShift(8, 0xA, 0, 8, 2);
            option_SceneModelMotionAttrReset(4, 7);
            option_SceneModelAttrSet(4, 4);
            HuPrcSleep(0x1E);
            model = option_SceneModelIdGet(4);
            while (HmfModelData[model].motionTime != 0.0f) {
                HuPrcVSleep();
            }
            option_HelpWinDispOn(0);
            option_CursorDispOn(0);
            break;
        case 2:
            option_CursorDispOff(0);
            HuAudFXPlay(0x2E6);
            option_SceneModelMotionShift(9, 0xC, 0, 8, 2);
            option_SceneModelFrameSet(5, 0);
            option_SceneModelMotionAttrReset(5, 7);
            option_SceneModelMotionWait(5);
            option_HelpWinMesSet(0, 0x4E0F);
            if (option_HelpWinChoiceWait(0) == 0) {
                HuVecCopyXYZ(&pos, 195.0f, 160.0f, -595.0f);
                HuVecCopyXYZ(&target, 195.0f, 160.0f, -665.0f);
                option_CameraPanStart(&pos, &target, 0x14);
                option_HelpWinDispOff(0);
                HuPrcSleep(0x14);
                option_MgRecordShow(0xE002D, 0xA0, 0x78);
            }
            option_HelpWinMesSet(0, 0x4E0E);
            option_CameraPanStart(&option_StateCamera2[0], &option_StateCamera2[1], 0x1E);
            option_SceneModelMotionShift(9, 0xB, 0, 8, 2);
            option_SceneModelMotionAttrReset(5, 7);
            option_SceneModelAttrSet(5, 4);
            HuPrcSleep(0x1E);
            model = option_SceneModelIdGet(5);
            while (HmfModelData[model].motionTime != 0.0f) {
                HuPrcVSleep();
            }
            option_HelpWinDispOn(0);
            option_CursorDispOn(0);
            break;
        case 3:
            option_CursorDispOff(0);
            option_HelpWinMesSet(0, 0x4E13);
            if (option_HelpWinChoiceWait(0) == 0) {
                ret = 3;
            } else {
                switch (sel) {
                    case 0:
                        break;
                    case 1:
                        option_HelpWinMesSet(0, 0x4E10);
                        break;
                    case 2:
                        option_HelpWinMesSet(0, 0x4E0E);
                        break;
                    case 3:
                        option_HelpWinMesSet(0, 0x4E12);
                        break;
                }
                option_CursorDispOn(0);
                ret = -1;
            }
            break;
        case 9:
        default:
            ret = 4;
            break;
    }
    return ret;
}

// Put the cursor on a thing in the records room.
void option_RecordRoomCursorSet(s32 mode, s32 btn) {
    s32 x;
    s32 y;
    Vec *p;

    x = 0xA0;
    y = 0x78;
    switch (mode) {
        case 1:
            p = &option_StateItemPos1;
            break;
        case 2:
            p = &option_StateItemPos2;
            break;
        case 3:
            p = &option_StateItemPos3;
            break;
        case 0:
        default:
            goto end;
    }
    option_ScreenPosGet(p->x, p->y, p->z, &x, &y);
end:
    option_CursorHomeSet(0, x, y);
    option_CursorBob(0);
}

s32 option_StickButtonsGet(s32);
extern Vec option_Menu3View[];

// Let the player move around the records room until they choose to leave.
s32 option_RecordRoomRun(void) {
    s32 x;
    s32 y;
    s32 btn;
    s32 sel;
    s32 ret;

    option_HelpWinCreate(0, 0x4E0D);
    option_HelpWinMesWait(0);
    option_HelpWinMesSet(0, 0x4E10);
    sel = 1;
    option_CameraArcStartA(&option_StateCamera1[0], &option_StateCamera1[1], 20);
    HuPrcSleep(20);
    option_ScreenPosGet(option_StateItemPos1.x, option_StateItemPos1.y, option_StateItemPos1.z, &x, &y);
    option_SprPosSetB(0, x, y);
    option_CursorDispOn(0);
    option_RecordRoomCursorSet(1, 0);
    while (TRUE) {
        btn = HuPadBtnDown[0];
        btn |= option_StickButtonsGet(0);
        if (btn & 0x8000) {
            ret = option_RecordRoomExec(sel, btn);
            if (ret != -1) {
                sel = ret;
                break;
            }
        } else if (btn & 0xF00) {
            sel = option_RecordRoomMove(sel, btn);
        } else if (btn & 0x4000) {
            option_CursorDispOff(0);
            option_HelpWinDispOff(0);
            if (sel >= 0) {
                if (sel < 3) {
                    Vec pos;
                    Vec at;

                    sel = 3;
                    HuVecCopy3F(&pos, &option_Menu3View[0]);
                    HuVecCopy3F(&at, &option_Menu3View[1]);
                    option_CameraArcStartA(&pos, &at, 20);
                    HuPrcSleep(20);
                } else {
                    sel = 3;
                }
            } else {
                sel = 3;
            }
            option_HelpWinDispOn(0);
            option_HelpWinMesSet(0, 0x4E12);
            option_CursorDispOn(0);
        }
        option_RecordRoomCursorSet(sel, btn);
        HuPrcVSleep();
    }
    option_HelpWinKill(0);
    return sel;
}

s32 option_RecordRoomRun(void);
void option_RecordRoomSceneCreate(void);
void option_RecordRoomSceneKill(void);
void option_RumbleStart(void);
omObjData *option_CameraPanStart(Vec *, Vec *, s32);
extern Vec option_Screen3ViewPos1;
extern Vec option_Screen3ViewTarget1;

// Run the records room until the player leaves.
void option_RecordRoomProc(void) {
    Vec pos;
    Vec at;
    s32 sel;
    s32 ret;

    Hu3DBGColorSet(0, 0x40, 0x40);
    option_RecordRoomSceneCreate();
    HuAudSeqVolSet(0x60);
    WipeCreateIn(11, 16);
    HuPrcSleep(16);
    sel = option_RecordRoomRun();
    option_CursorDispOff(0);
    switch (sel) {
        case 3:
            HuVecCopy3F(&pos, &option_Screen3ViewPos1);
            pos.z -= 200.0f;
            pos.y -= 40.0f;
            HuVecCopy3F(&at, &option_Screen3ViewTarget1);
            at.y -= 40.0f;
            HuAudFXPlay(0x2EB);
            option_SceneModelFrameSet(1, 0);
            option_SceneModelMotionAttrReset(1, 7);
            option_SceneModelMotionWait(1);
            pos.z += 200.0f;
            option_CameraPanStart(&pos, &at, 20);
            option_RumbleStart();
            WipeColorSet(255, 255, 255);
            WipeCreateOut(11, 20);
            HuAudSeqVolSet(0x7F);
            HuPrcSleep(20);
            ret = sel;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            sel = 9;
        case 0:
        case 1:
        case 2:
        case 4:
            ret = sel;
            break;
    }
    option_RecordRoomSceneKill();
    HuWinAllKill();
    omOvlKill();
    switch (ret) {
        case 3:
            omOvlReturnEx(1);
            break;
        default:
            omOvlReturnEx(1);
            break;
    }
    omDelPrcObj(option_MainProcess);
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s32 option_BoardWinsChrs[8];
extern OptWinRect option_BoardWinsWinRects[6];
const OptRecPageMsgs option_BoardWinsMesIds = { { 20482, 20483, 20484, 20485, 20486, 20487 } };
// Show how often each character has won on each board, one board to a page.
void option_BoardWinsShow(s32 dataNum, s16 centerX, s16 y) {
    s16 win[12];
    s16 icon[8];
    s16 digit[16];
    s16 spr;
    s16 esp;
    s16 cur;
    s16 iconSpr;
    s16 digitSpr;
    s32 sel = 0;
    OptRecPageMsgs msgs = option_BoardWinsMesIds;
    char buf[8];
    s32 page;
    s16 i;
    s16 j;
    s16 x;
    s32 tens;
    s32 ones;
    s32 n;
    s32 btn;
    f32 f;
    f32 s;
    f32 x0;
    f32 y0;

    page = 0;
    HuPrcSleep(3);
    spr = espFileLoad(dataNum);
    esp = InitEspriteSlot(spr, 0, 1);
    espPosSet(esp, centerX, y);
    espPriSet(esp, 0x8000);
    espScaleSet(esp, 0.0f, 0.0f);
    iconSpr = espFileLoad(0x1F0004);
    for (i = 0; i < 8; i++) {
        icon[i] = InitEspriteSlot(iconSpr, 0, 1);
        espPosSet(icon[i], centerX + i * 24 - 84, y + 12);
        espPriSet(icon[i], 0x8000);
        espScaleSet(icon[i], 1.0f, 1.0f);
        espAnimTypeSet(icon[i], 1);
        espAnimFrameSet(icon[i], (u16)option_BoardWinsChrs[i], 0);
        espDispOff(icon[i]);
    }
    digitSpr = espFileLoad(0x1F0007);
    for (i = 0; i < 8; i++) {
        digit[i * 2] = InitEspriteSlot(digitSpr, 0, 1);
        digit[i * 2 + 1] = InitEspriteSlot(digitSpr, 0, 1);
        x = centerX + (s16)(i * 24 - 96);
        espPosSet(digit[i * 2], x + 8, y + 26);
        espPosSet(digit[i * 2 + 1], x + 16, y + 26);
        espPriSet(digit[i * 2], 0x8000);
        espPriSet(digit[i * 2 + 1], 0x8000);
        espScaleSet(digit[i * 2], 1.0f, 1.0f);
        espScaleSet(digit[i * 2 + 1], 1.0f, 1.0f);
        espAnimTypeSet(digit[i * 2], 1);
        espAnimTypeSet(digit[i * 2 + 1], 1);
        tens = (u8)(GwCommon.unk1F[page].count[option_BoardWinsChrs[i]] / 10);
        if (tens >= 10) {
            tens = 9;
        }
        ones = (u8)(GwCommon.unk1F[page].count[option_BoardWinsChrs[i]] % 10);
        espAnimFrameSet(digit[i * 2], (u16)tens, 0);
        espAnimFrameSet(digit[i * 2 + 1], (u16)ones, 0);
        espDispOff(digit[i * 2]);
        espDispOff(digit[i * 2 + 1]);
    }
    cur = HuWinPortraitCreate(-1, 0, 0, 0xD2, 0xE, 1);
    HuWinBGColSet(cur, 0xFF, 0xFF, 0xFF);
    HuAudFXPlay(0x2E7);
    for (i = 1; i < 11; i++) {
        f = i;
        s = cosdf(f * 36.0f) * 0.5f + 0.5f;
        espScaleSet(esp, s, sindf(f * 9.0f));
        HuPrcVSleep();
    }
    x0 = centerX - 104;
    y0 = y - 71;
    while (TRUE) {
        n = 0;
        win[n] = HuWinPortraitCreate(-1, x0 + option_BoardWinsWinRects[n].x, y0 + option_BoardWinsWinRects[n].y, option_BoardWinsWinRects[n].w, option_BoardWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x5000, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_BoardWinsWinRects[n].x, y0 + option_BoardWinsWinRects[n].y, option_BoardWinsWinRects[n].w, option_BoardWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], msgs.v[page], -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_BoardWinsWinRects[n].x, y0 + option_BoardWinsWinRects[n].y, option_BoardWinsWinRects[n].w, option_BoardWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        tens = GwCommon.unk1F[page].total;
        if (tens >= 100) {
            tens = 99;
        }
        sprintf(buf, option_RecordFormat2, tens);
        HuWinInsertMesSet(win[n], (u32)buf, 0);
        HuWinMesSet(win[n], 0x500E, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_BoardWinsWinRects[n].x, y0 + option_BoardWinsWinRects[n].y, option_BoardWinsWinRects[n].w, option_BoardWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x500F, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_BoardWinsWinRects[n].x, y0 + option_BoardWinsWinRects[n].y, option_BoardWinsWinRects[n].w, option_BoardWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x5010, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_BoardWinsWinRects[n].x, y0 + option_BoardWinsWinRects[n].y, option_BoardWinsWinRects[n].w, option_BoardWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x5011, -1, -1);
        n++;
        for (i = 0; i < 4; i++) {
            HuWinDispOn(win[i]);
            HuWinPosSet(cur, x0 + 104.0f, y0 + option_BoardWinsWinRects[i].y + 9.0f);
            HuWinDispOn(cur);
            HuAudFXPlay(0x2E8);
            for (j = 1; j < 4; j++) {
                HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
                HuPrcVSleep();
            }
        }
        for (i = 0; i < 8; i++) {
            espDispOn(icon[i]);
        }
        HuWinDispOn(cur);
        HuAudFXPlay(0x2E8);
        for (j = 1; j < 4; j++) {
            HuWinPosSet(cur, centerX, y + 10);
            HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
            HuPrcVSleep();
        }
        for (i = 0; i < 8; i++) {
            tens = (u8)(GwCommon.unk1F[page].count[option_BoardWinsChrs[i]] / 10);
            if (tens >= 10) {
                tens = 9;
            }
            ones = (u8)(GwCommon.unk1F[page].count[option_BoardWinsChrs[i]] % 10);
            espAnimFrameSet(digit[i * 2], (u16)tens, 0);
            espAnimFrameSet(digit[i * 2 + 1], (u16)ones, 0);
            espAnimTypeSet(digit[i * 2], 1);
            espAnimTypeSet(digit[i * 2 + 1], 1);
            if (tens != 0) {
                espDispOn(digit[i * 2]);
            } else {
                espDispOff(digit[i * 2]);
            }
            espDispOn(digit[i * 2 + 1]);
        }
        HuWinDispOn(cur);
        HuAudFXPlay(0x2E8);
        for (j = 1; j < 4; j++) {
            HuWinPosSet(cur, centerX, y + 25);
            HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
            HuPrcVSleep();
        }
        HuWinDispOff(cur);
        for (i = 4; i < n; i++) {
            HuWinDispOn(win[i]);
            HuWinPosSet(cur, x0 + 104.0f, y0 + option_BoardWinsWinRects[i].y + 9.0f);
            HuWinDispOn(cur);
            HuAudFXPlay(0x2E8);
            for (j = 1; j < 4; j++) {
                HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
                HuPrcVSleep();
            }
        }
        do {
            HuPrcVSleep();
            btn = HuPadBtnDown[0];
            btn |= option_StickButtonsGet(0);
        } while (!(btn & 0x4300));
        if (btn & 0x4000) {
            break;
        }
        if (btn & 0x200) {
            sel = (sel - 1 < 0) ? 5 : sel - 1;
            if (!_CheckFlag(0x31) && sel == 5) {
                sel = 4;
            }
        }
        if (btn & 0x100) {
            sel = (sel + 1 < 6) ? sel + 1 : 0;
            if (!_CheckFlag(0x31) && sel == 5) {
                sel = 0;
            }
        }
        page = sel;
        for (i = 0; i < 8; i++) {
            espDispOff(icon[i]);
            espDispOff(digit[i * 2]);
            espDispOff(digit[i * 2 + 1]);
        }
        for (i = 0; i < n; i++) {
            HuWinDispOff(win[i]);
        }
        for (i = 0; i < n; i++) {
            HuWinKill(win[i]);
        }
        HuPrcSleep(3);
    }
    HuAudFXPlay(0x2E9);
    HuWinKill(cur);
    for (i = 0; i < 8; i++) {
        espDispOff(icon[i]);
        espDispOff(digit[i * 2]);
        espDispOff(digit[i * 2 + 1]);
    }
    for (i = 0; i < n; i++) {
        HuWinDispOff(win[i]);
    }
    for (i = 0; i < n; i++) {
        HuWinKill(win[i]);
    }
    HuPrcSleep(3);
    for (i = 1; i < 11; i++) {
        s = 1.0f - sindf(i * 9.0f);
        espScaleSet(esp, s, s);
        HuPrcVSleep();
    }
    for (i = 0; i < 8; i++) {
        espKill(icon[i]);
        espKill(digit[i * 2]);
        espKill(digit[i * 2 + 1]);
    }
    HuSprKill(iconSpr);
    HuSprKill(digitSpr);
    espKill(esp);
    HuSprKill(spr);
}

// Show how often each character has won on each duel map, one map to a page.
void option_DuelWinsShow(s32 dataNum, s16 centerX, s16 y) {
    s16 win[12];
    s16 icon[8];
    s16 digit[16];
    s16 spr;
    s16 esp;
    s16 cur;
    s16 iconSpr;
    s16 digitSpr;
    s32 sel = 0;
    OptRecPageMsgs msgs = option_DuelWinsMesIds;
    char buf[8];
    s32 page = 0;
    s16 i;
    s16 j;
    s16 x;
    s32 tens;
    s32 ones;
    s32 n;
    s32 btn;
    f32 f;
    f32 s;
    f32 x0;
    f32 y0;

    HuPrcSleep(3);
    spr = espFileLoad(dataNum);
    esp = InitEspriteSlot(spr, 0, 1);
    espPosSet(esp, centerX, y);
    espPriSet(esp, 0x8000);
    espScaleSet(esp, 0.0f, 0.0f);
    iconSpr = espFileLoad(0x1F0004);
    for (i = 0; i < 8; i++) {
        icon[i] = InitEspriteSlot(iconSpr, 0, 1);
        espPosSet(icon[i], centerX + i * 24 - 84, y + 12);
        espPriSet(icon[i], 0x8000);
        espScaleSet(icon[i], 1.0f, 1.0f);
        espAnimTypeSet(icon[i], 1);
        espAnimFrameSet(icon[i], (u16)option_DuelWinsChrs[i], 0);
        espDispOff(icon[i]);
    }
    digitSpr = espFileLoad(0x1F0007);
    for (i = 0; i < 8; i++) {
        digit[i * 2] = InitEspriteSlot(digitSpr, 0, 1);
        digit[i * 2 + 1] = InitEspriteSlot(digitSpr, 0, 1);
        x = centerX + (s16)(i * 24 - 96);
        espPosSet(digit[i * 2], x + 8, y + 26);
        espPosSet(digit[i * 2 + 1], x + 16, y + 26);
        espPriSet(digit[i * 2], 0x8000);
        espPriSet(digit[i * 2 + 1], 0x8000);
        espScaleSet(digit[i * 2], 1.0f, 1.0f);
        espScaleSet(digit[i * 2 + 1], 1.0f, 1.0f);
        espAnimTypeSet(digit[i * 2], 1);
        espAnimTypeSet(digit[i * 2 + 1], 1);
        tens = (u8)(GwCommon.unk55[page].count[option_DuelWinsChrs[i]] / 10);
        if (tens >= 10) {
            tens = 9;
        }
        ones = (u8)(GwCommon.unk55[page].count[option_DuelWinsChrs[i]] % 10);
        espAnimFrameSet(digit[i * 2], (u16)tens, 0);
        espAnimFrameSet(digit[i * 2 + 1], (u16)ones, 0);
        espDispOff(digit[i * 2]);
        espDispOff(digit[i * 2 + 1]);
    }
    cur = HuWinPortraitCreate(-1, 0, 0, 0xD2, 0xE, 1);
    HuWinBGColSet(cur, 0xFF, 0xFF, 0xFF);
    HuAudFXPlay(0x2E7);
    for (i = 1; i < 11; i++) {
        f = i;
        s = cosdf(f * 36.0f) * 0.5f + 0.5f;
        espScaleSet(esp, s, sindf(f * 9.0f));
        HuPrcVSleep();
    }
    x0 = centerX - 104;
    y0 = y - 71;
    while (TRUE) {
        n = 0;
        win[n] = HuWinPortraitCreate(-1, x0 + option_DuelWinsWinRects[n].x, y0 + option_DuelWinsWinRects[n].y, option_DuelWinsWinRects[n].w, option_DuelWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x5001, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_DuelWinsWinRects[n].x, y0 + option_DuelWinsWinRects[n].y, option_DuelWinsWinRects[n].w, option_DuelWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], msgs.v[page], -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_DuelWinsWinRects[n].x, y0 + option_DuelWinsWinRects[n].y, option_DuelWinsWinRects[n].w, option_DuelWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        tens = GwCommon.unk55[page].total;
        if (tens >= 100) {
            tens = 99;
        }
        sprintf(buf, option_RecordFormat2, tens);
        HuWinInsertMesSet(win[n], (u32)buf, 0);
        HuWinMesSet(win[n], 0x500E, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_DuelWinsWinRects[n].x, y0 + option_DuelWinsWinRects[n].y, option_DuelWinsWinRects[n].w, option_DuelWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x500F, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_DuelWinsWinRects[n].x, y0 + option_DuelWinsWinRects[n].y, option_DuelWinsWinRects[n].w, option_DuelWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x5010, -1, -1);
        n++;
        win[n] = HuWinPortraitCreate(-1, x0 + option_DuelWinsWinRects[n].x, y0 + option_DuelWinsWinRects[n].y, option_DuelWinsWinRects[n].w, option_DuelWinsWinRects[n].h, 0);
        HuWinBGTPLvlSet(win[n], 0);
        HuWinMesSet(win[n], 0x5011, -1, -1);
        n++;
        for (i = 0; i < 4; i++) {
            HuWinDispOn(win[i]);
            HuWinPosSet(cur, x0 + 104.0f, y0 + option_DuelWinsWinRects[i].y + 9.0f);
            HuAudFXPlay(0x2E8);
            HuWinDispOn(cur);
            for (j = 1; j < 4; j++) {
                HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
                HuPrcVSleep();
            }
        }
        for (i = 0; i < 8; i++) {
            espDispOn(icon[i]);
        }
        HuWinDispOn(cur);
        HuAudFXPlay(0x2E8);
        for (j = 1; j < 4; j++) {
            HuWinPosSet(cur, centerX, y + 10);
            HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
            HuPrcVSleep();
        }
        for (i = 0; i < 8; i++) {
            tens = (u8)(GwCommon.unk55[page].count[option_DuelWinsChrs[i]] / 10);
            if (tens >= 10) {
                tens = 9;
            }
            ones = (u8)(GwCommon.unk55[page].count[option_DuelWinsChrs[i]] % 10);
            espAnimFrameSet(digit[i * 2], (u16)tens, 0);
            espAnimFrameSet(digit[i * 2 + 1], (u16)ones, 0);
            espAnimTypeSet(digit[i * 2], 1);
            espAnimTypeSet(digit[i * 2 + 1], 1);
            if (tens != 0) {
                espDispOn(digit[i * 2]);
            } else {
                espDispOff(digit[i * 2]);
            }
            espDispOn(digit[i * 2 + 1]);
        }
        HuAudFXPlay(0x2E8);
        HuWinDispOn(cur);
        for (j = 1; j < 4; j++) {
            HuWinPosSet(cur, centerX, y + 25);
            HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
            HuPrcVSleep();
        }
        HuWinDispOff(cur);
        for (i = 4; i < n; i++) {
            HuWinDispOn(win[i]);
            HuWinPosSet(cur, x0 + 104.0f, y0 + option_DuelWinsWinRects[i].y + 9.0f);
            HuWinDispOn(cur);
            HuAudFXPlay(0x2E8);
            for (j = 1; j < 4; j++) {
                HuWinBGTPLvlSet(cur, (1.0f - j / 3.0f) * 256.0f);
                HuPrcVSleep();
            }
        }
        do {
            HuPrcVSleep();
            btn = HuPadBtnDown[0];
            btn |= option_StickButtonsGet(0);
        } while (!(btn & 0x4300));
        if (btn & 0x4000) {
            break;
        }
        if (btn & 0x200) {
            sel = (sel - 1 < 0) ? 5 : sel - 1;
            if (!_CheckFlag(0x30) && sel == 5) {
                sel = 4;
            }
        }
        if (btn & 0x100) {
            sel = (sel + 1 < 6) ? sel + 1 : 0;
            if (!_CheckFlag(0x30) && sel == 5) {
                sel = 0;
            }
        }
        page = sel;
        for (i = 0; i < 8; i++) {
            espDispOff(icon[i]);
            espDispOff(digit[i * 2]);
            espDispOff(digit[i * 2 + 1]);
        }
        for (i = 0; i < n; i++) {
            HuWinDispOff(win[i]);
        }
        for (i = 0; i < n; i++) {
            HuWinKill(win[i]);
        }
        HuPrcSleep(3);
    }
    HuAudFXPlay(0x2E9);
    HuWinKill(cur);
    for (i = 0; i < 8; i++) {
        espDispOff(icon[i]);
        espDispOff(digit[i * 2]);
        espDispOff(digit[i * 2 + 1]);
    }
    for (i = 0; i < n; i++) {
        HuWinDispOff(win[i]);
    }
    for (i = 0; i < n; i++) {
        HuWinKill(win[i]);
    }
    HuPrcSleep(3);
    for (i = 1; i < 11; i++) {
        s = 1.0f - sindf(i * 9.0f);
        espScaleSet(esp, s, s);
        HuPrcVSleep();
    }
    for (i = 0; i < 8; i++) {
        espKill(icon[i]);
        espKill(digit[i * 2]);
        espKill(digit[i * 2 + 1]);
    }
    HuSprKill(iconSpr);
    HuSprKill(digitSpr);
    espKill(esp);
    HuSprKill(spr);
}

// Wave the cursor from side to side.
void option_CursorWave(s32 x, s32 y, s32 angle) {
    option_SprPosSetB(1, (s32)(x + sindf(angle * 18) * 4.0f) - 2, y);
}

// Slide the cursor between two points.
void option_CursorSlide(s32 x0, s32 y0, s32 x1, s32 y1, s32 n) {
    s32 i;
    s32 dx;
    s32 dy;
    f32 t;

    i = 0;
    dx = x1 - x0;
    dy = y1 - y0;
    do {
        HuPrcVSleep();
        t = (f32)i / (f32)n;
        option_SprPosSetB(1, (s32)(dx * t + x0), (s32)(dy * t + y0));
        if (i == n) {
            break;
        }
        i++;
    } while (TRUE);
}

typedef struct SoundTestEntry {
    /* 0x00 */ s32 msg;
    /* 0x04 */ s16 fx;
} SoundTestEntry; // sizeof 0x8
typedef struct SoundTestPage {
    /* 0x00 */ s32 title;
    /* 0x04 */ SoundTestEntry entry[9];
} SoundTestPage; // sizeof 0x4C
typedef struct MusicTestTable {
    SoundTestPage page[12];
} MusicTestTable;
extern const MusicTestTable option_MusicTestList;
extern u16 HuPadBtnRep;
void option_CursorSlide(s32, s32, s32, s32, s32);
s32 option_MgMusicUnlockCheck(void);
s32 option_ButtonsGet(s32 pad);
s16 option_SceneModelIdGet(s32 slot);
typedef struct SoundTestTable {
    SoundTestPage page[15];
} SoundTestTable;
extern const SoundTestTable option_SoundTestList;
void option_VoiceStop(void);
s32 option_VoiceCheck(void);
omObjData *option_VoicePlay(s32 arg);
s32 MgStoryRankTotalGet(s32);

// Run the voice and sound effect test: left and right turn the page and A plays the line.
void option_VoiceTestRun(void) {
    s16 win[13];
    SoundTestTable tbl;
    s16 titleWin;
    s32 unlocked;
    s32 row;
    s32 page;
    s32 prev;
    s32 timer;
    s32 btn;
    s32 i;
    s32 fx;

    tbl = option_SoundTestList;
    option_SceneModelFrameSet(2, 0);
    option_SceneModelMotionChange(2, 13, 0);
    option_SceneModelMotionAttrReset(2, 7);
    row = 0;
    page = 0;
    option_SprPosSetB(2, 90, 116);
    option_CursorDispOn(2);
    option_SprPosSetB(1, 30, 40);
    option_CursorDispOn(1);
    titleWin = HuWinPortraitCreate(-1, 24, 28, 120, 20, 0);
    HuWinBGTPLvlSet(titleWin, 0);
    HuWinMesPalFirstSet(titleWin, 192, 192, 192);
    HuWinBGColSet(titleWin, 255, 255, 255);
    HuWinMesPalSet(titleWin, 0, 0, 0, 0);
    HuWinMesColSet(titleWin, 0);
    HuWinMesSet(titleWin, tbl.page[page].title, -1, -1);
    HuWinDispOn(titleWin);
    unlocked = 0;
    if ((s16)MgStoryRankTotalGet(0) >= 0) {
        unlocked = 1;
        tbl.page[14].entry[1].msg = 0x4C37;
        tbl.page[14].entry[1].fx = 0x2C7;
    }
    if ((s16)MgStoryRankTotalGet(1) >= 0) {
        unlocked = 1;
        tbl.page[14].entry[2].msg = 0x4C38;
        tbl.page[14].entry[2].fx = 0x2C8;
    }
    if ((s16)MgStoryRankTotalGet(2) >= 0) {
        unlocked = 1;
        tbl.page[14].entry[3].msg = 0x4C39;
        tbl.page[14].entry[3].fx = 0x2C9;
    }
    if ((s16)MgStoryRankTotalGet(3) >= 0) {
        unlocked = 1;
        tbl.page[14].entry[4].msg = 0x4C3A;
        tbl.page[14].entry[4].fx = 0x2CA;
    }
    if ((s16)MgStoryRankTotalGet(4) >= 0) {
        unlocked = 1;
        tbl.page[14].entry[5].msg = 0x4C3B;
        tbl.page[14].entry[5].fx = 0x2CB;
    }
    if ((s16)MgStoryRankTotalGet(5) >= 0) {
        unlocked = 1;
        tbl.page[14].entry[6].msg = 0x4C3C;
        tbl.page[14].entry[6].fx = 0x2CC;
    }
    if (unlocked != 0) {
        tbl.page[14].entry[0].msg = 0x4C36;
        tbl.page[14].entry[0].fx = 0x240;
    }
    for (i = 0; i < 9; i++) {
        win[i] = HuWinPortraitCreate(-1, 36, (i + 1) * 14 + 28, 120, 20, 0);
        HuWinBGTPLvlSet(win[i], 0);
        HuWinMesPalFirstSet(win[i], 192, 192, 192);
        HuWinBGColSet(win[i], 255, 255, 255);
        HuWinMesPalSet(win[i], 0, 0, 0, 0);
        HuWinMesColSet(win[i], 0);
        if (tbl.page[page].entry[i].msg != -1) {
            HuWinMesSet(win[i], tbl.page[page].entry[i].msg, -1, -1);
        } else {
            HuWinMesClear(win[i]);
        }
        HuWinDispOn(win[i]);
    }
    win[10] = HuWinPortraitCreate(-1, 36, 176, 120, 44, 0);
    HuWinBGTPLvlSet(win[10], 0);
    HuWinMesPalFirstSet(win[10], 192, 192, 192);
    HuWinBGColSet(win[10], 255, 255, 255);
    HuWinMesPalSet(win[10], 0, 0, 0, 0);
    HuWinMesColSet(win[10], 0);
    HuWinMesSet(win[10], 0x5D00, -1, -1);
    timer = 0;
    HuWinDispOn(win[10]);
    while (TRUE) {
        HuPrcVSleep();
        btn = HuPadBtnRep;
        btn |= option_ButtonsGet(0);
        btn = (btn & ~0xC000) | (HuPadBtnDown[0] & 0xC000);
        if (btn & 0x4000) {
            HmfAnimHide(HmfModelData[option_SceneModelIdGet(2)].hmf);
            break;
        }
        if (btn & 0x8000) {
            if (tbl.page[page].entry[row].fx != -1) {
                if (option_VoiceCheck() != 0) {
                    option_VoiceStop();
                }
                fx = (s16)HuAudFXPlay(tbl.page[page].entry[row].fx);
                HmfAnimShow(HmfModelData[option_SceneModelIdGet(2)].hmf);
                option_VoicePlay(fx);
            } else {
                option_SceneModelIdGet(2);
            }
        } else if (btn & 0x300) {
            if (btn & 0x200) {
                page--;
            } else {
                page++;
            }
            if (page >= 15) {
                page = 0;
            }
            if (page < 0) {
                page = 14;
            }
            if (page == 14) {
                if (unlocked == 0) {
                    page = (btn & 0x200) ? 13 : 0;
                }
            }
            HuWinMesSet(titleWin, tbl.page[page].title, -1, -1);
            for (i = 0; i < 9; i++) {
                if (tbl.page[page].entry[i].msg != -1) {
                    HuWinMesSet(win[i], tbl.page[page].entry[i].msg, -1, -1);
                } else {
                    HuWinMesClear(win[i]);
                }
            }
            while (TRUE) {
                if (tbl.page[page].entry[row].fx != -1) {
                    break;
                }
                row--;
                if (row >= 9) {
                    row = 0;
                }
                if (row < 0) {
                    row = 8;
                }
            }
        } else if (btn & 0xC00) {
            prev = row;
            do {
                if (btn & 0x800) {
                    row--;
                } else {
                    row++;
                }
                if (row >= 9) {
                    row = 0;
                }
                if (row < 0) {
                    row = 8;
                }
            } while (tbl.page[page].entry[row].fx == -1);
            option_CursorSlide(30, (prev + 1) * 14 + 40, 30, (row + 1) * 14 + 40, 4);
        }
        timer = (timer < 11) ? timer + 1 : 0;
        option_CursorWave(30, (row + 1) * 14 + 40, timer);
    }
    HuWinDispOff(titleWin);
    HuWinKill(titleWin);
    for (i = 0; i < 9; i++) {
        HuWinDispOff(win[i]);
    }
    for (i = 0; i < 9; i++) {
        HuWinKill(win[i]);
    }
    HuWinDispOff(win[10]);
    HuWinKill(win[10]);
    HuAudFXPlay(0x2F9);
    option_SceneModelMotionChange(2, 15, 1);
    option_SceneModelFrameSet(2, 40);
    HuPrcSleep(3);
    option_CursorDispOff(1);
    option_CursorDispOff(2);
}

// Run the music test: left and right turn the page and A plays the track.
void option_MusicTestRun(void) {
    s16 win[13];
    MusicTestTable tbl;
    s16 titleWin;
    s32 page;
    s32 row;
    s32 prev;
    s32 timer;
    s32 btn;
    s32 i;

    tbl = option_MusicTestList;
    option_SceneModelFrameSet(3, 0);
    option_SceneModelMotionChange(3, 14, 0);
    option_SceneModelMotionAttrReset(3, 7);
    row = 0;
    page = 0;
    option_SprPosSetB(2, 230, 116);
    option_CursorDispOn(2);
    option_SprPosSetB(1, 170, 40);
    option_CursorDispOn(1);
    titleWin = HuWinPortraitCreate(-1, 164, 28, 120, 20, 0);
    HuWinBGTPLvlSet(titleWin, 0);
    HuWinMesPalFirstSet(titleWin, 192, 192, 192);
    HuWinBGColSet(titleWin, 255, 255, 255);
    HuWinMesPalSet(titleWin, 0, 0, 0, 0);
    HuWinMesColSet(titleWin, 0);
    HuWinMesSet(titleWin, 0x5D01, -1, -1);
    HuWinDispOn(titleWin);
    if (option_MgMusicUnlockCheck() != 0) {
        tbl.page[2].entry[1].msg = 0x5D15;
        tbl.page[2].entry[1].fx = 0x4C;
    }
    if (_CheckFlag(0x1D) != 0) {
        tbl.page[2].entry[2].msg = 0x5D16;
        tbl.page[2].entry[2].fx = 0x4D;
    }
    if (_CheckFlag(0x31) != 0) {
        tbl.page[3].entry[5].msg = 0x5D1C;
        tbl.page[3].entry[5].fx = 0x1D;
    }
    if (_CheckFlag(0x30) != 0) {
        tbl.page[4].entry[2].msg = 0x5D1F;
        tbl.page[4].entry[2].fx = 0x20;
    }
    if (_CheckFlag(0x1E) != 0) {
        tbl.page[8].entry[7].msg = 0x5D3C;
        tbl.page[8].entry[7].fx = 0x41;
        tbl.page[10].entry[0].msg = 0x5D44;
        tbl.page[10].entry[0].fx = 0x28;
        tbl.page[10].entry[1].msg = 0x5D45;
        tbl.page[10].entry[1].fx = 0x29;
        tbl.page[10].entry[2].msg = 0x5D46;
        tbl.page[10].entry[2].fx = 0x2A;
        tbl.page[10].entry[3].msg = 0x5D47;
        tbl.page[10].entry[3].fx = 6;
    }
    for (i = 0; i < 9; i++) {
        win[i] = HuWinPortraitCreate(-1, 180, (i + 1) * 14 + 28, 118, 20, 0);
        HuWinBGTPLvlSet(win[i], 0);
        HuWinMesPalFirstSet(win[i], 192, 192, 192);
        HuWinBGColSet(win[i], 255, 255, 255);
        HuWinMesPalSet(win[i], 0, 0, 0, 0);
        HuWinMesColSet(win[i], 0);
        if (tbl.page[page].entry[i].msg != -1) {
            HuWinMesSet(win[i], tbl.page[page].entry[i].msg, -1, -1);
        } else {
            HuWinMesClear(win[i]);
        }
        HuWinDispOn(win[i]);
    }
    win[10] = HuWinPortraitCreate(-1, 176, 190, 120, 44, 0);
    HuWinBGTPLvlSet(win[10], 0);
    HuWinMesPalFirstSet(win[10], 192, 192, 192);
    HuWinBGColSet(win[10], 255, 255, 255);
    HuWinMesPalSet(win[10], 0, 0, 0, 0);
    HuWinMesColSet(win[10], 0);
    HuWinMesSet(win[10], 0x5D00, -1, -1);
    timer = 0;
    HuWinDispOn(win[10]);
    while (TRUE) {
        HuPrcVSleep();
        btn = HuPadBtnRep;
        btn |= option_ButtonsGet(0);
        btn = (btn & ~0xC000) | (HuPadBtnDown[0] & 0xC000);
        if (btn & 0x4000) {
            HmfAnimHide(HmfModelData[option_SceneModelIdGet(3)].hmf);
            break;
        }
        if (btn & 0x8000) {
            HuAudSeqStop();
            if (tbl.page[page].entry[row].fx != -1) {
                HuAudSeqPlay(tbl.page[page].entry[row].fx);
            }
            HmfAnimShow(HmfModelData[option_SceneModelIdGet(3)].hmf);
        } else if (btn & 0x300) {
            if (btn & 0x200) {
                page--;
            } else {
                page++;
            }
            if (page >= 12) {
                page = 0;
            }
            if (page < 0) {
                page = 11;
            }
            if (page == 10) {
                if (_CheckFlag(0x1E) == 0) {
                    page = (btn & 0x200) ? 9 : 11;
                }
            }
            HuWinMesSet(titleWin, tbl.page[page].title, -1, -1);
            for (i = 0; i < 9; i++) {
                if (tbl.page[page].entry[i].msg != -1) {
                    HuWinMesSet(win[i], tbl.page[page].entry[i].msg, -1, -1);
                } else {
                    HuWinMesClear(win[i]);
                }
            }
            while (TRUE) {
                if (tbl.page[page].entry[row].fx != -1) {
                    break;
                }
                row--;
                if (row >= 9) {
                    row = 0;
                }
                if (row < 0) {
                    row = 8;
                }
            }
        } else if (btn & 0xC00) {
            prev = row;
            do {
                if (btn & 0x800) {
                    row--;
                } else {
                    row++;
                }
                if (row >= 9) {
                    row = 0;
                }
                if (row < 0) {
                    row = 8;
                }
            } while (tbl.page[page].entry[row].fx == -1);
            option_CursorSlide(170, (prev + 1) * 14 + 40, 170, (row + 1) * 14 + 40, 4);
        }
        timer = (timer < 11) ? timer + 1 : 0;
        option_CursorWave(170, (row + 1) * 14 + 40, timer);
    }
    HuWinDispOff(titleWin);
    HuWinKill(titleWin);
    for (i = 0; i < 9; i++) {
        HuWinDispOff(win[i]);
    }
    for (i = 0; i < 9; i++) {
        HuWinKill(win[i]);
    }
    HuWinDispOff(win[10]);
    HuWinKill(win[10]);
    HuAudFXPlay(0x2F9);
    option_SceneModelMotionChange(3, 16, 1);
    option_SceneModelFrameSet(3, 40);
    HuPrcSleep(3);
    option_CursorDispOff(1);
    option_CursorDispOff(2);
}

// Get the angle of a flat direction.
f32 option_AngleOfVec(f32 x, f32 z) {
    return -(atan2df(z, x) - 90.0f);
}

// Clear the model follow entries.
void option_FollowInit(void) {
    s32 i;

    i = 0;
    do {
        HuVecCopyXYZ(&option_Follow[i].unk00, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&option_Follow[i].unk0C, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&option_Follow[i].pos, 0.0f, 0.0f, 0.0f);
        option_Follow[i].obj = NULL;
        i++;
    } while (i < 2);
}

// Delete the two follow objects.
void option_FollowKill(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        omDelObj(option_FollowObjs[i].obj);
    }
}

s32 option_CameraGet(Vec *, Vec *, Vec *);
void option_SceneModelPosGet(s32, f32 *, f32 *, f32 *);
void option_SceneModelRotSet(s32, f32, f32, f32);
f32 option_AngleOfVec(f32, f32);

// Turn a model toward the camera.
void option_FollowUpdate(omObjData *obj) {
    Vec pos;
    Vec at;
    Vec up;
    Vec mdl;
    Vec d;
    s32 model;

    model = option_Follow[obj->work[0]].model;
    option_CameraGet(&pos, &at, &up);
    option_SceneModelPosGet(model, &mdl.x, &mdl.y, &mdl.z);
    HuVecCopyXYZ(&d, pos.x - mdl.x, pos.y - mdl.y, pos.z - mdl.z);
    option_SceneModelRotSet(model, 0.0f, option_AngleOfVec(d.x, d.z), 0.0f);
}

void option_FollowUpdate(omObjData *);

// Start turning a model toward the camera.
void option_FollowStart(s32 i, s32 model) {
    f32 x;
    f32 y;
    f32 z;
    omObjData *obj;

    if (option_Follow[i].obj != NULL) {
        omDelObj(option_Follow[i].obj);
    }
    option_SceneModelPosGet(model, &x, &y, &z);
    HuVecCopyXYZ(&option_Follow[i].unk0C, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&option_Follow[i].pos, x, y, z);
    option_Follow[i].model = model;
    obj = omAddObj(6, 0, 0, -1, option_FollowUpdate);
    option_Follow[i].obj = obj;
    obj->work[0] = i;
}

const OptRecPageMsgs option_DuelWinsMesIds = { { 20488, 20489, 20490, 20491, 20492, 20493 } };

const SoundTestTable option_SoundTestList = {
    {
        {
            19457,
            {
                { 19472, 693 },
                { 19473, 611 },
                { 19476, 629 },
                { 19474, 656 },
                { 19475, 638 },
                { 19477, 620 },
                { 19478, 647 },
                { 19479, 684 },
                { -1, -1 },
            },
        },
        {
            19458,
            {
                { 19472, 694 },
                { 19473, 612 },
                { 19476, 630 },
                { 19474, 657 },
                { 19475, 639 },
                { 19477, 621 },
                { 19478, 648 },
                { 19479, 685 },
                { -1, -1 },
            },
        },
        {
            19459,
            {
                { 19472, 695 },
                { 19473, 613 },
                { 19476, 631 },
                { 19474, 658 },
                { 19475, 640 },
                { 19477, 622 },
                { 19478, 649 },
                { 19479, 686 },
                { -1, -1 },
            },
        },
        {
            19460,
            {
                { 19472, 696 },
                { 19473, 614 },
                { 19476, 632 },
                { 19474, 659 },
                { 19475, 641 },
                { 19477, 623 },
                { 19478, 650 },
                { 19479, 687 },
                { -1, -1 },
            },
        },
        {
            19461,
            {
                { 19472, 697 },
                { 19473, 615 },
                { 19476, 633 },
                { 19474, 660 },
                { 19475, 642 },
                { 19477, 624 },
                { 19478, 651 },
                { 19479, 688 },
                { -1, -1 },
            },
        },
        {
            19462,
            {
                { 19472, 698 },
                { 19473, 616 },
                { 19476, 634 },
                { 19474, 661 },
                { 19475, 643 },
                { 19477, 625 },
                { 19478, 652 },
                { 19479, 689 },
                { -1, -1 },
            },
        },
        {
            19463,
            {
                { 19472, 700 },
                { 19473, 618 },
                { 19476, 636 },
                { 19474, 663 },
                { 19475, 645 },
                { 19477, 627 },
                { 19478, 654 },
                { 19479, 691 },
                { -1, -1 },
            },
        },
        {
            19464,
            {
                { 19472, 699 },
                { 19473, 617 },
                { 19476, 635 },
                { 19474, 662 },
                { 19475, 644 },
                { 19477, 626 },
                { 19478, 653 },
                { 19479, 690 },
                { -1, -1 },
            },
        },
        {
            19465,
            {
                { 19480, 678 },
                { 19481, 679 },
                { 19482, 680 },
                { 19483, 681 },
                { 19484, 682 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            19466,
            {
                { 19485, 667 },
                { 19486, 664 },
                { 19487, 665 },
                { 19488, 666 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            19467,
            {
                { 19489, 668 },
                { 19490, 669 },
                { 19491, 670 },
                { 19492, 671 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            19468,
            {
                { 19493, 601 },
                { 19494, 603 },
                { 19495, 598 },
                { 19496, 599 },
                { 19497, 605 },
                { 19498, 675 },
                { 19499, 676 },
                { 19500, 674 },
                { -1, -1 },
            },
        },
        {
            19469,
            {
                { 19501, 600 },
                { 19502, 677 },
                { 19503, 672 },
                { 19504, 673 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            19470,
            {
                { 19505, 593 },
                { 19506, 595 },
                { 19507, 594 },
                { 19508, 596 },
                { 19509, 597 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            19471,
            {
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
    },
};

const MusicTestTable option_MusicTestList = {
    {
        {
            23809,
            {
                { 23823, 3 },
                { 23824, 9 },
                { 23825, 11 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23810,
            {
                { 23826, 4 },
                { 23827, 7 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23811,
            {
                { 23828, 8 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23812,
            {
                { 23831, 24 },
                { 23832, 25 },
                { 23833, 26 },
                { 23834, 27 },
                { 23835, 28 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23813,
            {
                { 23837, 30 },
                { 23838, 31 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23814,
            {
                { 23840, 13 },
                { 23841, 18 },
                { 23842, 23 },
                { 23843, 36 },
                { 23844, 19 },
                { 23845, 15 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23815,
            {
                { 23846, 16 },
                { 23847, 62 },
                { 23848, 20 },
                { 23849, 21 },
                { 23850, 22 },
                { 23851, 70 },
                { 23852, 71 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23816,
            {
                { 23853, 45 },
                { 23854, 46 },
                { 23855, 47 },
                { 23856, 48 },
                { 23857, 49 },
                { 23858, 50 },
                { 23859, 51 },
                { 23860, 52 },
                { -1, -1 },
            },
        },
        {
            23817,
            {
                { 23861, 53 },
                { 23862, 54 },
                { 23863, 55 },
                { 23864, 56 },
                { 23865, 68 },
                { 23866, 67 },
                { 23867, 66 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23818,
            {
                { 23869, 10 },
                { 23870, 57 },
                { 23871, 58 },
                { 23872, 59 },
                { 23873, 38 },
                { 23874, 33 },
                { 23875, 44 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23819,
            {
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
        {
            23820,
            {
                { 23880, 60 },
                { 23881, 61 },
                { 23882, 72 },
                { 23883, 69 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
            },
        },
    },
};

typedef struct OptionDebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} OptionDebugCam;

// Debug: move a value or the camera with the controller and print it.
u16 option_DebugAdjustB(s32 value) {
    static const char fmtEnd[] = "\n%d\n";
    static const char fmtPos[] = "POS:%4.2f,%4.2f,%4.2f";
    static const char fmtAt[] = "A T:%4.2f,%4.2f,%4.2f";
    static const char fmtUp[] = "U P:%4.2f,%4.2f,%4.2f";
    char buf[256];
    OptionDebugCam *cam;

    HuPrcSleep(3);
    while (TRUE) {
        if (HuPadBtnDown[0] & 0xD010) {
            sprintf(buf, fmtEnd, value);
            break;
        }
        if (HuPadBtnDown[0] & 0x2000) {
            cam = *(OptionDebugCam **)((u8 *)HmfModelData[gCameraList->modelNo].hmf + 0xBC);
            sprintf(buf, fmtPos, cam->pos.x, cam->pos.y, cam->pos.z);
            print8(16, 180, buf);
            sprintf(buf, fmtAt, cam->at.x, cam->at.y, cam->at.z);
            print8(16, 190, buf);
            sprintf(buf, fmtUp, cam->up.x, cam->up.y, cam->up.z);
            print8(16, 200, buf);
        } else {
            sprintf(buf, option_RecordFormat1, value);
            print8(16, 220, buf);
        }
        HuPrcVSleep();
    }
    return HuPadBtnDown[0];
}

// Forget the sound test object.
void option_VoiceClear(void) {
    option_Voice.obj = NULL;
}

// Return whether a sound is being played.
s32 option_VoiceCheck(void) {
    return option_Voice.obj != NULL;
}

// Stop the sound being played.
void option_VoiceStop(void) {
    if (option_Voice.obj != NULL) {
        HmfAnimHide(HmfModelData[option_SceneModelIdGet(2)].hmf);
        HuAudFXStop((s16)option_Voice.arg);
        omDelObj(option_Voice.obj);
        option_Voice.obj = NULL;
    }
}

// Clean up when the sound ends.
void option_VoiceWait(omObjData *obj) {
    if (HuSndSeStateGet(option_Voice.arg) == 0) {
        HmfAnimHide(HmfModelData[option_SceneModelIdGet(2)].hmf);
        HuAudFXStop((s16)option_Voice.arg);
        omDelObj(obj);
        option_Voice.obj = NULL;
    }
}

// Play a sound and animate the speaker.
omObjData *option_VoicePlay(s32 arg) {
    if (option_Voice.obj != NULL) {
        omDelObj(option_Voice.obj);
    }
    option_Voice.obj = omAddObj(6, 0, 0, -1, option_VoiceWait);
    option_Voice.arg = arg;
    HuSndSeStateGet(arg);
    return option_Voice.obj;
}

// Rumble the first controller in short bursts.
void option_RumbleUpdate(omObjData *obj) {
    s32 *counter;
    s32 next;

    if (option_RumbleTimer == 0) {
        RepeatVibrator(0, 5, 0, 5);
    }
    counter = &option_RumbleTimer;
    if (*counter < 11) {
        next = *counter + 1;
    } else {
        next = 0;
    }
    *counter = next;
}

// Start the rumbling.
void option_RumbleStart(void) {
    option_RumbleTimer = 0;
    omAddObj(6, 0, 0, -1, option_RumbleUpdate);
}

typedef struct OptMgEntry {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 type;
    /* 0x05 */ char unk_05[0xF];
} OptMgEntry;
extern OptMgEntry minigameInfoTbl[];

// Return 1 if at least three mini-games of one type (0 to 4) are unlocked. The music test uses
// it to add a track.
s32 option_MgMusicUnlockCheck(void) {
    s16 cnt[9];
    s16 i;
    s32 id;
    s16 type;

    for (i = 0; i < 9; i++) {
        cnt[i] = 0;
    }
    for (i = 0; i < 0x47; i++) {
        type = minigameInfoTbl[i].type;
        id = minigameInfoTbl[i].id;
        if ((id == 0x70) | (id == -1)) {
            continue;
        }
        if ((i == 0x1B) | (i == 8)) {
            continue;
        }
        if (i == 0x10) {
            continue;
        }
        if (type < 5 && GWMgUnlockCheck(i)) {
            cnt[type]++;
            if (cnt[type] >= 3) {
                return 1;
            }
        }
    }
    return 0;
}
