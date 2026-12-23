#include "common.h"
#include "coconutConk.h"

// Overlay entry.
void coconutConk_OverlayMain(void) {
    coconutConk_Init();
}

// Adds to an angle and wraps it to 0-360.
f32 coconutConk_WrapAngle(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Clears the slot table.
void coconutConk_ClearSlots(void) {
    CoconutConkSlot *work;
    u32 i;

    for (i = 0, work = coconutConk_Slots; i < 50; i++, work++) {
        work->obj = NULL;
        work->unused_04 = 0;
        work->comWait = 0;
        work->comStick = 0;
        work->unused_0A = 0;
        work->unused_0C = 0;
        work->unused_0E = 0;
        work->unused_10 = 0;
        work->unused_12 = 0;
        work->unused_14 = 0;
        work->unused_16 = 0;
        work->animFrame = 0;
        work->unused_1C = 0;
        work->unused_20 = 0;
        work->unused_24 = 0;
        work->unused_28 = 0;
        work->unused_2C = 0;
        work->unused_30 = 0;
        work->unused_34 = 0;
        work->unused_38 = 0;
        work->unused_3C = 0;
        work->unused_40 = -1;
        work->unused_42 = -1;
        work->unused_44.x = work->unused_44.y = work->unused_44.z = 0.0f;
        work->unused_50.x = work->unused_50.y = work->unused_50.z = 0.0f;
        work->unused_5C.x = work->unused_5C.y = work->unused_5C.z = 0.0f;
        work->unused_68 = 0.0f;
        work->unused_6C = 0.0f;
        work->unused_70 = 0.0f;
        work->unused_74 = 0.0f;
        work->unused_78.x = work->unused_78.y = work->unused_78.z = 0.0f;
    }
}

// Clears one player's controller input.
void coconutConk_ClearInput(s32 playerNo) {
    D_800CDA7C_main[GwPlayer[playerNo].pad] = 0;
    D_800D5558_main[GwPlayer[playerNo].pad] = 0;
    D_800CBB6E_main[GwPlayer[playerNo].pad] = 0;
    D_800D20A1_main[GwPlayer[playerNo].pad] = 0;
}

// Sets the game phase.
void coconutConk_SetPhase(u8 phase) {
    coconutConk_Phase = phase;
}

// Moves a height by the fall speed, then changes the speed.
f32 coconutConk_ApplyGravity(f32 height, f32 *speed, f32 gravity) {
    f32 oldSpeed;

    oldSpeed = *speed;
    *speed = oldSpeed - gravity;
    return height + oldSpeed;
}

// Plays one of the solo player's face texture animations.
void coconutConk_SetSoloFace(omObjData *obj, u8 anim) {
    u8 chr = GwPlayer[obj->work[0]].chr;

    HmfAnimKill(coconutConk_FaceAnim);
    coconutConk_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, coconutConk_FaceData[anim], 0, coconutConk_FacePartNames[chr]);
}

// Does nothing.
void coconutConk_UpdateBounds(void) {
}

// Sets up the object that limits where the team can walk.
void coconutConk_InitBounds(omObjData *obj) {
    CoconutConkBoundsWork *work;

    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
    work = HuMemAllocTag(sizeof(CoconutConkBoundsWork), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(CoconutConkBoundsWork));
    work->unused03 = 1;
    work->unused04 = 0;
    work->unused06 &= ~0x200;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, D_800EB73C_minigame);
    MgObjBoxSet(D_800EC1C0_minigame[0], 512.0f, -1000.0f, -285.0f, 1000.0f, -165.0f);
    obj->func = (void (*)(omObjData *))coconutConk_UpdateBounds;
}

// Adds the bounds object.
void coconutConk_CreateBounds(void) {
    omObjData *obj = omAddObj(1000, 1, 10, -1, coconutConk_InitBounds);

    obj->work[0] = 0;
    coconutConk_Slots[0].obj = obj;
}

// Draws the 320 by 112 picture in strips.
void coconutConk_DrawPanel(Gfx **gfxp, s32 unused1, s32 unused2) {
    Gfx *gfx;
    s32 i;
    s32 x;
    s32 y;

    gfx = *gfxp;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, 0x3F0604);
    gSPSetGeometryMode(gfx++, 0x200404);
    gDPSetCombine(gfx++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 255);
    gDPSetRenderMode(gfx++, 0x553048, 0);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, coconutConk_PanelImage->unk0C);
    i = 0;
    y = 128;
    x = 0;
    for (; i < 0x70; i += 4) {
        gDPLoadTextureTile(gfx++, coconutConk_PanelImage->unk08, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 0, 0, i, 320, i + 4, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, 320 << 2, 4 << 2);
        gSPTextureRectangle(gfx++, x << 2, (y + i) << 2, (x + 320) << 2, (y + i + 4) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    *gfxp = gfx;
}

// Does nothing.
void coconutConk_UpdatePanel(void) {
}

// Creates the panel sprite and its draw hook.
void coconutConk_InitPanel(omObjData *obj) {
    coconutConk_PanelSpriteData = espFileLoad(0x23000D);
    coconutConk_PanelSprite = InitEspriteSlot(coconutConk_PanelSpriteData, 0, 0);
    espAttrSet(coconutConk_PanelSprite, 0x4000);
    coconutConk_PanelX = 160.0f;
    coconutConk_PanelY = 67.0f;
    espPosSet(coconutConk_PanelSprite, 160, 67);
    coconutConk_PanelImage = HuSprResGet(espFileLoad(0x23000E));
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, coconutConk_DrawPanel, 2), 1);
    obj->func = (void (*)(omObjData *))coconutConk_UpdatePanel;
}

// Adds the panel object.
void coconutConk_CreatePanel(void) {
    omObjData *obj = omAddObj(900, 1, 10, -1, coconutConk_InitPanel);

    obj->work[0] = 0;
    coconutConk_Slots[1].obj = obj;
}

// Does nothing.
void coconutConk_UpdateFrame(void) {
}

// Creates a sprite near the bottom of the screen.
void coconutConk_InitFrame(omObjData *obj) {
    s16 sprite = espFileLoad(0x23000F);

    coconutConk_FrameSpriteData = sprite;
    coconutConk_FrameSprite = InitEspriteSlot(sprite, 0, 0);
    espAttrSet(coconutConk_FrameSprite, 0);
    coconutConk_FrameX = 160.0f;
    coconutConk_FrameY = 219.0f;
    espPosSet(coconutConk_FrameSprite, 160, 219);
    obj->func = (void (*)(omObjData *))coconutConk_UpdateFrame;
}

// Adds the frame sprite object.
void coconutConk_CreateFrame(void) {
    omObjData *obj = omAddObj(950, 1, 10, -1, coconutConk_InitFrame);

    obj->work[0] = 0;
    coconutConk_Slots[3].obj = obj;
}

// Animates the model in view 0.
void coconutConk_UpdatePanelModel(omObjData *obj) {
    CoconutConkSlot *work = &coconutConk_Slots[4];

    if (omPauseChk() + D_800D6A90_main == 0) {
        coconutConk_PanelTime += 0.2f;
    }
    Hu3DModelObjTexScrollSet(obj->model[0], 0, work->animFrame, coconutConk_PanelAnims[0], coconutConk_PanelAnims[1], coconutConk_PanelPartName, 0);
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
}

// Creates the model in view 0.
void coconutConk_InitPanelModel(omObjData *obj) {
    obj->model[0] = ModelRead3(0x230004, 0x289);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    HuTexSizeGet(coconutConk_PanelAnimFiles, coconutConk_PanelAnims);
    coconutConk_PanelTime = 0;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = coconutConk_UpdatePanelModel;
}

// Adds that model's object.
void coconutConk_CreatePanelModel(void) {
    omObjData *obj = omAddObj(860, 1, 0, -1, coconutConk_InitPanelModel);

    obj->work[0] = 0;
    coconutConk_Slots[4].obj = obj;
    omSetStatBit(obj, 0xA0);
}

// Grows and shrinks two background models in opposite phase.
void coconutConk_UpdatePulse(omObjData *obj) {
    CoconutConkPulse *p = &coconutConk_Pulse;

    switch (p->state) {
        case 0:
            p->scaleA += 0.005f;
            p->scaleB -= 0.005f;
            if (p->scaleA > 1.1f) {
                p->state = 1;
            }
            break;
        case 1:
            p->scaleA -= 0.005f;
            p->scaleB += 0.005f;
            if (p->scaleA < 1.0f) {
                p->state = 0;
            }
            break;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = p->scaleA;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], p->scaleB, p->scaleB, p->scaleB);
}

// Creates the two pulsing models.
void coconutConk_InitPulse(omObjData *obj) {
    obj->model[0] = ModelRead3(0x230005, 0x289);
    obj->model[1] = ModelRead3(0x230005, 0x289);
    obj->trans.x = -400.0f;
    obj->trans.y = 700.0f;
    obj->trans.z = -1000.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], 450.0f, 750.0f, -1000.0f);
    coconutConk_PulseScaleA = 1.0f;
    coconutConk_PulseScaleB = 1.0f;
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->func = coconutConk_UpdatePulse;
}

// Adds the pulsing model object.
void coconutConk_CreatePulse(void) {
    omObjData *obj = omAddObj(870, 5, 10, -1, coconutConk_InitPulse);

    obj->work[0] = 0;
    coconutConk_Slots[5].obj = obj;
}

// Plays a tree's motion once when asked.
void coconutConk_UpdateTree(omObjData *obj) {
    CoconutConkTreeState *slot = (CoconutConkTreeState *)&coconutConk_Trees[obj->work[0]];

    switch (slot->state) {
        case 0:
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            break;
        case 1:
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 == HmfModelData[obj->model[0]].unk40) {
                slot->state = 0;
            }
            break;
    }
}

// Creates one tree.
void coconutConk_InitTree(omObjData *obj) {
    if (obj->work[0] % 3 == 0) {
        obj->model[0] = ModelRead3(0x230001, 0x299);
    }
    if (obj->work[0] % 3 == 1) {
        obj->model[0] = ModelRead3(0x230003, 0x299);
    }
    if (obj->work[0] % 3 == 2) {
        obj->model[0] = ModelRead3(0x23000C, 0x299);
    }
    obj->trans.x = coconutConk_TreeX[obj->work[0]];
    obj->trans.y = 0.0f;
    obj->trans.z = -225.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    obj->func = coconutConk_UpdateTree;
}

// Adds the six trees.
void coconutConk_CreateTrees(void) {
    u8 i;
    CoconutConkObjState *slot;
    omObjData *obj;

    for (i = 0; i < 6; i++) {
        slot = &coconutConk_Trees[i];
        obj = omAddObj(850, 1, 10, -1, coconutConk_InitTree);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Appear, fall, then blink away after landing or hitting.
void coconutConk_UpdateCoconut(omObjData *obj) {
    CoconutConkCoconut *coconut = (CoconutConkCoconut *)&coconutConk_Coconuts[obj->work[0]];
    s16 snd;
    s16 pan;

    switch (coconut->state) {
        case 0:
            Hu3DMotionTimeSet(obj->model[0], 0.0f);
            Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            coconut->timer++;
            obj->trans.y = 422.0f - (coconut->timer & 1) * 10.0f;
            if (coconut->timer > 0) {
                coconut->state = 2;
                coconut->timer = 0;
                obj->trans.y = 422.0f;
            }
            break;
        case 2:
            obj->trans.y -= coconut->fallSpeed;
            coconut->fallSpeed += 1.5f;
            obj->trans.z += 4.0f;
            if (obj->trans.y < 0.0f) {
                obj->trans.y = 0.0f;
                coconut->state = 3;
                coconut->fallSpeed = 0.0f;
                MgPlayerEffectPlay(obj, 1, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
            }
            break;
        case 3:
            if (coconut->timer == 0) {
                Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                snd = HuAudFXPlay(coconutConk_LandSound);
                pan = (obj->trans.x + 390.0f) * 0.165f;
                if (pan < 0) {
                    pan = 0;
                } else if (pan > 127) {
                    pan = 127;
                }
                HuAudFXPanSet(snd, pan);
            }
            coconut->timer++;
            if ((coconut->timer & 3) < 3) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            if (coconut->timer >= 16) {
                coconutConk_ActiveDrops--;
                coconut->state = 0;
                coconut->timer = 0;
                obj->trans.z = -200.0f;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            }
            break;
        // The coconut that hit. The pan is worked out as in case 3 but not used.
        case 4:
            if (coconut->timer == 0) {
                Hu3DMotionSpeedSet(obj->model[0], 2.0f);
                snd = HuAudFXPlay(coconutConk_HitSound);
                pan = (obj->trans.x + 390.0f) * 0.165f;
                if (pan < 0) {
                    pan = 0;
                } else if (pan > 127) {
                    pan = 127;
                }
            }
            coconut->timer++;
            if ((coconut->timer & 3) < 3) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            if (coconut->timer >= 16) {
                coconutConk_ActiveDrops--;
                coconut->state = 0;
                coconut->timer = 0;
                obj->trans.z = -200.0f;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
            }
            break;
    }
}

// Object update for a coconut.
void coconutConk_RunCoconut(omObjData *obj) {
    coconutConk_UpdateCoconut(obj);
}

// Creates one coconut, of one of three looks.
void coconutConk_InitCoconut(omObjData *obj) {
    if ((u32)obj->work[0] < 3) {
        obj->model[0] = ModelRead3(0x23000B, 0x289);
    }
    if ((u32)(obj->work[0] - 3) < 3) {
        obj->model[0] = ModelRead3(0x23000A, 0x289);
    }
    if ((u32)obj->work[0] >= 6) {
        obj->model[0] = ModelRead3(0x230002, 0x289);
    }
    obj->trans.x = obj->trans.y = 0.0f;
    obj->trans.z = -200.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->model[1] = ModelRead3(7, 0x2AD);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->func = (void (*)(omObjData *))coconutConk_RunCoconut;
}

// Adds the nine coconuts.
void coconutConk_CreateCoconuts(void) {
    u8 i;
    CoconutConkObjState *slot;
    omObjData *obj;

    for (i = 0; i < 9; i++) {
        slot = &coconutConk_Coconuts[i];
        obj = omAddObj(800, 5, 10, -1, coconutConk_InitCoconut);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

// Chooses a COM solo player's direction. A higher level reacts on more frames. It heads for the
// middle of the widest gap when a team player is overhead, keeps moving under a coconut (only the
// first three are checked), and otherwise brakes.
void coconutConk_ComSolo(omObjData *obj) {
    f32 gap[4];
    f32 xs[3];
    CoconutConkSoloWork *solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;
    u16 player = obj->work[0];
    f32 goal = 0.0f;
    u8 dir = rand8();
    u8 danger;
    u8 left;
    u8 mid;
    u8 right;
    u8 widest;
    CoconutConkObjState *slot;
    CoconutConkObjState *nutSlot;
    omObjData *other;
    omObjData *nut;
    s16 i;
    s16 j;

    if ((GwPlayer[player].cpu_difficulty == 0 && dir < 50) || (GwPlayer[player].cpu_difficulty == 1 && dir < 150) ||
        (GwPlayer[player].cpu_difficulty == 2 && dir < 180) || (GwPlayer[player].cpu_difficulty == 3 && dir < 255)) {
        danger = 0;
        for (i = 0; i < 3; i++) {
            slot = &coconutConk_Team[i];
            other = slot->obj;
            xs[i] = other->trans.x;
            if (other->trans.x + 39.0f > obj->trans.x - 40.0f && other->trans.x - 39.0f < obj->trans.x + 40.0f) {
                danger = 1;
            }
        }
        for (i = 0; i < 3; i++) {
            nutSlot = &coconutConk_Coconuts[i];
            nut = nutSlot->obj;
            if (nutSlot->state == 1 || nutSlot->state == 2) {
                if (nut->trans.x + 29.0f > obj->trans.x - 40.0f && nut->trans.x - 29.0f < obj->trans.x + 40.0f) {
                    danger = 2;
                }
            }
        }
        if (danger == 1) {
            left = 0;
            mid = 0;
            right = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 3; j++) {
                    if (xs[left] > xs[j]) {
                        left = j;
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 3; j++) {
                    if (xs[right] < xs[j]) {
                        right = j;
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                if (i != left && i != right) {
                    mid = i;
                }
            }
            gap[0] = fabs(-450.0f - xs[left]);
            gap[1] = fabs(xs[left] - xs[mid]);
            gap[2] = fabs(xs[mid] - xs[right]);
            gap[3] = fabs(xs[right] - 450.0f);
            widest = 0;
            for (i = 0; i < 3; i++) {
                if (gap[i] < gap[i + 1]) {
                    widest = i + 1;
                }
            }
            switch (widest) {
                case 0:
                    goal = (xs[left] + -450.0f) * 0.5f;
                    break;
                case 1:
                    goal = (xs[left] + xs[mid]) * 0.5f;
                    break;
                case 2:
                    goal = (xs[mid] + xs[right]) * 0.5f;
                    break;
                case 3:
                    goal = (xs[right] + 450.0f) * 0.5f;
                    break;
            }
            if (obj->trans.x > goal + 60.0f) {
                dir = 1;
            } else if (obj->trans.x < goal - 60.0f) {
                dir = 2;
            }
        }
        if (danger == 2) {
            if (solo->velocity <= 0.0f) {
                dir = 1;
            } else {
                dir = 2;
            }
        }
        if (danger == 0) {
            if (solo->velocity > 0.0f) {
                dir = 1;
            } else if (solo->velocity < 0.0f) {
                dir = 2;
            }
        }
    }
    solo->comWait--;
    if (solo->comWait <= 0) {
        solo->comWait = 0;
    }
    if (dir == 0) {
        solo->input = 0;
    }
    if (dir % 5 == 1 && solo->comWait == 0) {
        solo->input = 1;
        switch (GwPlayer[player].cpu_difficulty) {
            case 0:
                solo->comWait = 30;
                break;
            case 1:
                solo->comWait = 10;
                break;
            case 2:
                solo->comWait = 7;
                break;
            case 3:
                solo->comWait = 1;
                break;
        }
    }
    if (dir % 5 == 2 && solo->comWait == 0) {
        solo->input = 2;
        switch (GwPlayer[player].cpu_difficulty) {
            case 0:
                solo->comWait = 30;
                break;
            case 1:
                solo->comWait = 10;
                break;
            case 2:
                solo->comWait = 7;
                break;
            case 3:
                solo->comWait = 1;
                break;
        }
    }
}

// COM control of the solo player.
void coconutConk_UpdateSoloCom(omObjData *obj) {
    coconutConk_ComSolo(obj);
}

// Human control of the solo player.
void coconutConk_ReadSoloStick(omObjData *obj) {
    CoconutConkSoloWork *solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;

    solo->input = 0;
    if (D_800CBB6E_main[obj->work[3]] < -29) {
        solo->input = 1;
    }
    if (D_800CBB6E_main[obj->work[3]] >= 30) {
        solo->input = 2;
    }
}

// Moves the solo player during the arrival.
void coconutConk_MoveSoloIntro(omObjData *obj) {
    CoconutConkSoloWork *solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;

    switch (coconutConk_SoloInput) {
        case 0:
            if (solo->velocity < 0.0f) {
                solo->velocity += 0.05;
            }
            if (solo->velocity > 0.0f) {
                solo->velocity -= 0.05;
            }
            if ((s16)solo->velocity == 0) {
                solo->velocity = 0.0f;
                obj->trans.x = (s16)obj->trans.x;
            }
            break;
        case 1:
            if (solo->velocity > -10.0f) {
                solo->velocity -= 0.5f;
                if (solo->velocity < -10.0f) {
                    solo->velocity = -10.0f;
                }
            }
            break;
        case 2:
            if (solo->velocity < 10.0f) {
                solo->velocity += 0.5f;
                if (solo->velocity > 10.0f) {
                    solo->velocity = 10.0f;
                }
            }
            break;
    }
    obj->rot.z = coconutConk_WrapAngle(obj->rot.z, -solo->velocity);
    obj->trans.x += solo->velocity;
}

// Speeds up, slows down and bounces off the ends.
void coconutConk_MoveSolo(omObjData *obj) {
    CoconutConkSoloWork *solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;
    f32 x;

    switch (coconutConk_SoloInput) {
        case 0:
            if (solo->velocity < 0.0f) {
                solo->velocity += 0.05;
            }
            if (solo->velocity > 0.0f) {
                solo->velocity -= 0.05;
            }
            if ((s16)solo->velocity == 0) {
                solo->velocity = 0.0f;
                obj->trans.x = (s16)obj->trans.x;
            }
            break;
        case 1:
            if (solo->velocity > -7.0f) {
                solo->velocity -= 0.45f;
                if (solo->velocity < -7.0f) {
                    solo->velocity = -7.0f;
                }
            }
            break;
        case 2:
            if (solo->velocity < 7.0f) {
                solo->velocity += 0.45f;
                if (solo->velocity > 7.0f) {
                    solo->velocity = 7.0f;
                }
            }
            break;
    }
    if (solo->velocity >= -3.0f && solo->velocity <= 3.0f) {
        if (++coconutConk_SlowTimer > 500) {
            coconutConk_SlowTimer = 500;
        }
    } else {
        coconutConk_SlowTimer = 0;
    }
    x = obj->trans.x + solo->velocity;
    if (x >= 450.0f || x <= -450.0f) {
        solo->velocity = -(solo->velocity * 0.5f);
    }
    obj->rot.z = coconutConk_WrapAngle(obj->rot.z, -solo->velocity);
    obj->trans.x += solo->velocity;
}

// Checks the falling coconuts against the solo player. On a hit, plays the effects and sound, and
// squashes model 3 for a moment.
void coconutConk_CheckSoloHit(omObjData *obj) {
    CoconutConkSoloWork *solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;
    CoconutConkObjState *slot;
    omObjData *nut;
    s16 m;
    s16 se;
    s16 i;

    for (i = 0; i < 9; i++) {
        slot = &coconutConk_Coconuts[i];
        nut = slot->obj;
        if (slot->state == 2 && nut->trans.x + 29.0f >= obj->trans.x - 40.0f && nut->trans.x - 29.0f <= obj->trans.x + 40.0f &&
            nut->trans.y + 84.0f >= obj->trans.y - 50.0f && nut->trans.y <= obj->trans.y + 50.0f) {
            if (coconutConk_Phase == 2 && coconutConk_Timer > 0) {
                coconutConk_SoloHitF = 1;
                coconutConk_SetSoloFace(obj, 2);
                Hu3DMotionSpeedSet(obj->model[6], 1.0f);
                Hu3DModelAttrChange(obj->model[6], 4, 0);
                Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y + 50.0f, obj->trans.z);
                solo->squashStep = 1;
                if (!(GwPlayer[obj->work[0]].stat & 1)) {
                    omVibrate(obj->work[0], 20, 0, 20);
                }
            }
            slot->state = 4;
        }
    }
    m = obj->model[6];
    if (D_800CCF58_main[HmfModelData[m].unk02].unk02 <= HmfModelData[m].unk40) {
        Hu3DModelAttrChange(m, 4, 4);
        Hu3DModelAttrChange(obj->model[7], 4, 0);
        Hu3DModelPosSet(obj->model[7], obj->trans.x, obj->trans.y + 50.0f, obj->trans.z + 40.0f);
        if (solo->soundCount == 0) {
            se = CharFXPlayPlayer(coconutConk_SoloHitSound, obj->work[0]);
            solo->soundCount++;
            HuAudFXPitchSet(se, 0);
            HuAudFXVolSet(se, 0x7F);
        }
    }
    switch (solo->squashStep) {
        case 0:
            solo->scaleZ = 1.0f;
            solo->scaleX = 1.0f;
            break;
        case 1:
            Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
            solo->scaleZ = 0.5f;
            solo->scaleX = 1.3f;
            solo->squashStep = 2;
            break;
        case 2:
            solo->scaleZ += 0.1f;
            solo->scaleX -= 0.06f;
            if (solo->scaleZ >= 1.5f) {
                solo->squashStep = 3;
            }
            break;
        case 3:
            solo->scaleZ -= 0.1f;
            solo->scaleX += 0.06f;
            if (solo->scaleZ <= 0.5f) {
                solo->squashStep = 4;
            }
            break;
        case 4:
            solo->scaleZ += 0.1f;
            solo->scaleX -= 0.06f;
            if (solo->scaleZ >= 1.5f) {
                solo->squashStep = 5;
            }
            break;
        case 5:
            solo->scaleZ -= 0.1f;
            solo->scaleX += 0.06f;
            if (solo->scaleZ <= 0.5f) {
                solo->squashStep = 6;
            }
            break;
        case 6:
            solo->scaleZ += 0.1f;
            solo->scaleX -= 0.06f;
            if (solo->scaleZ >= 1.0f) {
                solo->squashStep = 7;
            }
            break;
    }
    Hu3DModelPosSet(obj->model[3], obj->trans.x, 40.0f, obj->trans.z);
    Hu3DModelRotSet(obj->model[3], 90.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], solo->scaleX, 1.0f, solo->scaleZ);
}

// Runs the solo player by game phase, with their moving sound.
void coconutConk_UpdateSolo(omObjData *obj) {
    CoconutConkSoloWork *solo;
    s16 m;
    s16 rz;
    s16 prev;
    s16 v;
    u16 player;

    solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;
    player = obj->work[0];
    switch (coconutConk_Phase) {
        case 1:
        case 5:
            break;
        case 0:
            switch (solo->introStep) {
                case 0:
                    solo->input = 1;
                    if (obj->trans.x < 30.0f) {
                        solo->introStep = 1;
                    }
                    break;
                case 1:
                    solo->input = 2;
                    if (solo->velocity > 2.5f) {
                        solo->introStep = 2;
                    }
                    break;
                case 2:
                    solo->input = 0;
                    rz = obj->rot.z;
                    if ((rz >= 350.0f || rz <= 5.0f) && obj->trans.x >= -5.0f && obj->trans.x <= 5.0f) {
                        obj->rot.z = 0.0f;
                        solo->input = 0;
                        solo->velocity = 0.0f;
                        solo->introStep = 3;
                    }
                    break;
                case 3:
                    coconutConk_ReadyStep = 0;
                    solo->introStep = 0;
                    break;
            }
            coconutConk_MoveSoloIntro(obj);
            break;
        case 2:
            if (coconutConk_Timer > 0 && coconutConk_SoloHitF == 0) {
                if (GwPlayer[player].stat & 1) {
                    coconutConk_UpdateSoloCom(obj);
                } else {
                    coconutConk_ReadSoloStick(obj);
                }
                coconutConk_MoveSolo(obj);
            }
            coconutConk_CheckSoloHit(obj);
            break;
        case 3:
            coconutConk_CheckSoloHit(obj);
            solo->velocity = 0.0f;
            break;
        case 4:
            coconutConk_CheckSoloHit(obj);
            if (coconutConk_SoloHitF != 0) {
                break;
            }
            switch (solo->introStep) {
                case 0:
                    Hu3DModelAttrChange(obj->model[3], 4, 4);
                    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
                    Hu3DMotionSpeedSet(obj->model[4], 1.0f);
                    Hu3DModelAttrChange(obj->model[4], 4, 0);
                    Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
                    Hu3DMotionSpeedSet(obj->model[5], 1.0f);
                    Hu3DModelAttrChange(obj->model[5], 4, 0);
                    Hu3DModelPosSet(obj->model[5], obj->trans.x, obj->trans.y + 20.0f, obj->trans.z);
                    coconutConk_SetSoloFace(obj, 1);
                    obj->rot.z = 0.0f;
                    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                    solo->jumpSpeed = 30.0f;
                    solo->introStep = 1;
                    break;
                case 1:
                    obj->trans.y = coconutConk_ApplyGravity(obj->trans.y, &solo->jumpSpeed, 3.0f);
                    if (obj->trans.y <= 0.0f) {
                        obj->trans.y = 0.0f;
                        solo->introStep = 2;
                        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[2]].unk02, 0, 5, 0);
                        CharVoicePlay((coconutConk_VoiceBanks[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
                    }
                    solo->alpha -= 9.0f;
                    if (solo->alpha < 0.0f) {
                        solo->alpha = 0.0f;
                    }
                    Hu3DModelTPLvlSet(obj->model[4], solo->alpha);
                    m = obj->model[4];
                    if (D_800CCF58_main[HmfModelData[m].unk02].unk02 <= HmfModelData[m].unk40) {
                        Hu3DModelAttrChange(m, 4, 4);
                    }
                    m = obj->model[5];
                    if (D_800CCF58_main[HmfModelData[m].unk02].unk02 <= HmfModelData[m].unk40) {
                        Hu3DModelAttrChange(m, 4, 4);
                    }
                    break;
                case 2:
                    solo->alpha -= 9.0f;
                    if (solo->alpha < 0.0f) {
                        solo->alpha = 0.0f;
                    }
                    Hu3DModelTPLvlSet(obj->model[4], solo->alpha);
                    m = obj->model[4];
                    if (D_800CCF58_main[HmfModelData[m].unk02].unk02 <= HmfModelData[m].unk40) {
                        Hu3DModelAttrChange(m, 4, 4);
                    }
                    m = obj->model[5];
                    if (D_800CCF58_main[HmfModelData[m].unk02].unk02 <= HmfModelData[m].unk40) {
                        Hu3DModelAttrChange(m, 4, 4);
                    }
                    break;
            }
            break;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    if (++coconutConk_SoundTimer >= 100) {
        coconutConk_SoundTimer = 0;
    }
    prev = coconutConk_MoveSoundId;
    if (prev == -1) {
        coconutConk_MoveSoundId = HuAudFXPlayPlayerChecked(coconutConk_MoveSound, obj->work[0]);
        if (coconutConk_MoveSoundId == prev) {
            return;
        }
        coconutConk_MovePitch = -400;
        HuAudFXPitchSet(coconutConk_MoveSoundId, -400);
        coconutConk_MoveVolume = 0;
        HuAudFXVolSet(coconutConk_MoveSoundId, coconutConk_MoveVolumeByte);
        if (coconutConk_MoveSoundId == prev) {
            return;
        }
    }
    if (coconutConk_Phase >= 3) {
        return;
    }
    if (!(coconutConk_SoundTimer & 1)) {
        coconutConk_MovePitch = fabs(solo->velocity * 60.0f) + 0.0;
        if (coconutConk_MovePitch > 400) {
            coconutConk_MovePitch = 400;
        } else if (coconutConk_MovePitch < 0) {
            coconutConk_MovePitch = 0;
        }
        HuAudFXPitchSet(coconutConk_MoveSoundId, coconutConk_MovePitch);
    } else {
        coconutConk_MoveVolume = fabs(solo->velocity * 20.0f) + 0.0;
        if (coconutConk_MoveVolume > 125) {
            coconutConk_MoveVolume = 125;
        } else if (coconutConk_MoveVolume < 0) {
            coconutConk_MoveVolume = 0;
        }
        HuAudFXVolSet(coconutConk_MoveSoundId, coconutConk_MoveVolumeByte);
    }
    v = (obj->trans.x + 450.0f) * 0.143f;
    if (v < 0) {
        v = 0;
    } else if (v >= 128) {
        v = 127;
    }
    HuAudFXPanSet(coconutConk_MoveSoundId, v);
}

// Creates the solo player's models, motions and faces.
void coconutConk_InitSolo(omObjData *obj) {
    CoconutConkSoloWork *solo = (CoconutConkSoloWork *)&coconutConk_SoloSlot;
    s8 chr = GwPlayer[obj->work[0]].chr;
    s32 dirFile = D_800A178C_main[chr][0];
    s16 i;

    obj->model[0] = ModelRead3(dirFile | D_800A178C_main[chr][2], 0x2A9);
    for (i = 0; i < 3; i++) {
        coconutConk_FaceData[i] = DataRead(dirFile | coconutConk_FaceFiles[chr][i]);
    }
    coconutConk_FaceAnim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, coconutConk_FaceData[0], 0, coconutConk_FacePartNames[chr]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x62));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 4));
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionTimeSet(obj->model[0], 0.0f);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->trans.x = 400.0f;
    obj->trans.y = 40.0f;
    obj->trans.z = -100.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    solo->velocity = -10.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 325.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->model[1] = ModelRead(0, 0x4A9);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->model[2] = ModelRead3(8, 0x2BD);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    obj->model[3] = ModelRead3(0x230000, 0x299);
    Hu3DModelPosSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[0], "item_hook");
    obj->model[4] = ModelRead3(0x230006, 0x28D);
    Hu3DModelPosSet(obj->model[4], 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(obj->model[4], 0.0f);
    Hu3DMotionSpeedSet(obj->model[4], 0.0f);
    Hu3DModelColorChangeInit(obj->model[4]);
    solo->alpha = 255.0f;
    Hu3DModelTPLvlSet(obj->model[4], 255);
    obj->model[5] = ModelRead3(0x230007, 0x29D);
    Hu3DModelPosSet(obj->model[5], 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(obj->model[5], 0.0f);
    Hu3DMotionSpeedSet(obj->model[5], 0.0f);
    obj->model[6] = ModelRead3(0x230008, 0x29D);
    Hu3DModelPosSet(obj->model[6], 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(obj->model[6], 3.0f);
    Hu3DMotionSpeedSet(obj->model[6], 0.0f);
    Hu3DModelScaleSet(obj->model[6], 1.5f, 1.5f, 1.5f);
    obj->model[7] = ModelRead3(0x230009, 0x29D);
    Hu3DModelPosSet(obj->model[7], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[7], 1.5f, 1.5f, 1.5f);
    Hu3DMotionAttrChange(obj->model[7], 2, 2);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[2], 2);
    Hu3DModelCameraSet(obj->model[3], 2);
    Hu3DModelCameraSet(obj->model[4], 2);
    Hu3DModelCameraSet(obj->model[5], 2);
    Hu3DModelCameraSet(obj->model[6], 2);
    Hu3DModelCameraSet(obj->model[7], 2);
    obj->func = coconutConk_UpdateSolo;
}

// Adds the solo player.
void coconutConk_CreateSolo(void) {
    omObjData *obj;
    u16 type = 0;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            switch (i) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
            }
            obj = omAddObj(0x2BC, 9, 60, -1, coconutConk_InitSolo);
            obj->work[0] = type;
            obj->work[3] = GwPlayer[type].pad;
            coconutConk_SoloSlot = obj;
        }
    }
}

// Makes a COM team player's stick and buttons (A to jump, Z to pound). It sometimes walks toward
// the solo player, otherwise wanders, and presses buttons at random. When all three are COM and
// the solo player has been slow for long enough, only the nearest one goes for a drop.
void coconutConk_ComTeam(omObjData *obj) {
    CoconutConkSlot *works[3];
    omObjData *objs[3];
    CoconutConkSlot *work = &coconutConk_Slots[obj->work[1] + 22];
    u16 player = obj->work[0];
    u8 dir = rand8();
    omObjData *rival = coconutConk_Slots[21].obj;
    f32 best;
    s16 near;
    s16 i;

    if (coconutConk_Phase == 2) {
        if ((GwPlayer[player].cpu_difficulty == 0 && dir < 50) || (GwPlayer[player].cpu_difficulty == 1 && dir < 80) ||
            (GwPlayer[player].cpu_difficulty == 2 && dir < 100) || (GwPlayer[player].cpu_difficulty == 3 && dir < 130)) {
            if (rival->trans.x < obj->trans.x) {
                dir = 1;
            } else {
                dir = 2;
            }
        }
    }
    if (coconutConk_ComTeamCount == 3 && coconutConk_SlowTimer >= coconutConk_ComPatience) {
        near = 0;
        best = 5000.0f;
        for (i = 0; i < 3; i++) {
            works[i] = &coconutConk_Slots[i + 22];
            objs[i] = works[i]->obj;
        }
        for (i = 0; i < 3; i++) {
            if (best >= fabs(objs[i]->trans.x - rival->trans.x)) {
                near = i;
                best = fabs(objs[i]->trans.x - rival->trans.x);
            }
        }
        dir = 0;
        if (obj->work[1] == near) {
            if (obj->trans.x > rival->trans.x) {
                dir = 1;
            } else if (obj->trans.x < rival->trans.x) {
                dir = 2;
            }
            if (obj->trans.x + 29.0f > rival->trans.x - 40.0f && obj->trans.x - 29.0f < rival->trans.x + 40.0f) {
                D_800D5558_main[obj->work[3]] |= 0x8000;
                D_800D5558_main[obj->work[3]] |= 0x2000;
            }
        } else {
            D_800D5558_main[obj->work[3]] |= 0x8000;
        }
    }
    work->comWait--;
    if (work->comWait <= 0) {
        work->comWait = 0;
    }
    if (obj->trans.y > 512.0f) {
        dir = 0;
    }
    if (dir == 0 && work->comWait == 0) {
        work->comStick = 0;
    }
    if (dir % 5 == 1 && work->comWait == 0) {
        work->comStick = -(rand8() % 32) - 30;
        work->comWait = 15;
    }
    if (dir % 5 == 2 && work->comWait == 0) {
        work->comStick = rand8() % 32 + 30;
        work->comWait = 15;
    }
    D_800CBB6E_main[obj->work[3]] = work->comStick;
    if (rand8() % 70 == 0) {
        D_800D5558_main[obj->work[3]] |= 0x8000;
    }
    if (rand8() % 5 == 0) {
        D_800D5558_main[obj->work[3]] |= 0x2000;
    }
}

// COM control of a team player.
void coconutConk_UpdateTeamCom(omObjData *obj) {
    coconutConk_ComTeam(obj);
}

// Does nothing. Human input is used as it is.
void coconutConk_UpdateTeamHuman(omObjData *obj) {
}

// Moves a team player and drops a coconut after a ground pound.
void coconutConk_CheckDrop(omObjData *obj) {
    CoconutConkObjState *slot = &coconutConk_Team[obj->work[1]];
    CoconutConkPlayerWork *playerData = obj->data;
    CoconutConkObjState *coconut;
    omObjData *target;
    f32 best;
    s32 index;
    s16 nearest;
    s16 i;

    if (D_800D20A1_main[obj->work[3]] >= 5) {
        D_800D20A1_main[obj->work[3]] = 0;
    }
    if (D_800D20A1_main[obj->work[3]] < -4) {
        D_800D20A1_main[obj->work[3]] = 0;
    }
    MgPlayerMain(obj);
    if (HmfModelData[obj->model[7]].unk40 == 0.0f) {
        Hu3DModelAttrChange(obj->model[7], 4, 4);
    }
    if (playerData->action == 0x200) {
        if (playerData->flags == 0x80 && slot->state == 0) {
            slot->state = 1;
            if ((u8)coconutConk_ActiveDrops < 3) {
                coconutConk_ActiveDrops++;
                MgPlayerEffectPlay(obj, 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                best = 3000.0f;
                nearest = 0;
                for (i = 0; i < 6; i++) {
                    index = i;
                    if (best > fabs(obj->trans.x - coconutConk_TreeX[index])) {
                        best = fabs(obj->trans.x - coconutConk_TreeX[i]);
                        nearest = i;
                    }
                }
                coconut = &coconutConk_Trees[nearest];
                if (coconut->state == 0) {
                    coconut->state = 1;
                    slot->treeTimer = 1;
                }
                switch (nearest) {
                    case 0:
                    case 3:
                        for (i = 0; i < 3; i++) {
                            coconut = &coconutConk_Coconuts[i];
                            target = coconut->obj;
                            if (coconut->state == 0) {
                                coconut->state = 1;
                                target->trans.x = obj->trans.x;
                                break;
                            }
                        }
                        break;
                    case 1:
                    case 4:
                        for (i = 3; i < 6; i++) {
                            coconut = &coconutConk_Coconuts[i];
                            target = coconut->obj;
                            if (coconut->state == 0) {
                                coconut->state = 1;
                                target->trans.x = obj->trans.x;
                                break;
                            }
                        }
                        break;
                    case 2:
                    case 5:
                        for (i = 6; i < 9; i++) {
                            coconut = &coconutConk_Coconuts[i];
                            target = coconut->obj;
                            if (coconut->state == 0) {
                                coconut->state = 1;
                                target->trans.x = obj->trans.x;
                                break;
                            }
                        }
                        break;
                }
            }
        }
    }
    if (playerData->action != 0x200 && playerData->flags != 0x80 && obj->trans.y <= 512.0f) {
        slot->state = 0;
    }
}

// Runs one team player by game phase. After the finish, players still up high pace about, and the
// ones on the ground stand still until all three are ready for the result.
void coconutConk_UpdateTeamPlayer(omObjData *obj) {
    CoconutConkPlayerWork *datas[3];
    CoconutConkObjState *slots[3];
    omObjData *objs[3];
    CoconutConkObjState *slot = &coconutConk_Team[obj->work[1]];
    CoconutConkPlayerWork *playerData = obj->data;
    s16 i;

    if (coconutConk_Phase != 2) {
        coconutConk_ClearInput(obj->work[0]);
    }
    slot->prevX = obj->trans.x;
    switch (coconutConk_Phase) {
        case 0:
        case 1:
        case 5:
            break;
        case 2:
            if (coconutConk_Timer > 0 && coconutConk_SoloHitF == 0) {
                if (!(GwPlayer[obj->work[0]].stat & 1)) {
                    coconutConk_UpdateTeamHuman(obj);
                } else {
                    coconutConk_UpdateTeamCom(obj);
                }
            }
            coconutConk_CheckDrop(obj);
            break;
        case 3:
            if (obj->trans.y > 512.0f) {
                slot->comTimer++;
                if (slot->comTimer > 30000) {
                    slot->comTimer = 0;
                }
                if (slot->comTimer < 70) {
                    D_800CBB6E_main[obj->work[3]] = -40;
                } else if (slot->comTimer < 140) {
                    D_800CBB6E_main[obj->work[3]] = 40;
                }
                if (slot->comTimer >= 140) {
                    coconutConk_UpdateTeamCom(obj);
                }
                coconutConk_CheckDrop(obj);
                break;
            }
            if (playerData->dir != 0.0f) {
                D_800CBB6E_main[obj->work[3]] = 0;
                D_800D20A1_main[obj->work[3]] = -40;
            }
            for (i = 0; i < 3; i++) {
                slots[i] = &coconutConk_Team[i];
                objs[i] = slots[i]->obj;
                datas[i] = objs[i]->data;
            }
            if (objs[0]->trans.y <= 512.0f && datas[0]->dir == 0.0f && (datas[0]->flags == 0 || datas[0]->flags == 0x80) &&
                datas[0]->action == 2 && objs[1]->trans.y <= 512.0f && datas[1]->dir == 0.0f &&
                (datas[1]->flags == 0 || datas[1]->flags == 0x80) && datas[1]->action == 2 && objs[2]->trans.y <= 512.0f &&
                datas[2]->dir == 0.0f && (datas[2]->flags == 0 || datas[2]->flags == 0x80) && datas[2]->action == 2) {
                coconutConk_ReadyStep = 3;
            }
            MgPlayerMain(obj);
            break;
        case 4:
            if (slot->resultF != 0) {
                break;
            }
            if (coconutConk_SoloHitF == 0) {
                MgPlayerMotionSet(obj, 0xE);
                slot->resultF = 1;
            } else {
                MgPlayerMotionSet(obj, 0xD);
                slot->resultF = 1;
                CharVoicePlay((coconutConk_VoiceBanks[GwPlayer[obj->work[0]].chr] << 16) | 0x2F);
            }
            break;
    }
    if (coconutConk_Phase != 2 && coconutConk_Phase != 3) {
        MgPlayerMain(obj);
    }
    if (obj->trans.x < -450.0f) {
        obj->trans.x = -450.0f;
    }
    if (obj->trans.x > 450.0f) {
        obj->trans.x = 450.0f;
    }
    if (playerData->contact != -1) {
        obj->trans.x = slot->prevX;
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    if (slot->treeTimer > 0) {
        slot->treeTimer++;
    }
    if (slot->treeTimer >= 4) {
        HuAudFXPlayPlayerChecked(0x313, obj->work[0]);
        slot->treeTimer = 0;
    }
}

// Creates one team player at a random free start.
void coconutConk_InitTeamPlayer(omObjData *obj) {
    u16 chr;
    u8 start;
    s32 dirFile;
    s32 modelFile;

    chr = GwPlayer[obj->work[0]].chr;
    if (GwPlayer[obj->work[0]].stat & 1) {
        coconutConk_ComTeamCount++;
        switch (GwPlayer[obj->work[0]].cpu_difficulty) {
            case 0:
                if (coconutConk_ComPatience > 0x3C) {
                    coconutConk_ComPatience = 0x3C;
                }
                break;
            case 1:
                if (coconutConk_ComPatience > 0x1E) {
                    coconutConk_ComPatience = 0x1E;
                }
                break;
            case 2:
                if (coconutConk_ComPatience > 0xF) {
                    coconutConk_ComPatience = 0xF;
                }
                break;
            case 3:
                if (coconutConk_ComPatience > 0xA) {
                    coconutConk_ComPatience = 0xA;
                }
                break;
        }
    }
    dirFile = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][1];
    MgPhysicsInit();
    MgPlayerCreate(obj, dirFile, modelFile, (u16)obj->work[0], 0x2B9, 0x2A9);
    ((CoconutConkSetupWork *)obj->data)->unkEC = 0;
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelAttrChange(obj->model[1], 0x60, 0x20);
    Hu3DModelAttrChange(obj->model[1], 0x180, 0x80);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    obj->model[7] = ModelRead3(8, 0x2BD);
    obj->model[6] = ModelRead3(5, 0x2BD);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, 6), 1, 0x1B);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
    MgPlayerMotionRegister(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 0x3E7);
    MgPlayerMotionSet(obj, 0);
    D_800EBE24_minigame = 1;
    start = rand8() % 3;
    while (TRUE) {
        if (start != coconutConk_UsedStarts[0] && start != coconutConk_UsedStarts[1]) {
            coconutConk_UsedStarts[coconutConk_UsedStartCount] = start;
            coconutConk_UsedStartCount++;
            switch (start) {
                case 0:
                    obj->trans.x = -300.0f;
                    break;
                case 1:
                    obj->trans.x = 0.0f;
                    break;
                case 2:
                    obj->trans.x = 300.0f;
                    break;
            }
            break;
        }
        start++;
        if (start >= 3) {
            start = 0;
        }
    }
    obj->trans.y = 512.0f;
    obj->trans.z = -225.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[7], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[6], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelCameraSet(obj->model[0], 2);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelCameraSet(obj->model[7], 2);
    Hu3DModelCameraSet(obj->model[6], 2);
    MgPlayerHitFlagSet(obj, 0, 2);
    coconutConk_ClearInput(obj->work[0]);
    obj->func = coconutConk_UpdateTeamPlayer;
}

// Adds the three team players.
void coconutConk_CreateTeam(void) {
    omObjData *obj;
    CoconutConkObjState *slot;
    u16 player = 0;
    s32 count = 0;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            continue;
        }
        switch (i) {
            case 0:
                player = 0;
                break;
            case 1:
                player = 1;
                break;
            case 2:
                player = 2;
                break;
            case 3:
                player = 3;
                break;
        }
        slot = &coconutConk_Team[count];
        obj = omAddObj(0x28A, 9, 60, -1, coconutConk_InitTeamPlayer);
        obj->work[0] = player;
        obj->work[3] = GwPlayer[player].pad;
        slot->obj = obj;
        obj->work[1] = count;
        count++;
        D_800EC598_minigame[(u16)D_800EC280_minigame] = obj;
        D_800EC280_minigame++;
    }
}

// Sets the two cameras.
void coconutConk_InitCameraViews(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 1270.8f;
        CRotM[i].x = 350.94f;
        CRotM[i].y = 0;
        CRotM[i].z = 0;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 415.0f;
        CenterM[i].z = -115.0f;
    }
}

// Frees the face data and leaves the overlay.
void coconutConk_Exit(omObjData *obj) {
    u8 i;

    for (i = 0; i < 3; i++) {
        DataClose(coconutConk_FaceData[i]);
    }
    HmfAnimKill(coconutConk_FaceAnim);
    osViBlack(0);
    HuAudFXStop(-1);
    omOvlReturnEx(1);
}

// Waits for the fade out.
void coconutConk_WaitExitFade(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = coconutConk_Exit;
    }
}

// Fades out when practice is quit.
void coconutConk_CheckPracticeQuit(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = coconutConk_WaitExitFade;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

// Phases, timer, finish and rewards.
void coconutConk_UpdateGame(omObjData *obj) {
    u8 chr[8];
    CoconutConkObjState *slots[4];
    omObjData *objs[4];
    omObjData *solo = coconutConk_SoloSlot;
    s16 i;
    s16 n;

    for (i = 0; i < 3; i++) {
        slots[i] = &coconutConk_Team[i];
        objs[i] = slots[i]->obj;
    }
    switch (coconutConk_Phase) {
        case 0:
            if (coconutConk_Timer == 13) {
                HuAudFXPlay(0x314);
                coconutConk_Timer = 14;
            } else if (coconutConk_Timer < 13) {
                coconutConk_Timer++;
            }
            if (coconutConk_ReadyStep == 0) {
                coconutConk_SetPhase(1);
                coconutConk_Timer = 1;
                HuAudSeqPlay(0x30);
            }
            break;
        case 1:
            if (--coconutConk_Timer == 0) {
                GMesCreate(4);
            }
            if (GMesStatGet() == 0) {
                coconutConk_SetPhase(2);
                GMesCreate(0x1A, 30, 160, 28);
                coconutConk_Timer = 901;
            }
            break;
        case 2:
            if (coconutConk_Timer > 0) {
                coconutConk_Timer--;
                GMesTimerValueSet((coconutConk_Timer + 29) / 30);
            } else if (coconutConk_SoloHitF == 0) {
                GMesTimerEnd();
                coconutConk_SetPhase(3);
                GMesCreate(15);
                coconutConk_SoloHitF = 0;
                coconutConk_Timer = -15;
                HuAudSeqFadeOut(120);
                HuAudFXStop(coconutConk_MoveSoundId);
            }
            if (coconutConk_SoloHitF == 1) {
                GMesTimerEnd();
                coconutConk_SetPhase(3);
                GMesCreate(15);
                coconutConk_SoloHitF = 1;
                coconutConk_Timer = -15;
                HuAudSeqFadeOut(120);
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                if (coconutConk_Timer >= 0 && coconutConk_ReadyStep == 3) {
                    coconutConk_SetPhase(4);
                    coconutConk_Timer = -1;
                } else if (coconutConk_Timer < 0) {
                    coconutConk_Timer++;
                }
            }
            break;
        case 4:
            if (coconutConk_Timer == -1) {
                coconutConk_Timer = 0;
                n = 0;
                if (coconutConk_SoloHitF == 0) {
                    for (i = 0; i < 4; i++) {
                        if (GwPlayer[i].group == 0) {
                            chr[0] = GwPlayer[i].chr;
                        }
                    }
                    GMesCreate(0x16, chr[0]);
                    HuAudSeqPlay(0x65);
                    GwPlayer[solo->work[0]].bonusCoin = 10;
                } else {
                    for (i = 0; i < 4; i++) {
                        if (GwPlayer[i].group != 0) {
                            chr[n] = GwPlayer[i].chr;
                            n++;
                        }
                    }
                    GMesCreate(0x22, chr[0], chr[1], chr[2]);
                    HuAudSeqPlay(0x66);
                    for (i = 0; i < 3; i++) {
                        GwPlayer[objs[i]->work[0]].bonusCoin = 10;
                    }
                }
            }
            if (GMesStatGet() == 0) {
                if (coconutConk_Timer >= 15) {
                    coconutConk_SetPhase(5);
                    coconutConk_Timer = -1;
                }
                coconutConk_Timer++;
            }
            break;
        case 5:
            if (coconutConk_Timer == 0) {
                WipeCreateOut(0, 20);
                obj->func = coconutConk_WaitExitFade;
                coconutConk_Timer++;
            }
            break;
    }
}

// Resets the state and creates the game's objects.
void coconutConk_InitGame(omObjData *obj) {
    s16 i;

    MgFlowStateSet(2);
    WipeCreateIn(0xFF, 0x10);
    coconutConk_Timer = 0;
    coconutConk_Phase = 0;
    coconutConk_ReadyStep = 100;
    for (i = 0; i < 3; i++) {
        coconutConk_UsedStarts[i] = 5;
    }
    coconutConk_UsedStartCount = 0;
    coconutConk_SlowTimer = 0;
    coconutConk_ComTeamCount = 0;
    coconutConk_ComPatience = 500;
    coconutConk_SoloHitF = 0;
    coconutConk_ActiveDrops = 0;
    coconutConk_MoveSoundId = -1;
    coconutConk_MovePitch = -400;
    coconutConk_MoveVolume = 0;
    coconutConk_SoundTimer = 0;
    coconutConk_CreateBounds();
    coconutConk_CreatePanel();
    coconutConk_CreateFrame();
    coconutConk_CreatePanelModel();
    coconutConk_CreatePulse();
    coconutConk_CreateSolo();
    coconutConk_CreateTeam();
    coconutConk_CreateCoconuts();
    coconutConk_CreateTrees();
    coconutConk_InitCameraViews();
    obj->func = coconutConk_UpdateGame;
}

// Does nothing.
void coconutConk_EmptyStub(void) {
}

// Sets up the two views.
void coconutConk_InitViewports(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, coconutConk_Views[i].scissor[0], coconutConk_Views[i].scissor[1], coconutConk_Views[i].scissor[2], coconutConk_Views[i].scissor[3]);
        ViewportSet(i, coconutConk_Views[i].viewport[0], coconutConk_Views[i].viewport[1], coconutConk_Views[i].viewport[2], coconutConk_Views[i].viewport[3], coconutConk_Views[i].viewport[4], coconutConk_Views[i].viewport[5]);
        Hu3DCamSetPerspective(i, coconutConk_Views[i].fov, 80.0f, 8000.0f);
    }
}

// Sets up the system, lights and first objects.
void coconutConk_Init(void) {
    Hu3DAnimInit(0x32);
    HmfSprInit(0x32);
    omInitObjMan(0x32, 0);
    omSysObjInit();
    coconutConk_InitViewports();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(0, -84.0f, 49.0f, 69.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -84.0f, 49.0f, 69.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, -84.0f, 49.0f, 69.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(coconutConk_PreloadChars, 0);
    GMesPreload(coconutConk_PreloadChars, 1);
    omAddObj(0x5DC, 0, 0, -1, coconutConk_InitGame);
    omAddObj(0x5DC, 0, 0, -1, coconutConk_CheckPracticeQuit);
    coconutConk_ClearSlots();
    MgFlowInit(coconutConk_FlowData);
}

const s16 coconutConk_PreloadChars[] = { -32160, -32159, -32158, 0 };
