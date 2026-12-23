// A debug menu that edits the scene lights, and two mode select bytes.

#include "common.h"

// A debug menu that edits the scene lights, plus two unrelated bytes used by the
// mode select screen.
// dbgLightNo is the light being edited, dbgLightItemNo the cursor (2 rows of 3),
// dbgLightMenuMode is 1 while the stick is turning the light direction.
typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 stat;
    /* 0x04 */ s8 x;
    /* 0x05 */ s8 y;
    /* 0x06 */ s8 z;
} LightDbgEntry; // Size 7

typedef struct {
    /* 0x00 */ s16 num;
    /* 0x02 */ LightDbgEntry light[8];
} LightDbgData;

typedef struct {
    u16 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u32 unk_14;
} DbgRect;

extern s16 dbgLightNo;
extern s8 LightDebugBlinkStep;
extern char *D_800A166C_main[];
extern DbgRect pfWinData[];
extern LightDbgData *Hu3DLightWork;
extern u16 HuPadBtnRep[];
extern s32 fontcolor;
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set);

extern s8 HuModeSelByte1;
extern s8 HuModeSelByte2;
extern omObjData *LightDebugObj;
extern s16 dbgLightItemNo;
extern u8 LightDebugBlink;
extern u8 dbgLightMenuMode;
extern s16 dbgLightItemXTbl[];
extern s16 dbgLightItemYTbl[];
extern s16 dbgLightItemWTbl[];
extern s16 dbgLightItemHTbl[];
void pfWinClose(s16);
void LightDebugUpdate(omObjData *);
s16 pfWinOpen(s32, s32, s32, s32, s32);

// Read the first mode select byte.
s32 func_800465D0_main(void) {
    return HuModeSelByte1;
}

// Set the first mode select byte.
void HuModeSelByte1Set(u8 value) {
    HuModeSelByte1 = value;
}

// Read the second mode select byte.
s8 func_800465E8_main(void) {
    return HuModeSelByte2;
}

// Set the second mode select byte.
void func_800465F4_main(u8 value) {
    HuModeSelByte2 = value;
}

// Open the light menu.
void LightDebugOpen(void) {
    s16 *work;

    LightDebugObj = omAddObj(0x7FD0, 0, 0, -1, LightDebugUpdate);
    omSetStatBit(LightDebugObj, 0xA0);
    work = OM_GET_WORK_PTR(LightDebugObj, s16);
    work[0] = pfWinOpen(14, 14, 0x132, 0x22, 0xDF70);
    work[4] = pfWinOpen(dbgLightItemXTbl[dbgLightItemNo], dbgLightItemYTbl[dbgLightItemNo], dbgLightItemWTbl[dbgLightItemNo],
                                 dbgLightItemHTbl[dbgLightItemNo], (LightDebugBlink << 24) | 0x80);
    dbgLightMenuMode = 0;
}

// Close the light menu.
void LightDebugClose(void) {
    omObjData *obj = LightDebugObj;

    if (obj != NULL) {
        s16 *work = OM_GET_WORK_PTR(obj, s16);

        pfWinClose(work[0]);
        pfWinClose(work[4]);
        omDelObj(LightDebugObj);
        LightDebugObj = NULL;
    }
}

// Light menu update. Cells: light number, direction, on/off, red, green, blue.
// C up and down change a value by 1, C left and right by 5.
// Turning the direction uses the new x to compute y and z.
void LightDebugUpdate(omObjData *obj) {
    s16 *work0;
    s16 *work1;
    char *str;
    s16 row;
    s16 col;
    u16 btn;
    f32 x;
    f32 y;
    f32 z;
    f32 rotY;
    f32 rotX;
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;

    work0 = OM_GET_WORK_PTR(LightDebugObj, s16);
    work1 = &work0[4];
    str = D_800A166C_main[(Hu3DLightWork->light[dbgLightNo].stat ^ 1) & 1];
    fontcolor = 14;
    sprintf(omDbgStrBuf, "LIGHT%1d DIR%4d,%4d,%4d  STAT %s", dbgLightNo,
            Hu3DLightWork->light[dbgLightNo].x, Hu3DLightWork->light[dbgLightNo].y,
            Hu3DLightWork->light[dbgLightNo].z, str);
    print8(16, 16, omDbgStrBuf);
    sprintf(omDbgStrBuf, "COLOR    RED %3d GREEN %3d BLUE %3d", Hu3DLightWork->light[dbgLightNo].r,
            Hu3DLightWork->light[dbgLightNo].g, Hu3DLightWork->light[dbgLightNo].b);
    print8(16, 24, omDbgStrBuf);
    switch (dbgLightMenuMode) {
        case 0:
            if ((HuPadBtnDown[0] & 0x8000) && dbgLightItemNo == 1) {
                pfWinData[work0[0]].unk_14 = 0x7070;
                LightDebugBlink = 0xF0;
                LightDebugBlinkStep = -4;
                dbgLightMenuMode = 1;
                break;
            }
            LightDebugBlink += LightDebugBlinkStep;
            if (LightDebugBlinkStep < 0) {
                if (LightDebugBlink <= 0x80) {
                    LightDebugBlinkStep = 4;
                }
            } else if (LightDebugBlink >= 0xF0) {
                LightDebugBlinkStep = -4;
            }
            btn = ContBtnRep[0];
            row = dbgLightItemNo / 3;
            col = dbgLightItemNo % 3;
            if (btn & 0x200) {
                if (col == 0) {
                    dbgLightItemNo = row * 3 + 2;
                } else {
                    dbgLightItemNo--;
                }
            } else if (btn & 0x100) {
                if (col == 2) {
                    dbgLightItemNo = row * 3;
                } else {
                    dbgLightItemNo++;
                }
            } else if (btn & 0x800) {
                if (row == 0) {
                    dbgLightItemNo = col + 3;
                } else {
                    dbgLightItemNo -= 3;
                }
            } else if (btn & 0x400) {
                if (row == 1) {
                    dbgLightItemNo = col;
                } else {
                    dbgLightItemNo += 3;
                }
            }
            switch (dbgLightItemNo) {
                case 0:
                    if ((HuPadBtnRep[0] & 4) && dbgLightNo >= 2) {
                        dbgLightNo--;
                    }
                    if ((HuPadBtnRep[0] & 8) && dbgLightNo < Hu3DLightWork->num) {
                        dbgLightNo++;
                    }
                    break;
                case 2:
                    if (HuPadBtnRep[0] & 0x800C) {
                        if (Hu3DLightWork->light[dbgLightNo].stat & 1) {
                            HmfLightStatSet(dbgLightNo, 1, 0);
                        } else {
                            HmfLightStatSet(dbgLightNo, 1, 1);
                        }
                    }
                    break;
                case 3:
                    if (HuPadBtnRep[0] & 4) {
                        Hu3DLightWork->light[dbgLightNo].r--;
                    }
                    if (HuPadBtnRep[0] & 8) {
                        Hu3DLightWork->light[dbgLightNo].r++;
                    }
                    if (HuPadBtnRep[0] & 2) {
                        Hu3DLightWork->light[dbgLightNo].r -= 5;
                    }
                    if (HuPadBtnRep[0] & 1) {
                        Hu3DLightWork->light[dbgLightNo].r += 5;
                    }
                    break;
                case 4:
                    if (HuPadBtnRep[0] & 4) {
                        Hu3DLightWork->light[dbgLightNo].g--;
                    }
                    if (HuPadBtnRep[0] & 8) {
                        Hu3DLightWork->light[dbgLightNo].g++;
                    }
                    if (HuPadBtnRep[0] & 2) {
                        Hu3DLightWork->light[dbgLightNo].g -= 5;
                    }
                    if (HuPadBtnRep[0] & 1) {
                        Hu3DLightWork->light[dbgLightNo].g += 5;
                    }
                    break;
                case 5:
                    if (HuPadBtnRep[0] & 4) {
                        Hu3DLightWork->light[dbgLightNo].b--;
                    }
                    if (HuPadBtnRep[0] & 8) {
                        Hu3DLightWork->light[dbgLightNo].b++;
                    }
                    if (HuPadBtnRep[0] & 2) {
                        Hu3DLightWork->light[dbgLightNo].b -= 5;
                    }
                    if (HuPadBtnRep[0] & 1) {
                        Hu3DLightWork->light[dbgLightNo].b += 5;
                    }
                    break;
            }
            break;
        case 1:
            if (HuPadBtnDown[0] & 0xC000) {
                dbgLightMenuMode = 0;
                pfWinData[work0[0]].unk_14 = 0xDF70;
            }
            x = Hu3DLightWork->light[dbgLightNo].x;
            y = Hu3DLightWork->light[dbgLightNo].y;
            z = Hu3DLightWork->light[dbgLightNo].z;
            rotY = -HuPadStkX[0] / 10;
            if (rotY >= 360.0f) {
                rotY -= 360.0f;
            } else if (rotY < 0.0f) {
                rotY += 360.0f;
            }
            rotX = -HuPadStkY[0] / 10;
            if (rotX >= 360.0f) {
                rotX -= 360.0f;
            } else if (rotX < 0.0f) {
                rotX += 360.0f;
            }
            sinX = sindf(rotX);
            cosX = cosdf(rotX);
            sinY = sindf(rotY);
            cosY = cosdf(rotY);
            x = x * cosY - z * sinY;
            y = x * sinX * sinY + y * cosX + z * sinX * cosY;
            z = x * cosX * sinY - y * sinX + z * cosX * cosY;
            HmfLightDirSet(dbgLightNo, x, y, z);
            break;
    }
    pfWinData[work1[0]].unk_14 = (LightDebugBlink << 24) | 0x80;
    pfWinData[work1[0]].unk_04 = dbgLightItemXTbl[dbgLightItemNo];
    pfWinData[work1[0]].unk_08 = dbgLightItemYTbl[dbgLightItemNo];
    pfWinData[work1[0]].unk_0C = dbgLightItemWTbl[dbgLightItemNo];
    pfWinData[work1[0]].unk_10 = dbgLightItemHTbl[dbgLightItemNo];
}
