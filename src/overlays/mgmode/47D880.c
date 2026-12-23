#include "common.h"

typedef struct MgModeSprPart {
    /* 0x00 */ s16 data;
    /* 0x02 */ u16 spr;
} MgModeSprPart;

typedef struct MgmodeSprEntry {
    /* 0x00 */ s16 data;
    /* 0x02 */ u16 spr;
} MgmodeSprEntry;
void espScaleSet(u16, f32, f32);

void espTPLvlSet(u16, s16);

typedef struct MgmodeModelPose {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 motionAttr;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
} MgmodeModelPose; // sizeof 0x24

void espKill(u16);

typedef struct MgmodeSprDef {
    /* 0x00 */ s32 file;
    /* 0x04 */ u16 attr;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
} MgmodeSprDef; // sizeof 0xC

extern s16 mgmode_Models[];
extern s16 mgmode_Motions[];

// Set a model's place and rotation from the table.
void mgmode_ModelPoseSet(MgmodeModelPose *poses, s16 index, s16 model) {
    MgmodeModelPose *pose = &poses[index];

    Hu3DModelPosSet(model, pose->pos.x, pose->pos.y, pose->pos.z);
    Hu3DModelRotSet(model, pose->rot.x, pose->rot.y, pose->rot.z);
}

// Create the models listed in a table.
void mgmode_ModelsCreate(MgmodeModelPose *poses) {
    MgmodeModelPose *pose = poses;
    s16 motion;
    s16 model;
    s16 i;

    for (i = 0; pose->file != -1; i++, pose++) {
        model = mgmode_Models[i] = ModelRead3(pose->file, pose->attr | 0x288);
        Hu3DModelCameraSet(model, 1);
        mgmode_ModelPoseSet(poses, i, model);
        motion = mgmode_Motions[i] = HmfModelData[model].motionNo;
        if (motion != -1) {
            Hu3DMotionAttrChange(model, -1, pose->motionAttr);
        }
    }
}

// Create the sprites listed in a table.
MgmodeSprEntry *mgmode_SprSetCreate(MgmodeSprDef *defs) {
    MgmodeSprEntry *entries;
    s16 count;
    s16 i;
    u16 slot;

    for (count = 0; count < 64; count++) {
        if (defs[count].file == -1) {
            break;
        }
    }
    entries = HuMemAllocTag((count + 1) * sizeof(MgmodeSprEntry), 31000);
    for (i = 0; i < count; i++, defs++) {
        entries[i].data = espFileLoad(defs->file);
        entries[i].spr = slot = InitEspriteSlot(entries[i].data, 0, 1);
        espPosSet(slot, defs->x, defs->y);
        espAttrReset(slot, 0xFFFF);
        espAttrSet(slot, defs->attr);
    }
    entries[i].data = -1;
    return entries;
}

// Delete a set of sprites.
void mgmode_SprSetKill(MgmodeSprEntry *entries) {
    MgmodeSprEntry *entry = entries;
    s16 i;

    for (i = 0; i < 64; i++) {
        if (entry->data == -1) {
            break;
        }
        espKill(entry->spr);
        HuSprKill(entry->data);
        entry++;
    }
    HuMemFree(entries);
}

// Move one sprite of a set.
void mgmode_SprSetPos(MgmodeSprEntry *entries, s16 index, s16 x, s16 y) {
    espPosSet(entries[index].spr, x, y);
}

// Show one sprite of a set.
void mgmode_SprSetDispOn(MgModeSprPart *sprs, s16 index) {
    espDispOn(sprs[index].spr);
}

// Hide one sprite of a set.
void mgmode_SprSetDispOff(MgModeSprPart *sprs, s16 index) {
    espDispOff(sprs[index].spr);
}

// Set an attribute of one sprite of a set.
void mgmode_SprSetAttrSet(MgModeSprPart *sprs, s16 index, u16 attr) {
    espAttrSet(sprs[index].spr, attr);
}

// Clear an attribute of one sprite of a set.
void mgmode_SprSetAttrReset(MgModeSprPart *sprs, s16 index, u16 attr) {
    espAttrReset(sprs[index].spr, attr);
}

// Scale one sprite of a set.
void mgmode_SprSetScale(MgmodeSprEntry *entries, s16 index, f32 x, f32 y) {
    espScaleSet(entries[index].spr, x, y);
}

// Set how solid one sprite of a set is.
void mgmode_SprSetTPLvl(MgmodeSprEntry *entries, s16 index, s16 level) {
    espTPLvlSet(entries[index].spr, level);
}

// Choose the picture of one sprite of a set.
void mgmode_SprSetBank(MgmodeSprEntry *entries, s16 index, s16 bank) {
    espImageSet(entries[index].spr, bank);
    espAnimTypeSet(entries[index].spr, 0);
}

// Set the drawing priority of one sprite of a set.
void mgmode_SprSetPri(MgModeSprPart *sprs, s16 index, u16 prio) {
    espPriSet(sprs[index].spr, prio);
}
