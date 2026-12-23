#include "common.h"

// Shared minigame code: a "model object" that plays its motion and then lets out 20 pieces, which
// fly to a target point. No C code calls MgModelObjCreate.

typedef struct {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ Vec target;
    /* 0x1C */ s32 floorY;
    /* 0x20 */ s32 state;
} MgModelObjData;

extern s16 D_800EBE00_minigame[4];

typedef struct MgObjCallbacks {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void (*init)(omObjData *);
    /* 0x08 */ void (*update)(omObjData *);
    /* 0x0C */ void (*draw)(omObjData *);
} MgObjCallbacks;

typedef struct MgModelObjPart {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 ofsY;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 scale;
    /* 0x18 */ s16 state;
    /* 0x1A */ s16 timer;
} MgModelObjPart; /* size 0x1C */

typedef struct MgModelObjWork {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ void (*init)(omObjData *);
    /* 0x008 */ void (*update)(omObjData *);
    /* 0x00C */ void (*draw)(omObjData *);
    /* 0x010 */ Vec target;
    /* 0x01C */ f32 floorY;
    /* 0x020 */ s32 state;
    /* 0x024 */ MgModelObjPart parts[10];
    /* 0x13C */ MgModelObjPart trailParts[10];
    /* 0x254 */ s16 sprNos[23];
    /* 0x282 */ u16 modelAttr;
    /* 0x284 */ u16 shadowAttr;
    /* 0x286 */ u16 sprAttr;
    /* 0x288 */ u16 shadowType;
    /* 0x28A */ u16 flyTime;
    /* 0x28C */ u16 startHeight;
    /* 0x28E */ u16 startScale;
} MgModelObjWork; /* size 0x290 */

void MgModelObjInit(omObjData *);
void MgModelObjUpdate(omObjData *);
void MgModelObjShadowUpdate(omObjData *);

s32 MgModelObjPartUpdate(omObjData *);
extern D_800CCF58_main_Struct *D_800CCF58_main;

// Forgets the shared models.
void MgModelObjDataInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EBE00_minigame[i] = -1;
    }
}

// Creates one model object.
omObjData *MgModelObjCreate(s16 prio, s16 modelAttr, s16 shadowAttr, s16 sprAttr, u16 shadowType) {
    omObjData *obj;
    MgModelObjWork *work;
    s32 i;
    s16 *model;

    obj = omAddObj(prio, 23, 0, -1, MgModelObjInit);
    model = obj->model;
    for (i = 0; i < 23; i++) {
        *model++ = -1;
    }
    work = HuMemAllocTag(sizeof(MgModelObjWork), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(MgModelObjWork));
    work->modelAttr = modelAttr;
    work->shadowAttr = shadowAttr;
    work->sprAttr = sprAttr;
    work->shadowType = shadowType;
    work->flyTime = 24;
    work->startHeight = 120;
    work->startScale = 1;
    work->state = 0;
    work->init = NULL;
    work->update = MgModelObjUpdate;
    work->draw = MgModelObjShadowUpdate;
    return obj;
}

// Sets position.
void MgModelObjPosSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Sets rotation.
void MgModelObjRotSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Sets scale and the values that depend on it.
void MgModelObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjWork *work = obj->data;
    s16 model;

    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
    work->startHeight = y * 120.0f;
    work->startScale = y;
    model = obj->model[2];
    if (model >= 0) {
        Hu3DModelPosSet(model, y * 3.0f, y * 3.0f, y * 3.0f);
    }
}

// Sets the floor height, where the shadow goes.
void MgModelObjFloorSet(omObjData *obj, s32 floorY) {
    MgModelObjData *work = obj->data;

    work->floorY = floorY;
}

// Sets the point the pieces fly to.
void MgModelObjTargetSet(omObjData *obj, f32 x, f32 y, f32 z) {
    MgModelObjData *work = obj->data;

    work->target.x = x;
    work->target.y = y;
    work->target.z = z;
}

// Sets the state.
void MgModelObjStateSet(omObjData *obj, s32 state) {
    MgModelObjData *work = obj->data;

    work->state = state;
}

// Reads the state.
s32 MgModelObjStateGet(omObjData *obj) {
    MgModelObjData *work = obj->data;

    return work->state;
}

// Sets the model attributes and hides the pieces (mode 4) or restarts the motion (mode 0).
void MgModelObjModeSet(omObjData *obj, u16 mode) {
    MgModelObjWork *work;
    s16 model;
    s16 i;
    MgModelObjPart *part;

    model = obj->model[0];
    if (model >= 0) {
        switch (mode) {
            case 0:
                Hu3DMotionTimeSet(model, 0.0f);
                break;
            case 4:
                part = ((MgModelObjWork *)obj->data)->parts;
                for (i = 10; i != 0; i--) {
                    part->state = 0;
                    part++;
                }
                part = ((MgModelObjWork *)obj->data)->trailParts;
                for (i = 10; i != 0; i--) {
                    part->state = 0;
                    part++;
                }
                break;
        }
        Hu3DModelAttrChange(model, 4, mode);
        Hu3DModelAttrChange(obj->model[1], 4, mode);
        for (i = 2; i < 23; i++) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
        }
    }
}

typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;

extern SprModelEntry *D_800CBB60_main;
s16 ModelRead2(s32, s32);
u16 SprModelRead(s32, s32, u8);
u16 HmfSprModelLink(s16, u16);
void HmfSprAttrChange(s16, s32, s32);
void HmfSprAlphaSet(s16, u8);
void HmfSprColorSet(s16, s32, s32, s32);
void MgModelObjMain(omObjData *);

// First update: loads or links the shared models.
void MgModelObjInit(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model;
    s16 spr;
    s16 front;
    s16 back;
    s32 i;

    if (D_800EBE00_minigame[0] < 0) {
        D_800EBE00_minigame[0] = model = ModelRead3(0x1C, work->modelAttr);
    } else {
        model = Hu3DModelLink(D_800EBE00_minigame[0]);
    }
    obj->model[0] = model;
    Hu3DMotionAttrChange(model, 1, 1);
    if (D_800EBE00_minigame[1] < 0) {
        D_800EBE00_minigame[1] = model = ModelRead2((work->shadowType != 0 ? 9 : 0) | 1, work->shadowAttr);
    } else {
        model = Hu3DModelLink(D_800EBE00_minigame[1]);
    }
    obj->model[1] = model;
    if (D_800EBE00_minigame[2] < 0) {
        D_800EBE00_minigame[2] = spr = SprModelRead(0xC, work->sprAttr | 4, 8);
    } else {
        spr = HmfSprModelLink(D_800EBE00_minigame[2], 8);
    }
    work->sprNos[2] = spr;
    model = D_800CBB60_main[spr].model;
    obj->model[2] = model;
    Hu3DModelAttrChange(model, 4, 4);
    HmfSprAlphaSet(spr, 0xC0);
    HmfSprColorSet(spr, 0xFF, 0xFF, 0xBE);
    Hu3DModelObjAllAttrChange(model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, 4, 0);
    Hu3DModelScaleSet(model, work->startScale * 3.0f, work->startScale * 3.0f, work->startScale * 3.0f);
    front = 3;
    back = 13;
    for (i = 0; i < 10; i++, front++, back++) {
        if (D_800EBE00_minigame[3] < 0) {
            D_800EBE00_minigame[3] = spr = SprModelRead(0xA, work->sprAttr, 8);
        } else {
            spr = HmfSprModelLink(D_800EBE00_minigame[3], 8);
        }
        work->sprNos[front] = spr;
        model = D_800CBB60_main[spr].model;
        obj->model[front] = model;
        Hu3DModelObjAllAttrChange(model, 0x70000000, 0x70000000);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrChange(model, 4, 4);
        spr = HmfSprModelLink(D_800EBE00_minigame[3], 8);
        work->sprNos[back] = spr;
        model = D_800CBB60_main[spr].model;
        obj->model[back] = model;
        Hu3DModelObjAllAttrChange(model, 0x70000000, 0x70000000);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrChange(model, 4, 4);
        HmfSprAlphaSet(spr, i * 15 + 0x60);
    }
    obj->func = MgModelObjMain;
}

// Runs the object's three callbacks.
void MgModelObjMain(omObjData *obj) {
    MgObjCallbacks *callbacks = obj->data;

    if (callbacks->init != NULL) {
        callbacks->init(obj);
    }
    if (callbacks->update != NULL) {
        callbacks->update(obj);
    }
    if (callbacks->draw != NULL) {
        callbacks->draw(obj);
    }
}

void HmfSprFrameSet(s16, u16);

// Moves the pieces (state 1 waiting, 2 growing, 3 flying to the target) and returns how many are
// left.
s32 MgModelObjPartUpdate(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s32 count = 0;
    f32 grow = 4.0f / work->flyTime;
    f32 shrink = -1.6f / work->flyTime;
    f32 max = work->startScale * 2.0f;
    MgModelObjPart *part;
    f32 angle;
    f32 sn;
    f32 cs;
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 scale;
    f32 rate;
    f32 dx;
    f32 dz;
    s16 model;
    s32 i;

    angle = CRot.y + 90.0f;
    part = work->parts;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    sn = sindf(angle);
    cs = cosdf(angle);
    for (i = 3; i < 23; part++, i++) {
        if (i == 13) {
            part = work->trailParts;
        }
        if (part->state == 0) {
            continue;
        }
        model = obj->model[i];
        count++;
        switch (part->state) {
            case 1:
                if (part->timer != 0) {
                    part->timer = part->timer - 1;
                    continue;
                }
                part->state = 2;
                part->timer = work->flyTime;
                Hu3DModelScaleSet(model, part->scale, part->scale, part->scale);
                y = sindf(part->angle) * part->ofsY;
                x = y * sn;
                z = y * cs;
                y = cosdf(part->angle) * part->ofsY;
                x += part->pos.x;
                y += part->pos.y;
                z += part->pos.z;
                Hu3DModelPosSet(model, x, y, z);
                Hu3DModelAttrChange(model, 4, 0);
                if (i == 3) {
                    Hu3DModelAttrChange(obj->model[2], 4, 0);
                    dx = sn * 10.0f;
                    dz = cs * 10.0f;
                    Hu3DModelPosSet(obj->model[2], x + dx, y - 10.0f, z + dz);
                    HmfSprAttrChange(work->sprNos[2], 4, 4);
                }
                continue;
            case 2:
                if (part->timer != 0 && part->scale < max) {
                    rate = grow;
                    goto update;
                }
                part->state = 3;
                break;
            case 3:
                if (part->timer != 0) {
                    rate = shrink;
                update:
                    scale = rate + part->scale;
                    part->scale = scale;
                    Hu3DModelScaleSet(model, scale, scale, scale);
                    x = work->target.x - part->pos.x;
                    y = work->target.y - part->pos.y;
                    z = work->target.z - part->pos.z;
                    t = part->timer;
                    x /= t;
                    y /= t;
                    z /= t;
                    part->pos.x = x + part->pos.x;
                    part->pos.y = y + part->pos.y;
                    part->pos.z = z + part->pos.z;
                    y = sindf(part->angle) * part->ofsY;
                    x = y * sn;
                    z = y * cs;
                    y = cosdf(part->angle) * part->ofsY;
                    x += part->pos.x;
                    y += part->pos.y;
                    z += part->pos.z;
                    Hu3DModelPosSet(model, x, y, z);
                    if (i == 3) {
                        dx = sn * 10.0f;
                        dz = cs * 10.0f;
                        Hu3DModelPosSet(obj->model[2], x + dx, y - 10.0f, z + dz);
                        HmfSprFrameSet(work->sprNos[2], part->timer % 8);
                    }
                    part->ofsY -= part->ofsY / part->timer;
                    part->angle = 450.0f / work->flyTime + part->angle;
                    if (part->angle > 360.0f) {
                        part->angle -= 360.0f;
                    } else if (part->angle < 0.0f) {
                        part->angle += 360.0f;
                    }
                    part->timer--;
                } else {
                    part->state = 0;
                    Hu3DModelAttrChange(model, 4, 4);
                    if (i < 13) {
                        HuAudFXPlay(0);
                    }
                }
                break;
        }
    }
    return count;
}

// Per-frame state handling: 1 start the motion, 2 wait for its end, 3 move the pieces.
void MgModelObjUpdate(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    MgModelObjPart *part;
    f32 time;
    s32 motion;
    s16 model;
    s32 state;
    s32 delay;
    s32 i;

    state = work->state;
    if (state > 0) {
        s32 mode;

        model = obj->model[0];
        mode = state;
        switch (mode) {
            case 1:
                Hu3DMotionAttrChange(model, 1, 0);
                work->state = 2;
                HuAudFXPlay(0);
                break;
            case 2:
                time = HmfModelData[model].unk40;
                motion = HmfModelData[model].unk02;
                if (D_800CCF58_main[motion].unk02 <= time) {
                    work->state = 3;
                    part = work->parts;
                    delay = 0;
                    for (i = 0; i < 10; i++, part++) {
                        part->timer = delay;
                        delay += 2;
                        part->ofsY = work->startHeight;
                        part->angle = 180.0f;
                        part->scale = work->startScale;
                        part->state = 1;
                        part->pos.x = obj->trans.x;
                        part->pos.y = obj->trans.y + part->ofsY;
                        part->pos.z = obj->trans.z;
                    }
                    part = work->trailParts;
                    delay--;
                    for (i = 0; i < 10; i++, part++) {
                        part->timer = delay;
                        delay++;
                        part->ofsY = work->startHeight;
                        part->angle = 180.0f;
                        part->scale = work->startScale;
                        part->state = 1;
                        part->pos.x = obj->trans.x;
                        part->pos.y = obj->trans.y + part->ofsY;
                        part->pos.z = obj->trans.z;
                    }
                }
                break;
            case 3:
                if (MgModelObjPartUpdate(obj) == 0) {
                    work->state = 0;
                }
                break;
        }
    }
}

// Places the shadow under the object.
void MgModelObjShadowUpdate(omObjData *obj) {
    MgModelObjWork *work = obj->data;
    s16 model = obj->model[1];
    f32 base;
    f32 scale;

    Hu3DModelPosSet(model, obj->trans.x, work->floorY, obj->trans.z);
    scale = obj->trans.y - work->floorY - obj->scale.y * 50.0f;
    if (work->shadowType == 0) {
        base = obj->scale.y * 0.58f;
    } else {
        base = obj->scale.y * 1.2f;
    }
    if (scale < 0.0f) {
        scale = base;
    } else {
        scale = base - scale * 0.002f;
        if (scale < 0.00001f) {
            scale = 0.00001f;
        }
    }
    Hu3DModelScaleSet(model, scale, scale, scale);
    Hu3DModelRotSet(model, obj->rot.x, obj->rot.y, obj->rot.z);
}
