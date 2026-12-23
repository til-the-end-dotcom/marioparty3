#include "common.h"
#include "mesChk.h"

// Sets up the camera and lights and starts the viewer.
void mesChk_Init() {
    omObjData *camObj;

    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 10);
    HuWinInit();
    camObj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    Center.y = 100.0f;
    CZoom = 600.0f;
    CRot.x = -30.0f;
    omSetStatBit(camObj, 0xA0);
    if (omdispinfo != 0) {
        omdispinfo = 0;
        pfWinClose(D_800A1786_main);
        D_800A1786_main = -1;
    }
    omAddObj(0x2710, 0, 0, -1, mesChk_CheckExit);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    omAddPrcObj(mesChk_MainProc, 0x3F00, 0x800, 0);
    omAddPrcObj(mesChk_BackModelProc, 0x3F00, 0x800, 0);
    WipeCreateIn(0, 0);
    D_800CD280_main = 1;
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
}

// Runs the viewer, then asks to leave the overlay.
void mesChk_MainProc() {
    mesChk_ViewMessages();
    mesChk_ExitF = 1;
    HuWinAllKill();
    while (1) {
        HuPrcVSleep();
    }
}

// The viewer: lists the groups in mesChk_EntryTbl and steps through their messages.
void mesChk_ViewMessages(void) {
    s16 size[2];
    s16 mesWin;
    s16 nameWin;
    s16 groupNum;
    s16 doneF;
    MesChkEntry *entry;
    u8 *mes;
    u8 *chr;
    s16 i;
    s16 group;
    s16 mesNum;
    s32 style7F;
    s16 noWaitF;

    for (groupNum = 0; mesChk_EntryTbl[groupNum].start != 0xFFFF; groupNum++) {
    }
    nameWin = HuWinPortraitCreate(-1, 60, 20, 200, 20, 0);
    HuWinPortraitOpen(nameWin);
    group = 0;
    doneF = 0;
    do {
        entry = &mesChk_EntryTbl[group];
        for (i = 0; i < strlen(entry->name); i++) {
            if (entry->name[i] == '.') {
                entry->name[i] = 0x85;
            }
            if (entry->name[i] == '!') {
                entry->name[i] = 0xC2;
            }
            if (entry->name[i] == '_' || entry->name[i] == '-') {
                entry->name[i] = '=';
            }
        }
        HuWinMesClear(nameWin);
        HuWinMesSet(nameWin, (s32)entry->name, -1, -1);
        if (entry->end == 0) {
            entry->end = entry->start;
        }
        HuWinMesRangeSizeGet(size, entry->start, entry->end);
        // Use window style 7 when the message has three bytes in a row from 0x10, 0x20 and 0x1A
        // among its first few, else style 0. The same test is made for each message below.
        mes = HuStrRead((void *)entry->start);
        for (i = 0, chr = mes; i < 5; i++, chr++) {
            if ((chr[0] == 0x10 || chr[0] == 0x20 || chr[0] == 0x1A) &&
                (chr[1] == 0x10 || chr[1] == 0x20 || chr[1] == 0x1A) &&
                (chr[2] == 0x10 || chr[2] == 0x20 || chr[2] == 0x1A)) {
                break;
            }
        }
        HuStrFree(mes);
        if (i == 5) {
            mesWin = HuWinPortraitCreate(0, 50, 44, size[0], size[1], 0);
            style7F = 0;
        } else {
            mesWin = HuWinPortraitCreate(7, 50, 44, size[0], size[1], 0);
            style7F = 1;
        }
        HuWinAdvanceButtonSet(mesWin, 0x3F);
        HuWinBGColSet(mesWin, 0xC0, 0x20, 0xC0);
        HuWinPortraitOpen(mesWin);
        mesNum = entry->start;
        while (mesNum <= entry->end) {
            HuWinMesClear(mesWin);
            mes = HuStrRead((void *)mesNum);
            chr = mes;
            // A 0xFF byte in the message means: do not wait for a button after it.
            noWaitF = 0;
            while (*chr != 0) {
                if (*chr == 0xFF) {
                    noWaitF = 1;
                    break;
                }
                chr += (*chr == 0x18);
                chr++;
            }
            chr = mes;
            for (i = 0; i < 5; i++, chr++) {
                if ((chr[0] == 0x10 || chr[0] == 0x20 || chr[0] == 0x1A) &&
                    (chr[1] == 0x10 || chr[1] == 0x20 || chr[1] == 0x1A) &&
                    (chr[2] == 0x10 || chr[2] == 0x20 || chr[2] == 0x1A)) {
                    break;
                }
            }
            if ((style7F == 1) & (i == 5)) {
                HuWinPortraitChange(mesWin, 0);
                style7F = 0;
            } else if ((i != 5) & (style7F != 1)) {
                HuWinPortraitChange(mesWin, 7);
                style7F = 1;
            }
            HuStrFree(mes);
            HuWinMesSet(mesWin, mesNum, -1, -1);
            while (HuWinStatGet(mesWin) != 0) {
                HuPrcVSleep();
            }
            if (D_800CC69C_main[mesWin].unk_30 != 0) {
                HuWinChoiceWait(mesWin, 0, 0);
            } else if (noWaitF == 0) {
                while (!(D_800D5558_main[0] & 0xC03F)) {
                    HuPrcVSleep();
                }
            }
            if ((D_800CC69C_main[mesWin].unkA8 & 0x4000) || (D_800D5558_main[0] & 0x4000)) {
                if (entry->start < mesNum) {
                    mesNum -= 2;
                } else {
                    mesNum -= 1;
                }
            }
            if ((D_800CC69C_main[mesWin].unkA8 & 8) || (D_800D5558_main[0] & 8)) {
                if (group != 0) {
                    group -= 2;
                } else {
                    group -= 1;
                }
                break;
            }
            if ((D_800CC69C_main[mesWin].unkA8 & 4) || (D_800D5558_main[0] & 4)) {
                break;
            }
            if ((D_800CC69C_main[mesWin].unkA8 & 2) || (D_800D5558_main[0] & 2)) {
                if (group - 5 >= 0) {
                    group -= 6;
                } else {
                    group = -1;
                }
                break;
            }
            if ((D_800CC69C_main[mesWin].unkA8 & 1) || (D_800D5558_main[0] & 1)) {
                if (group + 5 < groupNum) {
                    group += 4;
                } else {
                    group = groupNum - 1;
                }
                break;
            }
            if ((D_800CDA7C_main[0] & 0x30) == 0x30) {
                doneF = 1;
                break;
            }
            mesNum++;
        }
        HuWinKill(mesWin);
        D_800CC69C_main[mesWin].unkA8 = 0;
        group++;
        if (group >= groupNum) {
            group--;
        }
    } while (doneF == 0);
}

// Starts fading out once the viewer has ended or D_800D530C_main is set.
void mesChk_CheckExit(omObjData *obj) {
    if ((mesChk_ExitF != 0) || (D_800D530C_main != 0)) {
        WipeCreateOut(0, 8);
        obj->func = &mesChk_ExitWait;
        HuAudSeqFadeOut(0x3C);
    }
}

// Leaves the overlay when the fade has finished.
void mesChk_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// Animates the background model until the viewer ends.
void mesChk_BackModelProc(void) {
    s16 model;
    s16 motion;
    void *handle;
    s16 frame;

    model = ModelRead3(0x700A0, 0x2A9);
    motion = ModelRead3(0x70001, 8);
    Hu3DMotionCopy(model, motion);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 100.0f);
    handle = Hu3DMotionBake(model, 2);
    frame = 0;
    while (1) {
        HuPrcVSleep();
        if (mesChk_ExitF != 0) {
            break;
        }
        Hu3DMotionBakeSet(model, handle, frame);
        if (frame >= D_800CCF58_main[HmfModelData[motion].unk02].unk02) {
            frame = 0;
        }
        frame += 2;
    }
    Hu3DMotionBakeKill(handle);
    while (1) {
        HuPrcVSleep();
    }
}

const u32 D_801069E0_meschk[] = { 0 };

const char mesChk_Name_yakusyoku[] = "yakusyoku";

const char mesChk_Name_wakarukana[] = "wakarukana";

const char mesChk_Name_teresa[] = "teresa";

const char mesChk_Name_storymode[] = "storymode";

const char mesChk_Name_story_record[] = "story_record";

const char mesChk_Name_starlevel[] = "starlevel";

const char mesChk_Name_stariti[] = "stariti";

const char mesChk_Name_soundbox[] = "soundbox";

const char mesChk_Name_select[] = "select";

const char mesChk_Name_Sdemo_L[] = "Sdemo_L";

const char mesChk_Name_Sdemo[] = "Sdemo";

const char mesChk_Name_save[] = "save";

const char mesChk_Name_Room_gamble[] = "Room_gamble";

const char mesChk_Name_Room_freeplay[] = "Room_freeplay";

const char mesChk_Name_Room_battle[] = "Room_battle";

const char mesChk_Name_quizparty_c[] = "quizparty_c";

const char mesChk_Name_quizparty_b[] = "quizparty_b";

const char mesChk_Name_quizparty_a[] = "quizparty_a";

const char mesChk_Name_playername[] = "playername";

const char mesChk_Name_pause[] = "pause";

const char mesChk_Name_party_record[] = "party_record";

const char mesChk_Name_otachara[] = "otachara";

const char mesChk_Name_option[] = "option";

const char mesChk_Name_OPdemo[] = "OPdemo";

const char mesChk_Name_narebox[] = "narebox";

const char mesChk_Name_name[] = "name";

const char mesChk_Name_Mstar[] = "Mstar";

const char mesChk_Name_minigame_title[] = "minigame_title";

const char mesChk_Name_minigame_settei[] = "minigame_settei";

const char mesChk_Name_minigame_record[] = "minigame_record";

const char mesChk_Name_minigame_book[] = "minigame_book";

const char mesChk_Name_M_S_starlift[] = "M_S_starlift";

const char mesChk_Name_M_P_starlift[] = "M_P_starlift";

const char mesChk_Name_last5[] = "last5";

const char mesChk_Name_koopamasu[] = "koopamasu";

const char mesChk_Name_keyman[] = "keyman";

const char mesChk_Name_kettou[] = "kettou";

const char mesChk_Name_kakusiblock[] = "kakusiblock";

const char mesChk_Name_itemsetumei[] = "itemsetumei";

const char mesChk_Name_itemminikoopa[] = "itemminikoopa";

const char mesChk_Name_itemmasu[] = "itemmasu";

const char mesChk_Name_itemkinopio[] = "itemkinopio";

const char mesChk_Name_item[] = "item";

const char mesChk_Name_inst_practice[] = "inst_practice";

const char mesChk_Name_inst_omake[] = "inst_omake";

const char mesChk_Name_inst_item[] = "inst_item";

const char mesChk_Name_inst_duel[] = "inst_duel";

const char mesChk_Name_inst_battle[] = "inst_battle";

const char mesChk_Name_inst_4player[] = "inst_4player";

const char mesChk_Name_inst_2vs2[] = "inst_2vs2";

const char mesChk_Name_inst_1vs3[] = "inst_1vs3";

const char mesChk_Name_hiroba[] = "hiroba";

const char mesChk_Name_help[] = "help";

const char mesChk_Name_gamblemasu[] = "gamblemasu";

const char mesChk_Name_gamble4[] = "gamble4";

const char mesChk_Name_gamble3[] = "gamble3";

const char mesChk_Name_gamble2[] = "gamble2";

const char mesChk_Name_gamble1[] = "gamble1";

const char mesChk_Name_fileselect[] = "fileselect";

const char mesChk_Name_Dhelp[] = "Dhelp";

const char mesChk_Name_D_syousai[] = "D_syousai";

const char mesChk_Name_D_start[] = "D_start";

const char mesChk_Name_D_S_starlift[] = "D_S_starlift";

const char mesChk_Name_D_Rule[] = "D_Rule";

const char mesChk_Name_D_R_starlift[] = "D_R_starlift";

const char mesChk_Name_D_P_starlift[] = "D_P_starlift";

const char mesChk_Name_D_map6[] = "D_map6";

const char mesChk_Name_D_map5[] = "D_map5";

const char mesChk_Name_D_map1[] = "D_map1";

const char mesChk_Name_D_kekka[] = "D_kekka";

const char mesChk_Name_D_event[] = "D_event";

const char mesChk_Name_D_battle[] = "D_battle";

const char mesChk_Name_charname[] = "charname";

const char mesChk_Name_chancetime[] = "chancetime";

const char mesChk_Name_battlemasu[] = "battlemasu";

const char mesChk_Name_bankmasu[] = "bankmasu";

const char mesChk_Name_B6_hasi[] = "B6_hasi";

const char mesChk_Name_B6_guruguru[] = "B6_guruguru";

const char mesChk_Name_B6_bomb[] = "B6_bomb";

const char mesChk_Name_B6_ana[] = "B6_ana";

const char mesChk_Name_B5_torokko[] = "B5_torokko";

const char mesChk_Name_B5_battan[] = "B5_battan";

const char mesChk_Name_B4_tyorobu[] = "B4_tyorobu";

const char mesChk_Name_B4_mori[] = "B4_mori";

const char mesChk_Name_B4_kinokio[] = "B4_kinokio";

const char mesChk_Name_B3_star[] = "B3_star";

const char mesChk_Name_B3_saboten[] = "B3_saboten";

const char mesChk_Name_B2_submarine[] = "B2_submarine";

const char mesChk_Name_B2_ika[] = "B2_ika";

const char mesChk_Name_B2_ankou[] = "B2_ankou";

const char mesChk_Name_B1_turuturu[] = "B1_turuturu";

const char mesChk_Name_B1_lake[] = "B1_lake";

const char mesChk_Name_B_syousai[] = "B_syousai";

const char mesChk_Name_B_start[] = "B_start";

const char mesChk_Name_B_S_starlift[] = "B_S_starlift";

const char mesChk_Name_B_Rule[] = "B_Rule";

const char mesChk_Name_B_R_starlift[] = "B_R_starlift";

const char mesChk_Name_B_P_starlift[] = "B_P_starlift";

const char mesChk_Name_B_kekka[] = "B_kekka";

const char mesChk_Name_B1_snowman[] = "B1_snowman";
