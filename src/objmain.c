#include "common.h"
#include "game/object.h"
#include "game/pause.h"
#include "malloc.h"
#include "mallocblock.h"

// Object manager: the per-overlay list of game objects and processes, and overlay switching.
// Objects run their func once a frame from omMain, and their first model follows
// trans, rot and scale.
//
// Object stat bits seen here: 1 or 2 skip entirely, 4 set on creation, 0x08/0x10/0x40 do not
// run func (0x10 debug and minigame pause, 0x40 "all pause"), 0x100 do not move the model,
// 0x20 is left alone by the debug and minigame pauses, 0x80 by "all pause".

typedef struct unkProcessStruct {
    u16 stat;
    s16 unk2;
    Process *processInstance;
    void (*destructor)();
} unkProcessStruct;

extern s16 omPrcNum;
extern s16 omPrcUsedNum;
extern s16 omPrcNextIdx;
extern unkProcessStruct *omPrcStatTbl;
extern s16 omVideoModeChangeF;
extern s8 omVideoModeReq;

void omDestroyPrcObj(void);
void espClose(void);
void espTPLvlSet(s32, s16);
void HmfSprClose(void);
void Hu3DModelAllKill(void);
void Hu3DGridKillAll(void);
void omInsertObj(omObjData *obj);
void omAddMember(u16 group, omObjData *obj);
void omPracticeMarkProc(omObjData *);
void omVideoModeRequest(s32);
void omBufferSizeRequest(u16, u16, u16);
void omPracticeQuitCreate();
void omDelMember(omObjData *obj);
extern u8 omMgReverbTbl[][2];
extern u8 omBoardReverbTbl[][2];
extern u16 omOvlPrev;
extern s32 omprevovl;
extern u16 omovlstat;
extern u8 omOvlChangeF;
extern omObjData *omobjall;
extern s8 omReverbAmount;
extern s16 omPauseMarkerPosTbl[][2];
extern u8 D_800A18B7_main[];
extern s16 omReverbTypeNext;
extern s16 D_800A190C_main;
extern u16 omPauseMarkerFileId;
extern u16 omPauseMarkerSprId;
extern s16 omPracticeMarkAlpha;
extern s16 omPracticeMarkPosNo;
extern u16 omPauseEnableF;

typedef struct UnkomOvl {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    char unk_06[2]; // unused pad?
} UnkomOvl;

typedef struct {
    u16 next_idx;
    u16 max_objs;
    u16 num_objs;
    u16 *next;
    omObjData **objs;
} omObjGroup;

extern UnkomOvl omOvlBufSizeTbl[];

extern f32 D_800CB890_main;
extern s16 omobjlast;
extern s16 ommaxobjs;
extern u8 omVideoModeCur;
extern s16 omnumobjs;
extern f32 D_800CCF98_main[];
extern omObjGroup omgroup[];
extern u16 HuGfxBufNum;
extern s32 omovl;
extern u16 D_800CE202_main;
extern u16 omOvlChangeDelay;
extern omObjData *omSysPauseObj;
extern u16 HuGfxVtxBufNum;
extern f32 D_800D4198_main[];
extern f32 D_800D5210_main;
extern u16 omSysExitReq;
extern s16 omobjfirst;
extern s32 HuAudFadeObj;
extern u16 HuGfxMtxBufNum;
extern u8 omAllPauseF;
extern s16 omnextidx;

extern u8 omOvlKillWaitCnt;
extern u16 D_800B23C0_main;
extern u16 D_800CD050_main;

typedef struct OverlayInfo {
    u8 *rom_start;
    u8 *rom_end;
    u8 *ram_start;
    u8 *code_start;
    u8 *code_end;
    u8 *data_start;
    u8 *data_end;
    u8 *bss_start;
    u8 *bss_end;
} OverlayInfo; // sizeof 0x24

// Set up the object, group and process tables for a new overlay.
void omInitObjMan(s16 numOfObjs, s32 numOfPrcs) {
    s16 prcCount;
    s32 i;
    omObjData *obj;
    unkProcessStruct *prcInfo;

    ommaxobjs = numOfObjs + 1;
    omnumobjs = 0;
    omnextidx = 0;
    omobjlast = -1;
    omobjfirst = -1;
    omSysPauseObj = NULL;
    omSysExitReq = 0;
    omAllPauseF = 0;

    if (omobjall != NULL) {
        HuMemMemoryFreeTemp((void *)omobjall);
    }

    omobjall = (omObjData *)HuMemMemoryAllocTemp(ommaxobjs * sizeof(omObjData));

    for (i = 0; i < ommaxobjs; ++i) {
        obj = &omobjall[i];
        obj->stat = 1;
        obj->next = -1;
        obj->prev = -1;
        obj->prio = -1;
        obj->signals = 0;
        obj->rot.x =
            obj->rot.y =
                obj->rot.z = 0.0f;
        obj->trans.x =
            obj->trans.y =
                obj->trans.z = 0.0f;
        obj->scale.x =
            obj->scale.y =
                obj->scale.z = 1.0f;
        obj->motion = NULL;
        obj->model = NULL;
        obj->data = NULL;
        obj->func = NULL;
        obj->next_idx = i + 1;
        obj->mtncnt = 0;
        obj->motion = NULL;
    }

    for (i = 0; i < 10; ++i) {
        omgroup[i].max_objs = 0;
        omgroup[i].num_objs = 0;
        omgroup[i].next_idx = 0;
        omgroup[i].objs = NULL;
        omgroup[i].next = 0;
    }

    prcCount = numOfPrcs + 2;
    omPrcNum = prcCount;
    omPrcUsedNum = 0;
    omPrcNextIdx = 0;
    omPrcStatTbl = (unkProcessStruct *)HuMemMemoryAllocTemp(prcCount * sizeof(unkProcessStruct));

    for (i = 0; i < omPrcNum; ++i) {
        prcInfo = &omPrcStatTbl[i];
        prcInfo->stat = 1;
        prcInfo->unk2 = i + 1;
        prcInfo->processInstance = NULL;
        prcInfo->destructor = NULL;
    }

    D_800D5210_main = 20000.0f;
    D_800CB890_main = 10000.0f;

    for (i = 0; i < 4; ++i) {
        D_800CCF98_main[i] = 20000.0f;
        D_800D4198_main[i] = 10000.0f;
    }

    HuAudFadeObj = 0;
    D_800CD050_main = 0x5A;
}

// Free every object, group and process.
void omDestroyObjMan(void) {
    omObjData *obj;
    omObjGroup *group;
    unkProcessStruct *prcInfo;
    s32 i;

    omobjlast = -1;

    for (i = 0; i < ommaxobjs; i++) {
        obj = &omobjall[i];
        if (obj->stat == 1) {
            continue;
        }
        if (obj->model != NULL) {
            HuMemMemoryFreeTemp(obj->model);
        }
        if (obj->motion != NULL) {
            HuMemMemoryFreeTemp(obj->motion);
        }
        if (obj->data != NULL) {
            HuMemFree(obj->data);
        }
    }

    HuMemMemoryFreeTemp(omobjall);
    omobjall = NULL;
    ommaxobjs = 0;

    for (i = 0; i < 10; i++) {
        if (omgroup[i].max_objs != 0) {
            if (omgroup[i].objs != NULL) {
                HuMemMemoryFreeTemp(omgroup[i].objs);
                omgroup[i].objs = NULL;
            }
            if (omgroup[i].next != NULL) {
                HuMemMemoryFreeTemp(omgroup[i].next);
                omgroup[i].next = NULL;
            }
            omgroup[i].max_objs = 0;
        }
    }

    for (i = 0; i < omPrcNum; i++) {
        prcInfo = &omPrcStatTbl[i];
        if (prcInfo->stat != 1) {
            HuPrcDtor(prcInfo->processInstance, prcInfo->destructor);
            HuPrcKill(prcInfo->processInstance);
        }
    }

    omPrcNum = 0;
    omPrcUsedNum = 0;
    HuMemMemoryFreeTemp(omPrcStatTbl);
    omPrcStatTbl = NULL;
    HuMemFreeAllWithTag(0x7918);
    HuAudFadeObj = 0;
}

// Make an object with room for models and motions, in a group if group >= 0.
omObjData *omAddObj(s16 prio, u16 mdlcnt, u16 mtncnt, s16 group, omObjFunc func) {
    omObjData *object;
    s32 i;

    if (omnumobjs == ommaxobjs) {
        return NULL;
    }

    object = &omobjall[omnextidx];
    object->next_idx_alloc = omnextidx;
    object->prio = prio;

    omInsertObj(object);

    if (mdlcnt != 0) {
        object->model = HuMemMemoryAllocTemp(mdlcnt * sizeof(s16));
        object->mdlcnt = mdlcnt;
        for (i = 0; i < mdlcnt; ++i) {
            object->model[i] = -1;
        }
    } else {
        object->model = NULL;
        object->mdlcnt = 0;
    }

    if (mtncnt != 0) {
        object->motion = HuMemMemoryAllocTemp(mtncnt * sizeof(s16));
        object->mtncnt = mtncnt;
    } else {
        object->motion = NULL;
        object->mtncnt = 0;
    }

    if (group >= 0) {
        omAddMember(group, object);
    } else {
        object->group = group;
        object->group_idx = 0;
    }

    object->stat = 4;
    object->signals = 0;
    object->func = func;
    object->work[0] = object->work[1] = object->work[2] = object->work[3] = 0;
    omnextidx = object->next_idx;
    ++omnumobjs;

    return object;
}

// Change an object's priority and re-sort it.
void omSetObjPrio(omObjData *obj, s16 prio) {
    obj->prio = prio;

    if (omobjlast != omobjfirst) {
        if (obj->next >= 0) {
            omobjall[obj->next].prev = obj->prev;
        }
        if (obj->prev >= 0) {
            omobjall[obj->prev].next = obj->next;
        }

        if (obj->prev < 0) {
            omobjfirst = omobjall[obj->next].next_idx_alloc;
        }
        if (obj->next < 0) {
            omobjlast = omobjall[obj->prev].next_idx_alloc;
        }

        omInsertObj(obj);
    }
}

// Put an object into the run list, kept sorted by priority.
void omInsertObj(omObjData *obj) {
    s16 next_idx_alloc;
    s16 prio;
    s16 obj_idx;
    omObjData *obj_new;
    s16 prev_idx;

    next_idx_alloc = obj->next_idx_alloc;
    prio = obj->prio;

    if (omobjfirst == -1) {
        obj->prev = -1;
        obj->next = -1;
        omobjfirst = next_idx_alloc;
        omobjlast = next_idx_alloc;
        return;
    }
    for (obj_idx = omobjfirst; obj_idx != -1; obj_idx = obj_new->next) {
        obj_new = &omobjall[obj_idx];
        if (obj_new->prio <= prio) {
            break;
        }
        prev_idx = obj_idx;
    }
    if (obj_idx != -1) {
        obj->prev = obj_new->prev;
        obj->next = obj_idx;
        if (obj_new->prev != -1) {
            omobjall[obj_new->prev].next = next_idx_alloc;
        } else {
            omobjfirst = next_idx_alloc;
        }
        obj_new->prev = next_idx_alloc;
    } else {
        obj->next = -1;
        obj->prev = prev_idx;
        obj_new->next = next_idx_alloc;
        omobjlast = next_idx_alloc;
    }
}

// Delete an object and return its slot to the free list.
void omDelObj(omObjData *obj) {
    u16 idx = obj->next_idx_alloc;

    if (omnumobjs != 0 && obj->stat != 1) {
        omnumobjs--;

        if (obj->group >= 0) {
            omDelMember(obj);
        }

        if (obj->motion != NULL) {
            HuMemMemoryFreeTemp(obj->motion);
            obj->motion = NULL;
        }

        if (obj->model != NULL) {
            HuMemMemoryFreeTemp(obj->model);
            obj->model = NULL;
        }

        if (obj->data != NULL) {
            HuMemFree(obj->data);
            obj->data = NULL;
        }

        obj->stat = 1;

        if (obj->next >= 0) {
            omobjall[obj->next].prev = obj->prev;
        }

        if (obj->prev < 0 || (omobjall[obj->prev].next = obj->next, obj->prev < 0)) {
            omobjfirst = omobjall[obj->next].next_idx_alloc;
        }

        if (obj->next < 0) {
            omobjlast = omobjall[obj->prev].next_idx_alloc;
        }

        obj->next_idx = omnextidx;
        omnextidx = idx;
    }
}

// Replace an object's stat.
void omSetStat(omObjData *obj, u16 stat) {
    obj->stat = stat;
}

// Set stat bits of an object.
void omSetStatBit(omObjData *obj, u16 stat) {
    obj->stat |= stat;
}

// Clear stat bits of an object.
void omResetStatBit(omObjData *obj, u16 stat) {
    obj->stat &= ~stat;
}

// Replace the stat of a managed process.
void omPrcSetStat(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat = stat;
}

// Set stat bits of a managed process.
void omPrcSetStatBit(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat |= stat;
}

// Clear stat bits of a managed process.
void omPrcResetStatBit(Process *prc, s32 stat) {
    omPrcStatTbl[prc->dtor_idx].stat &= ~stat;
}

// Set object position.
void omSetTra(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Set object rotation.
void omSetRot(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Set object scale.
void omSetSca(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

// Create (or recreate) an object group with room for max_objs members.
void omMakeGroup(u16 group, u16 maxObjs) {
    omObjGroup *grp = &omgroup[group];
    s32 i;

    if (grp->objs != NULL) {
        HuMemMemoryFreeTemp(grp->objs);
    }
    if (grp->next != NULL) {
        HuMemMemoryFreeTemp(grp->next);
    }

    grp->next_idx = 0;
    grp->max_objs = maxObjs;
    grp->num_objs = 0;
    grp->objs = HuMemMemoryAllocTemp(maxObjs * sizeof(omObjData *));
    grp->next = HuMemMemoryAllocTemp(maxObjs * sizeof(u16));

    for (i = 0; i < maxObjs; i++) {
        grp->objs[i] = NULL;
        grp->next[i] = i + 1;
    }
}

// Add an object to a group, if there is room.
void omAddMember(u16 group, omObjData *obj) {
    omObjGroup *group_ptr = &omgroup[group];

    if (group_ptr->num_objs != group_ptr->max_objs) {
        obj->group = group;
        obj->group_idx = group_ptr->next_idx;
        group_ptr->objs[group_ptr->next_idx] = obj;
        group_ptr->next_idx = group_ptr->next[group_ptr->next_idx];
        ++group_ptr->num_objs;
    }
}

// Remove an object from its group.
void omDelMember(omObjData *obj) {
    omObjGroup *grp;

    if (obj->group != -1) {
        grp = &omgroup[obj->group];
        grp->objs[obj->group_idx] = NULL;
        grp->next[obj->group_idx] = grp->next_idx;
        grp->next_idx = obj->group_idx;
        obj->group = -1;
        grp->num_objs--;
    }
}

// Member array of a group.
omObjData **omGetGroupMemberList(s16 group) {
    return omgroup[group].objs;
}

// One member of a group.
omObjData *omGetGroupMember(s16 group, u16 idx) {
    return omgroup[group].objs[idx];
}

// Set bits in unk10 of every member of a group.
void omSetGroupFlagBit(s16 group, u32 bits) {
    omObjGroup *grp = &omgroup[group];
    s32 i;

    for (i = 0; i < grp->max_objs; i++) {
        if (grp->objs[i] != NULL) {
            grp->objs[i]->signals |= bits;
        }
    }
}

// Set bits in unk10 of one group member.
void omSetMemberFlagBit(s16 group, u16 idx, s32 bits) {
    omgroup[group].objs[idx]->signals |= bits;
}

// Set bits in an object's unk10.
void omSetObjFlagBit(omObjData *obj, s32 bits) {
    obj->signals |= bits;
}

// Start a process that the object manager tracks, so it ends with the overlay.
Process *omAddPrcObj(process_func func, u16 priority, s32 stackSize, s32 extDataSize) {
    s16 prevIdx;
    Process *newPrc;
    unkProcessStruct *info;

    if (omPrcUsedNum == omPrcNum) {
        return NULL;
    }

    prevIdx = omPrcNextIdx;
    info = &omPrcStatTbl[omPrcNextIdx];
    info->stat = 4;
    omPrcNextIdx = info->unk2;

    newPrc = HuPrcCreate(func, priority, stackSize, extDataSize);

    info->processInstance = newPrc;
    newPrc->dtor_idx = prevIdx;
    HuPrcDtor(info->processInstance, omDestroyPrcObj);

    info->destructor = NULL;
    ++omPrcUsedNum;

    return info->processInstance;
}

// As omAddPrcObj, but the new process is a child of parent.
Process *omAddChildPrcObj(process_func func, s32 priority, s32 stack_size, s32 extra_data_size, Process *parent) {
    unkProcessStruct *prcInfo;
    Process *process;
    s16 prevIdx;

    if (omPrcUsedNum == omPrcNum) {
        return NULL;
    }

    prevIdx = omPrcNextIdx;
    prcInfo = &omPrcStatTbl[omPrcNextIdx];
    prcInfo->stat = 4;
    omPrcNextIdx = prcInfo->unk2;
    process = HuPrcCreateChild(func, priority, stack_size, extra_data_size, parent);
    prcInfo->processInstance = process;
    process->dtor_idx = prevIdx;
    HuPrcDtor(prcInfo->processInstance, omDestroyPrcObj);
    prcInfo->destructor = NULL;
    omPrcUsedNum++;
    return prcInfo->processInstance;
}

// Kill a process, or the current one if prc is NULL.
s32 omDelPrcObj(Process *prc) {
    if (prc != NULL) {
        return HuPrcKill(prc);
    } else if (HuPrcKill(HuPrcCurrentGet()) == 0) {
        HuPrcVSleep();
    }
    return -1;
}

// Destructor of managed processes: run the user's destructor and free the entry.
void omDestroyPrcObj(void) {
    Process *prc;
    unkProcessStruct *info;

    prc = HuPrcCurrentGet();
    info = &omPrcStatTbl[prc->dtor_idx];
    if (info->destructor != NULL) {
        info->destructor();
    }
    info->stat = 1;
    info->unk2 = omPrcNextIdx;
    omPrcNextIdx = prc->dtor_idx;
    --omPrcUsedNum;
}

// Set the destructor of the current process.
void omPrcSetDestructor(s32 unused, void *destructorFunc) {
    unkProcessStruct *info = &omPrcStatTbl[HuPrcCurrentGet()->dtor_idx];
    info->destructor = destructorFunc;
}

// Go to another overlay, remembering it so that omOvlReturnEx can come back.
s32 omOvlCallEx(s32 ovlID, s16 event, u16 stat) {
    omOvlHisData *history;

    // history is full, cannot call overlay
    if (omovlhisidx >= ARRAY_COUNT(omovlhis)) {
        return FALSE;
    }

    history = &omovlhis[++omovlhisidx];
    history->overlayID = ovlID;
    history->event = event;
    history->stat = stat;
    omOvlGotoEx(ovlID, event, stat);
    return TRUE;
}

// Go back level entries in the overlay history.
s32 omOvlReturnEx(s16 level) {
    omovlhisidx -= level;

    if (omovlhisidx < 0) {
        omovlhisidx = 0;
        omOvlGotoEx(omovlhis[0].overlayID, omovlhis[0].event, omovlhis[0].stat);
        return 0;
    }
    omOvlGotoEx(omovlhis[omovlhisidx].overlayID, omovlhis[omovlhisidx].event, omovlhis[omovlhisidx].stat);
    return 1;
}

// Request a switch to another overlay. omMain carries it out.
// stat bits pick the video mode, and the reverb type and amount for sound effects.
// The type is stored but nothing in the C source reads it.
void omOvlGotoEx(s32 ovlID, s16 event, u16 stat) {
    u8 reverbType;
    u8 reverbAmount;

    if (omovl != selmenu && omovl != selmenu2) {
        omprevovl = omovl;
        omOvlPrev = D_800CE202_main;
    }

    omOvlChangeF = 1;
    omovl = ovlID;
    omovlevtno = event;
    omovlstat = stat;
    omOvlChangeDelay = 0;

    if (stat & 0x40 && omVideoModeCur != 2) {
        omVideoModeRequest(2);
    } else if (stat & 0x80 && (omVideoModeCur != 3)) {
        omVideoModeRequest(3);
    }

    if ((HuGfxVtxBufNum != omOvlBufSizeTbl[ovlID].unk_00) || (HuGfxBufNum != omOvlBufSizeTbl[ovlID].unk_02) || (HuGfxMtxBufNum != omOvlBufSizeTbl[ovlID].unk_04)) {
        omBufferSizeRequest(omOvlBufSizeTbl[ovlID].unk_00, omOvlBufSizeTbl[ovlID].unk_02, omOvlBufSizeTbl[ovlID].unk_04);
    }

    if (!(stat & 0x2000)) {
        if (stat & 2) {
            reverbType = omBoardReverbTbl[GwSystem.current_board_index][0];
            reverbAmount = omBoardReverbTbl[GwSystem.current_board_index][1];
        } else if (stat & 4) {
            reverbType = omMgReverbTbl[GwSystem.minigame_index - 1][0];
            reverbAmount = omMgReverbTbl[GwSystem.minigame_index - 1][1];
        } else {
            reverbType = 1;
            reverbAmount = 20;
        }

        if (stat & 0x100) {
            reverbType = 1;
            reverbAmount = 20;
        } else if (stat & 0x200) {
            reverbType = 2;
            reverbAmount = 20;
        } else if (stat & 0x400) {
            reverbType = 3;
            reverbAmount = 20;
        } else if (stat & 0x800) {
            reverbType = 4;
            reverbAmount = 20;
        } else if (stat & 0x1000) {
            reverbType = 5;
            reverbAmount = 20;
        }

        omReverbAmount = reverbAmount;
        omReverbTypeNext = reverbType;
    }
    D_800A190C_main = 0;
}

// Edit an entry of the overlay history.
void omOvlHisChg(s16 level, s32 overlay, s16 event, s16 stat) {
    s32 ovlhisIndex = omovlhisidx - level;
    omOvlHisData *history;

    if (ovlhisIndex >= 0) {
        history = &omovlhis[ovlhisIndex];
        history->overlayID = overlay;
        history->event = event;
        history->stat = stat;
    }
}

// Tear down the current overlay: models, sprites, objects and processes.
void omOvlKill(void) {
    omOvlKillWaitCnt = 4;
    D_800B23C0_main = D_800CD050_main;
    GMesClose();
    Hu3DModelAllKill();
    Hu3DGridKillAll();
    omDestroyObjMan();
    espClose();
    HmfSprClose();
    Hu3DBGColorF = 1;
}

extern s32 fontcolor;
extern u16 omdispinfo;
extern u16 HuAudStat;
extern s16 omDbgWinNo;
extern u8 omAudVolRestoreF;
extern u8 D_800D1FA0_main;
extern void *HuFrameBufTbl[3];
extern u8 D_800A1782_main;
extern u8 D_800A1848_main;
extern u8 D_800A1849_main;
extern u8 omReverbWaitTimer;
extern u16 omReverbType;
extern u16 D_800A190E_main;
extern f32 Hu3DMatColScale;
extern f32 Hu3DAmbColScale;
extern u8 omKeepSoundF;
extern s32 D_800CC370_main;
extern omObjData *D_800D054C_main;
extern s16 omOvlChangeStage;
extern void (*D_800CC3B8_main)(omObjData *);
void HuAudSeqStop(void);
void Hu3DReset(void);


u16 func_8004B2C0_main(void);
void HuGfxFrameBufferSet(void *, u8, s32);
void ResetVibrator(s16);
s32 func_80000F08_main(s32);
s32 pfWinOpen(s32, s32, s32, s32, s32);
void HuPadStateCopy(void);
void HuAudStateRefresh(void);
void HuAudFXStopAll(void);
s32 HuSndClose(void);
void HuAudInit(void);
void espInit(void);
void HuCharTexAnimInit(void);
void omSharedOvlLoad(void);
void OvlLoad(s32 overlayIndex);
void HmfLightInit(void);
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set);
void Hu3DClipRatioSet(s32);
void CharVoiceInit(void);
void HuAudFXVolSetAll(s32);
void HuAudFXPanSetAll(s32);
void HuSndSeFxMixSet(s32, s32);
void HuAudSeqMasterVolSet(s32);
void func_801059A0(void);
void HuProfGfxSampleEnd(s16);

// Main loop step. Finish a pending overlay change in stages (video mode, sound, heaps,
// lights, then the overlay's entry function), otherwise run every object.
void omMain(void) {
    omObjData *obj;
    void (*func)(omObjData *);
    s16 perfId;
    s16 *model;
    s16 model_id;
    s32 i;
    s16 objIdx;
    u32 permSize;
    u32 permUsed;
    u32 tempSize;

    fontcolor = 0xE;
    permSize = HuMemHeapAllocPermSizeGet();
    permUsed = HuMemUsedMemoryBlockGetPerm();
    if (omdispinfo != 0) {
        sprintf(omDbgStrBuf, "%8lX(%ld)", permSize, permUsed);
        print8(0x10, 0x18, omDbgStrBuf);
        tempSize = HuMemHeapAllocTempSizeGet();
        sprintf(omDbgStrBuf, "%8lX(%ld)", tempSize, HuMemUsedMemoryBlockGetTemp());
        print8(0x10, 0x20, omDbgStrBuf);
        sprintf(omDbgStrBuf, "OVL:%d(%ld<%ld)", omovlhisidx, omovl, (s32)(s16)omOvlPrev);
        print8(0x18, 0x28, omDbgStrBuf);
        sprintf(omDbgStrBuf, "OBJ:%d/%d", omnumobjs, ommaxobjs);
        print8(0x18, 0x30, omDbgStrBuf);
        sprintf(omDbgStrBuf, "PRC:%d/%d", omPrcUsedNum, omPrcNum);
        print8(0x18, 0x38, omDbgStrBuf);
        sprintf(omDbgStrBuf, "%02X", HuAudStat);
        print8(0x70, 0x38, omDbgStrBuf);
        i = func_80000F08_main(6);
        sprintf(omDbgStrBuf, "C:%04X D:%02X", i, func_80000F08_main(5));
        print8(0x28, 0x40, omDbgStrBuf);
        if (omDbgWinNo == -1) {
            omDbgWinNo = pfWinOpen(0xE, 0x16, 0x82, 0x4A, 0xFF70);
        }
    }
    HuPadStateCopy();
    HuAudStateRefresh();
    if (omOvlChangeF != 0) {
        if (HuAudStat & 8) {
            omAudVolRestoreF = 1;
            if (!(HuAudStat & 1) && (D_800B23C0_main != 0)) {
                D_800B23C0_main--;
                if (omOvlKillWaitCnt != 0) {
                    omOvlKillWaitCnt--;
                }
                return;
            }
            HuAudSeqStop();
        }
        if (omOvlKillWaitCnt == 0) {
            if (D_800D1FA0_main != 1) {
                if (omVideoModeChangeF == 1) {
                    if (omOvlChangeDelay == 4) {
                        Hu3DReset();
                    }
                    if (omOvlChangeDelay != 0) {
                        omOvlChangeDelay--;
                        return;
                    }
                    omVideoModeCur = omVideoModeReq;
                    HuGfxFrameBufferSet(HuFrameBufTbl, omVideoModeReq, 2);
                    Hu3DInit(HuMemMemoryAllocPerm, HuMemMemoryFreePerm, HuGfxVtxBufNum, HuGfxBufNum, (u16)(s32)HuGfxMtxBufNum, (u8)(s32)(u8)omVideoModeReq);
                    Hu3DFrameBufferSwap();
                    Hu3DFrameBufferClear(0x02000000, 0x3D0800);
                    Hu3DCamInit(1);
                }
                omVideoModeChangeF = 0;
                if (D_800A1782_main == 0) {
                    if (D_800A1848_main != 0) {
                        if (!(--D_800A1848_main & 0xFF)) {
                            D_800A1849_main = 1;
                        }
                        return;
                    } else {
                        omReverbWaitTimer = 0;
                        if ((func_8004B2C0_main()) == 1) {
                            HuAudSeqStop();
                            HuSndMusStop(0);
                            HuSndMusStop(1);
                            HuAudFXStopAll();
                            if (D_800A1849_main == 0) {
                                D_800A1848_main = 5;
                                return;
                            } else if (D_800A1849_main != 1) {
                                return;
                            } else if (HuSndClose() != 0) {
                                return;
                            }
                            omReverbWaitTimer = 1;
                            D_800A1782_main = 1;
                            return;
                        }
                    }
                } else {
                    if (!(--omReverbWaitTimer)) {
                        HuAudInit();
                        omReverbType = omReverbTypeNext;
                        D_800A190E_main = D_800A190C_main;
                        D_800A1782_main = 0;
                        D_800A1849_main = 0;
                    } else {
                        return;
                    }
                }
            }
            HuMemHeapInitTemp((void *)0x80128000, 0x18000);
            for (i = 0; i < 4; i++) {
                if (CheckControllerRead(i) != 0) {
                    ResetVibrator(i);
                }
            }
            omPauseDisableF = 0;
            espInit();
            HuCharTexAnimInit();
            omOvlChangeF = 0;
            omSharedOvlLoad();
            OvlLoad(omovl);
            HmfLightInit();
            Hu3DMatColScale = 1.0f;
            Hu3DAmbColScale = 1.0f;
            HmfLightMaxSet(3);
            HmfLightColorSet(0, 0x40, 0x40, 0x40);
            HmfLightColorSet(1, 0x40, 0x40, 0x60);
            HmfLightDirSet(1, 0.0f, 0.0f, 100.0f);
            HmfLightColorSet(2, 0, 0, 0);
            HmfLightDirSet(2, 100.0f, 100.0f, 100.0f);
            HmfLightColorSet(3, 0, 0, 0);
            HmfLightDirSet(3, 100.0f, 100.0f, 100.0f);
            HmfLightStatSet(0, 0, 0);
            HmfLightStatSet(1, 0, 0);
            HmfLightStatSet(2, 0, 0);
            HmfLightStatSet(3, 0, 0);
            Hu3DBGColorSet(0, 0, 0);
            Hu3DBGColorF = 1;
            Hu3DClipRatioSet(1);
            CharVoiceInit();
            if (omKeepSoundF == 0) {
                HuAudFXStopAll();
                if (omAudVolRestoreF == 1) {
                    HuAudFXVolSetAll(0x7F);
                }
                HuAudFXPanSetAll(0x40);
                HuSndSeFxMixSet(-1, omReverbAmount);
            }
            if (omAudVolRestoreF == 1) {
                HuAudSeqMasterVolSet(0x7F);
            }
            omAudVolRestoreF = 0;
            D_800D1FA0_main = 0;
            omPauseEnableF = 0;
            func_801059A0();
            for (i = 0; i < 4; i++) {
                if (CheckControllerRead(i) != 0) {
                    HuPadBtnDown[i] = 0;
                }
            }
            if (omOvlChangeF != 0) {
                omOvlKill();
                omOvlKillWaitCnt = 0;
                return;
            }
        } else {
            omOvlKillWaitCnt--;
            return;
        }
    }
    perfId = HuProfGfxSampleStart(0, 0, 0xFF);
    D_800CC370_main = 0;
    D_800D054C_main = NULL;
    for (objIdx = omobjlast; objIdx != -1;) {
        obj = &omobjall[objIdx];
        omOvlChangeStage = 0;
        D_800CC370_main++;
        D_800D054C_main = obj;
        objIdx = obj->prev;
        if (!(obj->stat & 3)) {
            D_800CC3B8_main = obj->func;
            func = obj->func;
            if (func != NULL && !(obj->stat & (0x40 | 0x10 | 0x08))) {
                func(obj);
            }
            omOvlChangeStage = 1;
            if (omobjlast != -1 && omOvlChangeF == 0) {
                if (!(obj->stat & 3)) {
                    if (omobjall[objIdx].stat & 3) {
                        objIdx = obj->prev;
                    }
                    model = obj->model;
                    if (model != NULL) {
                        model_id = *model;
                        if (model_id != -1 && !(obj->stat & 0x100)) {
                            Hu3DModelPosSet(model_id, obj->trans.x, obj->trans.y, obj->trans.z);
                            Hu3DModelRotSet(*obj->model, obj->rot.x, obj->rot.y, obj->rot.z);
                            Hu3DModelScaleSet(*obj->model, obj->scale.x, obj->scale.y, obj->scale.z);
                        }
                    }
                    omOvlChangeStage = 2;
                }
            } else {
                break;
            }
        }
    }
    omOvlChangeStage = 4;
    HuProfGfxSampleEnd(perfId);
    omOvlChangeStage = 5;
    if (omOvlChangeF != 0) {
        omOvlChangeStage = 6;
        omOvlKill();
        omOvlChangeStage = 7;
    }
    omOvlChangeStage = 8;
}

void omSysPauseCreate(void);
char const D_800A7AE4_main[] = " SE STP";
char const D_800A7AEC_main[] = " MUSSTP";
char const D_800A7AF4_main[] = " INFO  ";
char const D_800A7AFC_main[] = " LIGHT ";
char const D_800A7B04_main[] = " RESET ";
char const D_800A7B0C_main[] = " CANCEL";

void omSysPauseProc(omObjData *);

// Create the object that runs the minigame pause.
void omSysPauseCreate(void) {
    omObjData *obj;

    obj = omAddObj(0x7FD9, 0, 0, -1, omSysPauseProc);
    omSysPauseObj = obj;
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
}

typedef struct PauseMenuItem {
    /* 0x00 */ u8 disabled;
    /* 0x01 */ u8 x;
    /* 0x02 */ u8 y;
    /* 0x03 */ u8 color;
    /* 0x04 */ u8 selColor;
    /* 0x05 */ char pad5[3];
    /* 0x08 */ char *name;
} PauseMenuItem; // size: 0xC

extern PauseMenuItem omDbgMenuTbl[];
extern s8 HmfPauseF;
extern u16 omPadBtnDown[];
extern u16 omPadBtn[];
extern u8 omPauseHmfSaveTbl[];
extern u16 omSysPauseF;
extern s8 D_800A1785_main;
extern u8 pfBorderColor[];
extern u16 HuAudSeqEnableF;
extern u16 HuAudFXEnableF;
extern s16 omDbgMenuWinNo;
extern s16 omDbgMenuWinNo2;
void pfBorderBlinkSet(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void pfBorderBlinkOff(void);
void pfWinCloseAll(void);
void pfBorderOff(void);
void LightDebugOpen(void);
void LightDebugClose(void);
void pfWinClose(s16);
void pfBorderOn(s32, s32, s32);
s32 HuSndMusStateGet(s16);
void HuAudFXPauseAll(s16 frames);
void HuAudFXResumeAll(void);
void HuWinAllKill(void);

// Debug pause menu ("- PAUSE -"): freeze everything and offer test options.
// No caller was found in the C source.
void omDebugPauseProc(omObjData *obj) {
    u16 pad;
    s32 i;
    u8 close = 0;

    if (obj->work[0] & 1) {
        pad = obj->work[1];
        if (!(obj->work[0] & 4)) {
            sprintf(omDbgStrBuf, "- PAUSE -");
            fontcolor = 4;
            print8(0x7D, 0x61, omDbgStrBuf);
            fontcolor = 0xC;
            print8(0x7C, 0x60, omDbgStrBuf);
            for (i = 0; i < 6; i++) {
                sprintf(omDbgStrBuf, omDbgMenuTbl[i].name);
                if (i == obj->work[2]) {
                    fontcolor = omDbgMenuTbl[i].color;
                    print8(omDbgMenuTbl[i].x + 1, omDbgMenuTbl[i].y + 1, omDbgStrBuf);
                    fontcolor = omDbgMenuTbl[i].selColor;
                    print8(omDbgMenuTbl[i].x, omDbgMenuTbl[i].y, omDbgStrBuf);
                } else {
                    fontcolor = 0;
                    print8(omDbgMenuTbl[i].x + 1, omDbgMenuTbl[i].y + 1, omDbgStrBuf);
                    fontcolor = omDbgMenuTbl[i].color;
                    print8(omDbgMenuTbl[i].x, omDbgMenuTbl[i].y, omDbgStrBuf);
                }
            }
            sprintf(omDbgStrBuf, ">");
            fontcolor = 8;
            print8(omDbgMenuTbl[obj->work[2]].x + 1, omDbgMenuTbl[obj->work[2]].y + 1, omDbgStrBuf);
            fontcolor = 0xF;
            print8(omDbgMenuTbl[obj->work[2]].x, omDbgMenuTbl[obj->work[2]].y, omDbgStrBuf);
            if (omPadBtnDown[pad] & 0x400) {
                HuAudFXPlay(0);
                do {
                    obj->work[2]++;
                    if (obj->work[2] >= 6) {
                        obj->work[2] = 0;
                    }
                } while (omDbgMenuTbl[obj->work[2]].disabled == 1);
            } else if (omPadBtnDown[pad] & 0x800) {
                HuAudFXPlay(0);
                do {
                    if ((s8)--obj->work[2] < 0) {
                        obj->work[2] = 5;
                    }
                } while (omDbgMenuTbl[obj->work[2]].disabled == 1);
            } else if (omPadBtnDown[pad] & 8) {
                obj->work[0] ^= 8;
                if (obj->work[0] & 8) {
                    pfBorderBlinkSet(1, 1, -1, 0x60, 0x80, 0xFF, 0, 0, 0x64);
                } else {
                    pfBorderBlinkOff();
                    pfBorderColor[0] = pfBorderColor[1] = 0;
                    pfBorderColor[2] = 0x90;
                }
            } else if (omPadBtnDown[pad] & 4) {
                obj->work[0] ^= 0x20;
                if (obj->work[0] & 0x20) {
                    pfBorderColor[1] = 0xFF;
                } else {
                    pfBorderColor[1] = 0;
                }
            } else if (omPadBtnDown[pad] & 2) {
                obj->work[0] ^= 0x10;
                if (obj->work[0] & 0x10) {
                    pfBorderColor[0] = 0xFF;
                } else {
                    pfBorderColor[0] = 0;
                }
            } else if (omPadBtnDown[pad] & 1) {
                obj->work[0] ^= 0x40;
                if (obj->work[0] & 0x40) {
                    pfBorderColor[2] = 0xFF;
                } else {
                    pfBorderColor[2] = 0;
                }
            } else if (omPadBtnDown[pad] & 0x8000) {
                omPadBtnDown[pad] = 0;
                HuAudFXPlay(0);
                switch (obj->work[2]) {
                case 0:
                    omPadBtnDown[pad] |= 0x20;
                    break;
                case 1:
                    omSysExitReq = 1;
                    omPadBtnDown[pad] |= 0x20;
                    if (omSysPauseObj->work[0] & 1) {
                        omSysPauseObj->work[0] &= ~1;
                        if (omSysPauseF == 1) {
                            HuWinAllKill();
                        }
                    }
                    break;
                case 2:
                    pfWinCloseAll();
                    omdispinfo = 0;
                    omDbgWinNo = -1;
                    pfBorderOff();
                    obj->work[0] |= 4;
                    LightDebugOpen();
                    break;
                case 3:
                    if ((omdispinfo ^= 1) == 0) {
                        pfWinClose(omDbgWinNo);
                        omDbgWinNo = -1;
                    }
                    break;
                case 4:
                    if ((HuAudSeqEnableF ^= 1) == 0) {
                        HuAudSeqStop();
                    }
                    break;
                case 5:
                    if ((HuAudFXEnableF ^= 1) == 0) {
                        HuAudFXStopAll();
                    }
                    break;
                }
            }
        }
        if (omPadBtnDown[pad] & 0x20) {
            close = 1;
        }
        if (omOvlChangeF == 1) {
            close = 1;
        }
        if (close == 1) {
            obj->work[0] &= ~1;
            if (!(omSysPauseObj->work[0] & 1)) {
                HmfPauseF = omPauseHmfSaveTbl[0];
                for (i = 0; i < ommaxobjs; i++) {
                    if (!(omobjall[i].stat & 0x21)) {
                        omResetStatBit(&omobjall[i], 0x10);
                    }
                }
                for (i = 0; i < omPrcNum; i++) {
                    if (!(omPrcStatTbl[i].stat & 0x21)) {
                        omPrcResetStatBit(omPrcStatTbl[i].processInstance, 0x10);
                        if (!(omPrcStatTbl[i].stat & 0x40)) {
                            omPrcStatTbl[i].processInstance->stat &= ~1;
                        }
                    }
                }
                HuSndMusResume(HuAudSeqId, 0);
                if (D_800A1785_main == 1) {
                    HuSndMusResume(1, 0);
                    D_800A1785_main = 0;
                }
                HuAudFXResumeAll();
                if (HuAudStat & 8) {
                    HuAudStat &= ~8;
                }
                for (i = 0; i < 4; i++) {
                    if (CheckControllerRead(i)) {
                        ResetVibrator(i);
                    }
                }
            }
            if (!(obj->work[0] & 4)) {
                pfWinClose(omDbgMenuWinNo);
                pfWinClose(omDbgMenuWinNo2);
            }
            obj->work[0] &= ~4;
            pfBorderOff();
            LightDebugClose();
        }
    } else if (WipeStatGet() != 1 && omOvlChangeF != 1) {
        for (i = 0; i < 4; i++) {
            if (CheckControllerRead(i) && (omPadBtnDown[i] & 0x20) && !((omPadBtn[i] | omPadBtnDown[i]) & 0x10)) {
                omPauseHmfSaveTbl[0] = HmfPauseF;
                HmfPauseF = 1;
                obj->work[0] = 1;
                obj->work[1] = i;
                for (i = 0; i < ommaxobjs; i++) {
                    if (!(omobjall[i].stat & 0x21)) {
                        omSetStatBit(&omobjall[i], 0x10);
                    }
                }
                for (i = 0; i < omPrcNum; i++) {
                    if (!(omPrcStatTbl[i].stat & 0x21)) {
                        omPrcSetStatBit(omPrcStatTbl[i].processInstance, 0x10);
                        omPrcStatTbl[i].processInstance->stat |= 1;
                    }
                }
                omDbgMenuWinNo = pfWinOpen(0x78, 0x60, 0xD0, 0xA8, 0x40FF);
                omDbgMenuWinNo2 = pfWinOpen(0x74, 0x5C, 0xCC, 0xA4, 0x90FF);
                pfBorderOn(0, 0, 0x90);
                HuSndMusPause(HuAudSeqId);
                if (HuSndMusStateGet(1) == 4) {
                    HuSndMusPause(1);
                    D_800A1785_main = 1;
                }
                HuAudFXPauseAll(4);
                for (i = 0; i < 4; i++) {
                    if (CheckControllerRead(i)) {
                        ResetVibrator(i);
                    }
                }
                return;
            }
        }
    }
}

extern u8 pauseInfoDispF;
extern s16 D_800A1894_main[];
extern u8 HuWinInitF;
void PauseInfoKill(void);
void PauseInfoCreate(void);

// Minigame pause: Start freezes objects and processes and shows the pause windows.
void omSysPauseProc(omObjData *obj) {
    s32 i;
    s32 j;
    u8 type;

    if (omPauseDisableF != 0) {
        return;
    }
    if (obj->work[0] & 1) {
        if (pauseInfoDispF == 0) {
            return;
        }
        if ((omPadBtnDown[(u16)obj->work[1]] & 0x1000) || omOvlChangeF == 1 || omPauseHmfSaveTbl[1] == 1) {
            omPauseHmfSaveTbl[1] = 0;
            HmfPauseF = 0;
            obj->work[0] &= ~1;
            for (i = 0; i < ommaxobjs; i++) {
                if (!(omobjall[i].stat & 0x21)) {
                    omResetStatBit(&omobjall[i], 0x10);
                }
            }
            for (i = 0; i < omPrcNum; i++) {
                if (!(omPrcStatTbl[i].stat & 0x21)) {
                    omPrcResetStatBit(omPrcStatTbl[i].processInstance, 0x10);
                    if (!(omPrcStatTbl[i].stat & 0x40)) {
                        omPrcStatTbl[i].processInstance->stat &= ~1;
                    }
                }
            }
            if (_CheckFlag(0xF)) {
                espDispOn(omPauseMarkerSprId);
            }
            for (i = 0; i < 4; i++) {
                if (CheckControllerRead(i)) {
                    ResetVibrator(i);
                }
            }
            if (omSysPauseF == 1) {
                HuWinAllKill();
            }
            PauseInfoKill();
            HuSndMusResume(HuAudSeqId, 0);
            if (D_800A1785_main == 1) {
                HuSndMusResume(1, 0);
                D_800A1785_main = 0;
            }
            HuAudFXResumeAll();
            if (HuAudStat & 8) {
                HuAudStat &= ~8;
            }
        }
        return;
    }
    for (j = 0; j < 4; j++) {
        if (CheckControllerRead(GwPlayer[j].pad) && _CheckFlag(0xF) && omPauseEnableF == 1
            && (omPadBtnDown[GwPlayer[j].pad] & 0x10)) {
            omSysExitReq = 1;
            return;
        }
    }
    if (WipeStatGet() == 1 || omSysExitReq == 1 || omOvlChangeF == 1 || !(omovlstat & 4)) {
        return;
    }
    for (j = 0; j < 4; j++) {
        if (!CheckControllerRead(GwPlayer[j].pad)) {
            continue;
        }
        type = D_800A6D44_main[GwSystem.minigame_index - 1].minigameType;
        if (type == 7) {
            if (j != 0) {
                continue;
            }
        } else if (GwPlayer[j].group >= D_800A1894_main[type]) {
            continue;
        }
        if (omPadBtnDown[GwPlayer[j].pad] & 0x1000) {
            pauseInfoDispF = 0;
            omPauseHmfSaveTbl[1] = 0;
            HmfPauseF = 1;
            obj->work[0] = 1;
            obj->work[1] = GwPlayer[j].pad;
            for (i = 0; i < ommaxobjs; i++) {
                if (!(omobjall[i].stat & 0x21)) {
                    omSetStatBit(&omobjall[i], 0x10);
                }
            }
            for (i = 0; i < omPrcNum; i++) {
                if (!(omPrcStatTbl[i].stat & 0x21)) {
                    omPrcSetStatBit(omPrcStatTbl[i].processInstance, 0x10);
                    omPrcStatTbl[i].processInstance->stat |= 1;
                }
            }
            if (HuWinInitF != 1) {
                HuWinInit();
                omSysPauseF = 1;
            } else {
                omSysPauseF = 0;
            }
            PauseInfoCreate();
            if (_CheckFlag(0xF)) {
                espDispOff(omPauseMarkerSprId);
            }
            HuSndMusPause(HuAudSeqId);
            if (HuSndMusStateGet(1) == 4) {
                HuSndMusPause(1);
                D_800A1785_main = 1;
            }
            HuAudFXPauseAll(4);
            for (i = 0; i < 4; i++) {
                if (CheckControllerRead(i)) {
                    ResetVibrator(i);
                }
            }
            return;
        }
    }
}


// True while the game is paused.
u16 omPauseChk(void) {
    if (omSysPauseObj == NULL) {
        return 0;
    }
    return omSysPauseObj->work[0] & 1;
}

// Freeze all objects and processes, except those marked 0x80 or 1.
s32 omAllPause(void) {
    s32 i;

    if (WipeStatGet() == 1 || omOvlChangeF == 1) {
        return 0;
    }
    omAllPauseF = 1;
    for (i = 0; i < ommaxobjs; i++) {
        if (!(omobjall[i].stat & 0x81)) {
            omSetStatBit(&omobjall[i], 0x40);
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        if (!(omPrcStatTbl[i].stat & 0x81)) {
            omPrcSetStatBit(omPrcStatTbl[i].processInstance, 0x40);
            omPrcStatTbl[i].processInstance->stat |= 1;
        }
    }
    return 1;
}

// Undo omAllPause.
void omAllResume(void) {
    s32 i;

    omAllPauseF = 0;
    for (i = 0; i < ommaxobjs; i++) {
        if (!(omobjall[i].stat & 0x81)) {
            omResetStatBit(&omobjall[i], 0x40);
        }
    }
    for (i = 0; i < omPrcNum; i++) {
        if (!(omPrcStatTbl[i].stat & 0x81)) {
            omPrcResetStatBit(omPrcStatTbl[i].processInstance, 0x40);
            if (!(omPrcStatTbl[i].stat & 0x10)) {
                omPrcStatTbl[i].processInstance->stat &= ~1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        ResetVibrator(i);
    }
}

// Set up the standard objects an overlay asks for in its stat bits, and the
// blinking marker when flag 0xF is set.
void omSysObjInit(void) {
    MGCoinsReset();
    if (omovlstat & 0x10) {
        omSysPauseCreate();
        if (omovlstat & 4) {
            omPauseDisableF = 1;
        }
    }
    if (omovlstat & 0x20) {
        omPracticeQuitCreate();
    }
    HuAudFadeCreate();
    if (_CheckFlag(0xF) != 0) {
        omPauseMarkerFileId = espFileLoad(0x94);
        omPauseMarkerSprId = InitEspriteSlot(omPauseMarkerFileId, 0, 1);
        espTPLvlSet(omPauseMarkerSprId, 0x100);
        espPriSet(omPauseMarkerSprId, 1);
        omPracticeMarkPosNo = D_800A18B7_main[GwSystem.minigame_index];
        espPosSet(omPauseMarkerSprId, omPauseMarkerPosTbl[omPracticeMarkPosNo][0], omPauseMarkerPosTbl[omPracticeMarkPosNo][1]);
        omPracticeMarkAlpha = 0;
        omSetStatBit(omAddObj(10, 0, 0, -1, omPracticeMarkProc), 0xA0);
    }
}

// Fade the marker sprite in and out, visible only while omPauseEnableF is 1.
void omPracticeMarkProc(omObjData *obj) {
    omPracticeMarkAlpha += 10;
    if (omPracticeMarkAlpha > 180) {
        omPracticeMarkAlpha -= 180;
    }
    espTPLvlSet(omPauseMarkerSprId, sindf(omPracticeMarkAlpha) * 255.0f);
    espPosSet(omPauseMarkerSprId, omPauseMarkerPosTbl[omPracticeMarkPosNo][0], omPauseMarkerPosTbl[omPracticeMarkPosNo][1]);
    if (omPauseEnableF == 1) {
        espDispOn(omPauseMarkerSprId);
    } else {
        espDispOff(omPauseMarkerSprId);
    }
}

// Request a change of video mode before the next overlay starts.
void omVideoModeRequest(s32 videoMode) {
    omVideoModeChangeF = 1;
    omOvlChangeDelay = 4;
    omVideoModeReq = videoMode;
}

// Request new graphics buffer sizes before the next overlay starts.
void omBufferSizeRequest(u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum) {
    HuGfxVtxBufNum = vtxBufNum;
    HuGfxBufNum = gfxBufNum;
    HuGfxMtxBufNum = mtxBufNum;
    omVideoModeChangeF = 1;
    omOvlChangeDelay = 4;
}

extern s16 omSharedOvlMode;
void OvlSectionLoad(s32, s32);

// Load the code shared by this kind of overlay (board, minigame or menu).
// Data and BSS are reloaded every time, the code only when the kind changes.
void omSharedOvlLoad(void) {
    s16 mode;

    if (omovlstat & 5) {
        mode = 2;
    } else if (omovlstat & 2) {
        mode = 0;
    } else if (omovlstat & 0x4000) {
        mode = 1;
    } else {
        return;
    }
    if (mode == omSharedOvlMode) {
        OvlSectionLoad(mode, 6);
    } else {
        OvlSectionLoad(mode, 7);
    }
    omSharedOvlMode = mode;
}
