#include "common.h"
#include "sldebug.h"

// Print the menu text and the current choices
void sldebug_MenuDraw(omObjData *); /* extern */

// Read the pad: menu keys and camera controls
void sldebug_PadUpdate(omObjData *); /* extern */

// Put the camera back to its starting position
void sldebug_CameraReset(void);        /* extern */

// Start the fade out when exit is chosen
void sldebug_ExitCheck(omObjData *); /* extern */

// Set up the debug menu
void sldebug_OvlMain(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x2D);
    omInitObjMan(0x33, 0xA);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0U);
    omAddObj(0x2710, 0, 0, -1, sldebug_ExitCheck);
    HmfLightMaxSet(4);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    sldebug_StartRot.x = sldebug_StartRot.y = sldebug_StartRot.z = 0.0f;
    sldebug_StartZoom = 400.0f;
    sldebug_StartCenter.x = sldebug_StartCenter.z = 0.0f;
    sldebug_StartCenter.y = 150.0f;
    gCameraList->fov[0] = 45.0f;
    sldebug_CameraReset();
    omAddObj(0x7D0, 0xA, 0xA, -1, sldebug_MenuDraw);
    omAddObj(0x7D0, 0, 0, -1, sldebug_PadUpdate);
    WipeCreateIn(0, 0x10);
    D_800CD280_main = 1;
    SLLoadStory();
    HuAudSeqPlay(8);
}

extern s32 fontcolor;
extern u16 D_800D5558_main[];
void SLSaveCommon(s32);

// Print the menu text and the current choices
void sldebug_MenuDraw(omObjData *obj) {
    char *storyNames[13] = {
        "STORY NO.00",
        "STORY NO.01",
        "STORY NO.02",
        "STORY NO.03",
        "STORY NO.04",
        "STORY NO.05",
        "STORY NO.06",
        "STORY NO.07",
        "STORY NO.08",
        "STORY NO.09",
        "STORY NO.10",
        "STORY NO.11",
        "STORY NO.12",
    };
    char *heroNames[6] = {
        "STORY HERO  MARIO",
        "STORY HERO  LUIGI",
        "STORY HERO  PEACH",
        "STORY HERO  YOSHI",
        "STORY HERO  WARIO",
        "STORY HERO  DONKEY",
    };
    char *diffNames[4] = {
        "STORY DIFF  EASY",
        "STORY DIFF  NORMAL",
        "STORY DIFF  HARD",
        "STORY DIFF  VERYHARD",
    };
    s16 i;

    fontcolor = 15;
    print8(70, 80, "ALL MINIGAME ENABLE");
    print8(70, 90, "WLUIGI & DAISY ENABLE");
    print8(70, 100, storyNames[sldebug_StoryNo]);
    print8(70, 110, heroNames[sldebug_HeroNo]);
    print8(70, 120, diffNames[sldebug_DiffNo]);
    print8(70, 130, "WLUIGILAND & REVKUNMAP ENABLE");
    print8(70, 140, "EXIT");
    if (D_800D0590_main[0] & 0x800) {
        HuAudFXPlay(1);
        if (--sldebug_CursorNo < 0) {
            sldebug_CursorNo = 6;
        }
    } else if (D_800D0590_main[0] & 0x400) {
        HuAudFXPlay(1);
        if (++sldebug_CursorNo >= 7) {
            sldebug_CursorNo = 0;
        }
    } else if (D_800D0590_main[0] & 0x200) {
        switch (sldebug_CursorNo) {
            case 2:
                HuAudFXPlay(1);
                if (--sldebug_StoryNo < 0) {
                    sldebug_StoryNo = 12;
                }
                break;
            case 3:
                HuAudFXPlay(1);
                if (--sldebug_HeroNo < 0) {
                    sldebug_HeroNo = 5;
                }
                break;
            case 4:
                HuAudFXPlay(1);
                if (--sldebug_DiffNo < 0) {
                    sldebug_DiffNo = 3;
                }
                break;
        }
    } else if (D_800D0590_main[0] & 0x100) {
        switch (sldebug_CursorNo) {
            case 2:
                HuAudFXPlay(1);
                if (++sldebug_StoryNo >= 13) {
                    sldebug_StoryNo = 0;
                }
                break;
            case 3:
                HuAudFXPlay(1);
                if (++sldebug_HeroNo >= 6) {
                    sldebug_HeroNo = 0;
                }
                break;
            case 4:
                HuAudFXPlay(1);
                if (++sldebug_DiffNo >= 4) {
                    sldebug_DiffNo = 0;
                }
                break;
        }
    } else if (D_800D5558_main[0] & 0x8000) {
        if (sldebug_ItemExec() == 0) {
            return;
        }
        if (sldebug_ExitReq != 0) {
            GwStory.unk0 = sldebug_StoryNo;
            for (i = 0; i < 13; i++) {
                if (i < sldebug_StoryNo) {
                    GwStory.unk3[i] = 4;
                } else {
                    GwStory.unk3[i] = 0;
                }
            }
            if (sldebug_StoryNo == 12) {
                GwStory.unkF = 4;
            }
            GwStory.unk2 = sldebug_DiffNo;
            GwStory.unk1 = sldebug_HeroNo;
            _ClearFlag(0x28);
            _SetFlag(0x18);
            GwSystem.playMode = 4;
            if (sldebug_StageKindList[sldebug_StoryNo] == 0) {
                sldebug_ExitStat = 2;
                GwSystem.playMode = 5;
            } else if (sldebug_StageKindList[sldebug_StoryNo] == 1) {
                sldebug_ExitStat = 0x4000;
                GwSystem.playMode |= 2;
            } else {
                sldebug_ExitStat = 4;
            }
            SLSaveStory(1);
        } else {
            SLSaveCommon(1);
        }
        sldebug_ExitF = 1;
        obj->func = (void *)sldebug_Stub;
        return;
    }
    print8(60, sldebug_CursorNo * 10 + 80, ">");
}

// Does nothing
void sldebug_Stub(void) {
}

// Run the chosen menu item; returns 1 for the exit item. The first item unlocks every third
// minigame, or all of them while A is held.
s32 sldebug_ItemExec(void) {
    s16 i;

    HuAudFXPlay(2);
    switch (sldebug_CursorNo) {
        case 0:
            _SetFlag(0x1D);
            if ((u16)D_800CDA7C_main[0] & 0x8000) {
                for (i = 0; i < 0x48; i++) {
                    GWMgUnlockSet(i);
                }
            } else {
                for (i = 0; i < 0x48; i += 3) {
                    GWMgUnlockSet(i);
                }
            }
            _SetFlag(0x1E);
            _SetFlag(0x1F);
            break;
        case 1:
            _SetFlag(0x2E);
            _SetFlag(0x2F);
            break;
        case 2:
        case 3:
        case 4:
            sldebug_ExitReq = 1;
            break;
        case 5:
            _SetFlag(0x30);
            _SetFlag(0x31);
            break;
        case 6:
            return 1;
    }
    return 0;
}

// Read the pad: menu keys and camera controls
void sldebug_PadUpdate(omObjData *obj) {
    char buf[0x100];
    f32 speed;
    f32 rx;
    f32 ry;
    f32 dx;
    f32 dz;
    f32 invLen;
    f32 sideZ;

    if (D_800D5558_main[0] & 0x10) {
        sldebug_DispToggle ^= 1;
    }
    if (D_800CDA7C_main[0] & 0x1000) {
        sldebug_CameraReset();
    }
    if (D_800CDA7C_main[0] & 8) {
        CZoom = (D_800CDA7C_main[0] & 0x2000) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((D_800CDA7C_main[0] & 4) && CZoom - 10.0f != 0.0f) {
        CZoom = (D_800CDA7C_main[0] & 0x2000) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = sldebug_CameraRot.x;
    ry = sldebug_CameraRot.y;
    speed = (D_800CDA7C_main[0] & 0x2000) ? 5.0f : 2.0f;
    ry += (-D_800CBB6E_main[0] / 30) * speed;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    sldebug_CameraRot.y = ry;
    rx += (s8)(D_800D20A1_main[0] / 30) * speed;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    sldebug_CameraRot.x = rx;
    CRot.x = (s16)sldebug_CameraRot.x;
    CRot.y = (s16)sldebug_CameraRot.y;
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
    if (sldebug_DispToggle != 0) {
        sprintf(buf, "CROT %4.1f,%4.1f,%4.1f", CRot.x, CRot.y, CRot.z);
        print8(0x20, 0xB4, buf);
        sprintf(buf, "INT %4.1f,%4.1f,%4.1f", Center.x, Center.y, Center.z);
        print8(0x20, 0xBE, buf);
        sprintf(buf, "CZOOM %4.1f", CZoom);
        print8(0x20, 0xC8, buf);
    }
}

// Put the camera back to its starting position
void sldebug_CameraReset(void) {
    CRot = sldebug_StartRot;
    sldebug_CameraRot = CRot;
    CZoom = sldebug_StartZoom;
    Center = sldebug_StartCenter;
}

// Start the fade out when exit is chosen
void sldebug_ExitCheck(omObjData *obj) {
    if (sldebug_ExitF != 0 || D_800D530C_main != 0) {
        WipeCreateOut(0, 8);
        obj->func = (void *)sldebug_ExitWait;
        HuAudSeqFadeOut(60);
    }
}

// Leave for the next overlay once the fade is done
void sldebug_ExitWait(void) {
    if (WipeStatGet() == 0) {
        omOvlGotoEx(0x58, 0, 0x81U);
    }
}
