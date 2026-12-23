#include "WaluigisIsland.h" // the copy next to this file
#include "gcc/memory.h"
#include "mallocblock.h"
#include "../ovl_80_shared_board/1006F0.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/105D50.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/10C230.h"
#include "../ovl_80_shared_board/113520.h"
#include "../ovl_80_shared_board/113750.h"
#include "../ovl_80_shared_board/EA790.h"
#include "../ovl_80_shared_board/EAB00.h"
#include "../ovl_80_shared_board/EB2F0.h"
#include "../ovl_80_shared_board/EC3B0.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/EDDB0.h"
#include "../ovl_80_shared_board/EE660.h"
#include "../ovl_80_shared_board/F5070.h"
#include "../ovl_80_shared_board/F5B90.h"
#include "../ovl_80_shared_board/F5E80.h"
#include "../ovl_80_shared_board/F9DE0.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/FFB10.h"

/* Star-space order and board model resources. */
s16 mb6ev_StarShuffleOrder[] = { 2, 3, 4, 5, 6, 7, 0, 1 };
s16 mb6ev_StarSwapMinIndex[] = { 0, 0, 0, 0, 0, 0, 1, 1 };
s16 mb6ev_StarFlag[] = { 6, 7, 8, 9, 10, 11, 12, 13 };
s16 mb6ev_StarMasu[] = { 22, 9, 19, 39, 47, 78, 69, 85 };
s16 mb6ev_StarGuideMasu[] = { 99, 100, 101, 102, 103, 104, 105, 106 };
s32 mb6ev_StarGuideFaceTbl[] = {
    0x000A007E,
    0x000A007F,
    0x000A0080,
    0x000A0081,
    0x000A0082,
    0x000A0083,
    0x000A0084,
};
s32 mb6ev_StarGuideMesTbl[] = {
    0x00005E02,
    0x00005E03,
    0x00005E04,
    0x00005E05,
    0x00005E06,
    0x00005E07,
    0x00005E08,
};
s32 mb6ev_StarStolenF = 0;
s16 mb6_MasuBlockTblExt[] = { 0x5F, -1 };

/* Blocked spaces, board links, and model placement. */
s16 mb6_MasuBlockTbl[] = {
    22, 9, 19, 39, 47, 78, 69, 85,
    41, 42, 43, 45, 46, 36, 48, 49,
    50, 32, 35, 37, 38, 40, 51, -1
};

s16 mb6_MillenniumStarMapIconOfs[][2] = {
    { 1, -4 },
    { 1, -4 },
    { 0, -4 },
    { 6, 0 },
    { -4, 0 },
    { -4, 4 },
    { 6, 0 },
    { 0, -2 }
};

s16 mb6_TeresaMapIconOfs[][2] = {
    { 2, -2 },
    { 0, 0 }
};

s16 mb6_BankMapIconOfs[][2] = {
    { 0, 0 },
    { 0, 0 }
};

s16 mb6_ShopMapIconOfs[][2] = {
    { 2, -2 },
    { 0, 0 }
};

s16 mb6_GateMapPos[][2] = {
    { 0, 0 },
    { 0, 0 }
};

s16 mb6_GateDirMasu[][2] = {
    { 131, 137 },
    { 150, 130 }
};

s16 mb6_MillenniumStarModelMasu[] = { 99, 100, 101, 102, 103, 104, 105, 106 };

s16 mb6_MillenniumStarFlag[] = { 6, 7, 8, 9, 10, 11, 12, 13 };

s16 mb6_TeresaMasu[] = { 128, 0 };

s16 mb6_BankCoinMasu[] = { 147, 146 };

Vec mb6_BankCoinOfs[] = {
    { -3.0f, 0.0f, -2.0f },
    { 0.0f, 2.0f, 2.0f },
    { 1.0f, 5.5f, -3.0f },
    { 3.5f, 8.0f, 4.0f },
    { -1.0f, 12.0f, 11.0f }
};

Vec mb6_BankCoinRot[] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -15.0f, 0.0f, 0.0f },
    { 20.0f, 0.0f, -30.0f },
    { 45.0f, 0.0f, 45.0f }
};

s16 mb6_GateMasu[] = { 136, 141 };

s16 mb6_GateMdlTbl[] = { 38, 39, 40, 41, 42, 43 };

u32 mb6_GateMot1[] = { 1, 0x130163 };

u32 mb6_GateMot2[] = { 1, 0x130168 };

u32 mb6_GateMot3[] = { 1, 0x13016F };

u32 mb6_GateMot4[] = { 1, 0x130176 };

u32 mb6_GateMot5[] = { 1, 0x130180 };

u32 mb6_GateMot6[] = { 1, 0x130184 };

u32 *mb6_GateMotTbl[] = { mb6_GateMot1, mb6_GateMot2, mb6_GateMot3, mb6_GateMot4, mb6_GateMot5, mb6_GateMot6 };

s32 mb6_KeyGateOpenSfx[] = {
    328, 328, 328, 328, 328, 328, -1, -1,
    -1
};

s32 mb6_KeyGateOpenSfx2[] = {
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1
};

s32 mb6_KeyGateOpenSfx2Delay[] = {
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1
};

s32 mb6_GateCloseSfx[] = {
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1
};

s16 mb6_BankIconMasu[] = { 143, 142 };

s16 mb6_ShopMapIconMasu[] = { 144, 140 };

Object *mb6_WarpExitMdl = NULL;

s16 mb6_WarpHoleMasu[] = { 133, 120, 135, 0 };

Object *mb6_WarpHoleBaseMdl = NULL;

u8 *mb6_BombAnimData = NULL;

s16 mb6_BombAnimId = -1;

s16 mb6_PathSwitchMasu[] = { 117, 112 };

s16 mb6_PathSwitchDirMasu[][2] = {
    { 115, 116 },
    { 113, 151 }
};

Object *mb6_PathSwitchBaseMdl = NULL;

/* CPU decisions for the board junctions. */
DecisionTreeNonLeafNode mb6ev_Branch1ComTreeA[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch1ComTreeB[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch1ComTreeC[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch1ComTree[] = { mb6ev_Branch1ComTreeA, mb6ev_Branch1ComTreeB, mb6ev_Branch1ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch2ComTreeASub1[] = {
    { 12, { .data = 0x00000019 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch2ComTreeA[] = {
    { 3, { .data = 0x00000001 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000080 }, { .node_data = mb6ev_Branch2ComTreeASub1 } },
    { 3, { .data = 0x00000010 }, { .data = 0x1B54233C } },
    { 8, { .data = 0x00000001 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch2ComTreeB[] = {
    { 2, { .data = 0x0000007C }, { .data = 0x0B54233C } },
    { 8, { .data = 0x00000001 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch2ComTreeC[] = {
    { 2, { .data = 0x0000007C }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000080 }, { .data = 0x1B54233C } },
    { 3, { .data = 0x00000001 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch2ComTree[] = { mb6ev_Branch2ComTreeA, mb6ev_Branch2ComTreeB, mb6ev_Branch2ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch3ComTreeA[] = {
    { 2, { .data = 0x00000060 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000018 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch3ComTreeB[] = {
    { 2, { .data = 0x00000084 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000018 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch3ComTreeC[] = {
    { 2, { .data = 0x0000009C }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000060 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch3ComTree[] = { mb6ev_Branch3ComTreeA, mb6ev_Branch3ComTreeB, mb6ev_Branch3ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch4ComTreeASub1[] = {
    { 12, { .data = 0x00000014 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch4ComTreeA[] = {
    { 2, { .data = 0x00000040 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000020 }, { .node_data = mb6ev_Branch4ComTreeASub1 } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch4ComTreeB[] = {
    { 2, { .data = 0x00000040 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x0000001C }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch4ComTreeC[] = {
    { 2, { .data = 0x00000020 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x0000001C }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch4ComTree[] = { mb6ev_Branch4ComTreeA, mb6ev_Branch4ComTreeB, mb6ev_Branch4ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch5ComTreeA[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch5ComTreeB[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000060 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch5ComTreeC[] = {
    { 2, { .data = 0x00000060 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch5ComTree[] = { mb6ev_Branch5ComTreeA, mb6ev_Branch5ComTreeB, mb6ev_Branch5ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch6ComTreeA[] = {
    { 2, { .data = 0x00000019 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000006 }, { .data = 0x0B54233C } },
    { 3, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch6ComTreeB[] = {
    { 2, { .data = 0x00000019 }, { .data = 0x1B54233C } },
    { 3, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch6ComTreeC[] = {
    { 2, { .data = 0x00000006 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch6ComTree[] = { mb6ev_Branch6ComTreeA, mb6ev_Branch6ComTreeB, mb6ev_Branch6ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch7ComTreeA[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch7ComTreeB[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch7ComTreeC[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch7ComTree[] = { mb6ev_Branch7ComTreeA, mb6ev_Branch7ComTreeB, mb6ev_Branch7ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch8ComTreeA[] = {
    { 2, { .data = 0x00000004 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch8ComTreeB[] = {
    { 2, { .data = 0x00000004 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch8ComTreeC[] = {
    { 2, { .data = 0x00000004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch8ComTree[] = { mb6ev_Branch8ComTreeA, mb6ev_Branch8ComTreeB, mb6ev_Branch8ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch9ComTreeA[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch9ComTree[] = { mb6ev_Branch9ComTreeA, mb6ev_Branch9ComTreeA, mb6ev_Branch9ComTreeA };

DecisionTreeNonLeafNode mb6ev_Branch10ComTreeA[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch10ComTree[] = { mb6ev_Branch10ComTreeA, mb6ev_Branch10ComTreeA, mb6ev_Branch10ComTreeA };

DecisionTreeNonLeafNode mb6ev_Branch11ComTreeA[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch11ComTreeB[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch11ComTreeCSub1[] = {
    { 9, { .data = 0x00000007 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch11ComTreeCSub2Sub1[] = {
    { 12, { .data = 0x00000014 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch11ComTreeCSub2[] = {
    { 9, { .data = 0x00000003 }, { .node_data = mb6ev_Branch11ComTreeCSub2Sub1 } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch11ComTreeC[] = {
    { 2, { .data = 0x00000008 }, { .node_data = mb6ev_Branch11ComTreeCSub1 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6ev_Branch11ComTreeCSub2 } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch11ComTree[] = { mb6ev_Branch11ComTreeA, mb6ev_Branch11ComTreeB, mb6ev_Branch11ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch12ComTreeA[] = {
    { 2, { .data = 0x00000006 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000019 }, { .data = 0x0B54233C } },
    { 3, { .data = 0x00000002 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch12ComTreeB[] = {
    { 2, { .data = 0x00000006 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000019 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch12ComTreeCSub1[] = {
    { 1, { .data = 0x00000019 }, { .data = 0x1B54233C } },
    { 9, { .data = 0x00000005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch12ComTreeCSub2[] = {
    { 9, { .data = 0x00000004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch12ComTreeC[] = {
    { 2, { .data = 0x00000008 }, { .node_data = mb6ev_Branch12ComTreeCSub1 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6ev_Branch12ComTreeCSub2 } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch12ComTree[] = { mb6ev_Branch12ComTreeA, mb6ev_Branch12ComTreeB, mb6ev_Branch12ComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch13RevComTreeA[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch13RevComTreeB[] = {
    { 2, { .data = 0x00000001 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch13RevComTreeC[] = {
    { 2, { .data = 0x00000001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch13RevComTree[] = { mb6ev_Branch13RevComTreeA, mb6ev_Branch13RevComTreeB, mb6ev_Branch13RevComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch14RevComTreeA[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch14RevComTreeB[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch14RevComTreeC[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch14RevComTree[] = { mb6ev_Branch14RevComTreeA, mb6ev_Branch14RevComTreeB, mb6ev_Branch14RevComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch15RevComTreeA[] = {
    { 2, { .data = 0x00000081 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch15RevComTreeB[] = {
    { 2, { .data = 0x00000020 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch15RevComTreeC[] = {
    { 2, { .data = 0x00000020 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000081 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch15RevComTree[] = { mb6ev_Branch15RevComTreeA, mb6ev_Branch15RevComTreeB, mb6ev_Branch15RevComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch16RevComTreeA[] = {
    { 2, { .data = 0x00000001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch16RevComTreeB[] = {
    { 2, { .data = 0x00000080 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch16RevComTreeC[] = {
    { 2, { .data = 0x00000080 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000001 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch16RevComTree[] = { mb6ev_Branch16RevComTreeA, mb6ev_Branch16RevComTreeB, mb6ev_Branch16RevComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch17RevComTreeA[] = {
    { 2, { .data = 0x00000080 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode *mb6ev_Branch17RevComTree[] = { mb6ev_Branch17RevComTreeA, mb6ev_Branch17RevComTreeA, mb6ev_Branch17RevComTreeA };

DecisionTreeNonLeafNode mb6ev_Branch18RevComTreeA[] = {
    { 2, { .data = 0x00000078 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000080 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch18RevComTreeB[] = {
    { 2, { .data = 0x0000001C }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000080 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

DecisionTreeNonLeafNode mb6ev_Branch18RevComTreeCSub1Sub1[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch18RevComTreeCSub1[] = {
    { 4, { .data = 0x00000000 }, { .node_data = mb6ev_Branch18RevComTreeCSub1Sub1 } },
    { 3, { .data = 0x00000008 }, { .data = 0x1A119E32 } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch18RevComTreeC[] = {
    { 2, { .data = 0x00000060 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000004 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000018 }, { .node_data = mb6ev_Branch18RevComTreeCSub1 } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch18RevComTree[] = { mb6ev_Branch18RevComTreeA, mb6ev_Branch18RevComTreeB, mb6ev_Branch18RevComTreeC };

DecisionTreeNonLeafNode mb6ev_Branch19RevComTreeA[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch19RevComTreeB[] = {
    { 2, { .data = 0x00000002 }, { .data = 0x1B54233C } },
    { 2, { .data = 0x00000018 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B54233C } }
};

DecisionTreeNonLeafNode mb6ev_Branch19RevComTreeC[] = {
    { 2, { .data = 0x00000018 }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000004 }, { .data = 0x1B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x164C9932 } }
};

DecisionTreeNonLeafNode *mb6ev_Branch19RevComTree[] = { mb6ev_Branch19RevComTreeA, mb6ev_Branch19RevComTreeB, mb6ev_Branch19RevComTreeC };

event_list_entry mb6ev_BranchMerge1Event[] = {
    { 8, 1, MB6Ev_BranchMerge1 },
    { 0, 0, NULL }
};

DecisionTreeNonLeafNode mb6ev_RouletteComTreeSub[] = {
    { 4, { .data = 0x00000000 }, { .data = 0x0C97ED55 } },
    { 3, { .data = 0x00000008 }, { .data = 0x0C97ED55 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6ev_RouletteComTree[] = {
    { 2, { .data = 0x00000018 }, { .node_data = mb6ev_RouletteComTreeSub } },
    { 2, { .data = 0x00000060 }, { .data = 0x0C97ED55 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6ev_RouletteComTree2[] = {
    { 2, { .data = 0x00000080 }, { .data = 0x0C97ED55 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

s16 mb6ev_Branch1Masu[] = {
    153, 3, -1, 1, 3, -1, 1, 153,
    -1, 0
};

s32 mb6ev_Branch1Link[] = {
    0x150000, 2, 0, 0x2000C, 0x10002, 0, 0x2000C, 0x10015,
    0
};

event_list_entry mb6ev_Branch1Event[] = {
    { 1, 2, MB6Ev_Branch1 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch2Masu[] = {
    89, 92, -1, 91, 92, -1, 91, 89,
    -1, 0
};

s32 mb6ev_Branch2Link[] = {
    0x30004, 1, 0, 0x30002, 0x10001, 0, 0x30002, 0x10003,
    0x40000
};

event_list_entry mb6ev_Branch2Event[] = {
    { 1, 1, MB6Ev_Branch2 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch3Masu[] = {
    60, 59, -1, 2, 59, -1, 2, 60,
    -1, 0
};

s32 mb6ev_Branch3Link[] = {
    0xF0000, 13, 0, 0x40002, 0x1000D, 0, 0x40002, 0x1000F,
    0
};

event_list_entry mb6ev_Branch3Event[] = {
    { 1, 2, MB6Ev_Branch3 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch4Masu[] = {
    80, 63, -1, 62, 63, -1, 62, 80,
    -1, 0
};

s32 mb6ev_Branch4Link[] = {
    0x100000, 17, 0, 0xF0003, 0x10011, 0, 0xF0003, 0x10010,
    0
};

event_list_entry mb6ev_Branch4Event[] = {
    { 1, 2, MB6Ev_Branch4 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch5Masu[] = {
    52, 117, -1, 56, 117, -1, 56, 52,
    -1, 0
};

s32 mb6ev_Branch5Link[] = {
    0xE0000, 10, 0, 0xD0003, 0x1000A, 0, 0xD0003, 0x1000E,
    0
};

event_list_entry mb6ev_Branch5Event[] = {
    { 1, 2, MB6Ev_Branch5 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch6Masu[] = {
    27, 112, -1, 28, 112, -1, 28, 27,
    -1, 0
};

s32 mb6ev_Branch6Link[] = {
    0x60000, 9, 0, 0x50004, 0x10009, 0, 0x50004, 0x10006,
    0
};

event_list_entry mb6ev_Branch6Event[] = {
    { 1, 2, MB6Ev_Branch6 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch7Masu[] = {
    41, 134, -1, 51, 134, -1, 51, 41,
    -1, 0
};

s32 mb6ev_Branch7Link[] = {
    0xB0000, 12, 0, 0xB0013, 0x1000C, 0, 0xB0013, 0x1000B,
    0
};

event_list_entry mb6ev_Branch7Event[] = {
    { 1, 2, MB6Ev_Branch7 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch8Masu[] = {
    11, 150, -1, 13, 150, -1, 13, 11,
    -1, 0
};

s32 mb6ev_Branch8Link[] = {
    0x70000, 8, 0, 0x6000D, 0x10008, 0, 0x6000D, 0x10007,
    0
};

event_list_entry mb6ev_Branch8Event[] = {
    { 1, 2, MB6Ev_Branch8 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch9Masu[] = {
    124, 125, -1, 124, 125, -1, 124, 125,
    -1, 0
};

s32 mb6ev_Branch9Link[] = {
    0x140000, 19, 0, 0x140000, 19, 0, 0x140000, 19,
    0
};

event_list_entry mb6ev_Branch9Event[] = {
    { 1, 1, MB6Ev_Branch9 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch10Masu[] = {
    124, 125, -1, 124, 125, -1, 124, 125,
    -1, 0
};

s32 mb6ev_Branch10Link[] = {
    0x140000, 19, 0, 0x140000, 19, 0, 0x140000, 19,
    0
};

event_list_entry mb6ev_Branch10Event[] = {
    { 1, 1, MB6Ev_Branch10 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch11Masu[] = {
    46, 117, -1, 45, 117, -1, 45, 46,
    -1, 0
};

s32 mb6ev_Branch11Link[] = {
    0xB0005, 10, 0, 0xB0003, 0x1000A, 0, 0xB0003, 0x1000B,
    0x50000
};

event_list_entry mb6ev_Branch11Event[] = {
    { 1, 2, MB6Ev_Branch11 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch12Masu[] = {
    32, 112, -1, 50, 112, -1, 50, 32,
    -1, 0
};

s32 mb6ev_Branch12Link[] = {
    0xB000C, 9, 0, 0xB000A, 0x10009, 0, 0xB000A, 0x1000B,
    0xC0000
};

event_list_entry mb6ev_Branch12Event[] = {
    { 1, 2, MB6Ev_Branch12 },
    { 0, 0, NULL }
};

s16 mb6ev_Branch13RevMasu[] = {
    66, 10, -1, 44, 10, -1, 44, 66,
    -1, 0
};

s32 mb6ev_Branch13RevLink[] = {
    0x20009, 2, 0x70001, 0x1000F, 0x10002, 0x70001, 0x1000F, 0x10002,
    0x90000
};

event_list_entry mb6ev_Branch13RevEvent[] = {
    { 1, 1, MB6Ev_Branch13Rev },
    { 0, 0, NULL }
};

s16 mb6ev_Branch14RevMasu[] = {
    8, 6, -1, 11, 6, -1, 11, 8,
    -1, 0
};

s32 mb6ev_Branch14RevLink[] = {
    0x20005, 2, 0x30001, 0x70000, 0x10002, 0x30001, 0x70000, 0x10002,
    0x50000
};

event_list_entry mb6ev_Branch14RevEvent[] = {
    { 1, 1, MB6Ev_Branch14Rev },
    { 0, 0, NULL }
};

s16 mb6ev_Branch15RevMasu[] = {
    81, 70, -1, 72, 70, -1, 72, 81,
    -1, 0
};

s32 mb6ev_Branch15RevLink[] = {
    0x100009, 18, 0x70001, 0x100007, 0x10012, 0x70001, 0x100007, 0x10010,
    0x90000
};

event_list_entry mb6ev_Branch15RevEvent[] = {
    { 1, 1, MB6Ev_Branch15Rev },
    { 0, 0, NULL }
};

s16 mb6ev_Branch16RevMasu[] = {
    83, 81, -1, 85, 81, -1, 85, 83,
    -1, 0
};

s32 mb6ev_Branch16RevLink[] = {
    0x30009, 16, 0x90001, 0x30007, 0x10010, 0x90001, 0x30007, 0x10003,
    0x90000
};

event_list_entry mb6ev_Branch16RevEvent[] = {
    { 1, 1, MB6Ev_Branch16Rev },
    { 0, 0, NULL }
};

s16 mb6ev_Branch17RevMasu[] = {
    97, 95, -1, 97, 95, -1, 97, 95,
    -1, 0
};

s32 mb6ev_Branch17RevLink[] = {
    0x10008, 1, 0x60001, 0x10008, 1, 0x60001, 0x10008, 1,
    0x60001
};

s16 mb6ev_Branch18RevMasu[] = {
    110, 111, -1, 109, 111, -1, 109, 110,
    -1, 0
};

s32 mb6ev_Branch18RevLink[] = {
    0x40000, 3, 0, 0x50000, 3, 0, 0x50000, 4,
    0
};

event_list_entry mb6ev_Branch18RevEvent[] = {
    { 1, 1, MB6Ev_Branch18Rev },
    { 0, 0, NULL }
};

s16 mb6ev_Branch19RevMasu[] = {
    20, 130, -1, 23, 130, -1, 23, 20,
    -1, 0
};

s32 mb6ev_Branch19RevLink[] = {
    0x60006, 8, 0x20001, 0x60004, 0x10008, 0x20001, 0x60004, 0x10006,
    0x60000
};

event_list_entry mb6ev_Branch19RevEvent[] = {
    { 1, 1, MB6Ev_Branch19Rev },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge2Event[] = {
    { 1, 1, MB6Ev_BranchMerge2 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge3Event[] = {
    { 1, 1, MB6Ev_BranchMerge3 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge4Event[] = {
    { 1, 1, MB6Ev_BranchMerge4 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge5Event[] = {
    { 1, 1, MB6Ev_BranchMerge5 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge6Event[] = {
    { 1, 1, MB6Ev_BranchMerge6 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge7Event[] = {
    { 1, 1, MB6Ev_BranchMerge7 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge8Event[] = {
    { 1, 1, MB6Ev_BranchMerge8 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge9Event[] = {
    { 1, 1, MB6Ev_BranchMerge9 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge10Event[] = {
    { 1, 1, MB6Ev_BranchMerge10 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge11Event[] = {
    { 1, 1, MB6Ev_BranchMerge11 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge12Event[] = {
    { 1, 1, MB6Ev_BranchMerge12 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge13Event[] = {
    { 1, 1, MB6Ev_BranchMerge13 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge14Event[] = {
    { 1, 1, MB6Ev_BranchMerge14 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge15Event[] = {
    { 1, 1, MB6Ev_BranchMerge15 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge16Event[] = {
    { 1, 1, MB6Ev_BranchMerge16 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge17Event[] = {
    { 1, 1, MB6Ev_BranchMerge17 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge18Event[] = {
    { 1, 1, MB6Ev_BranchMerge18 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge19Event[] = {
    { 1, 1, MB6Ev_BranchMerge19 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_PitfallEvent1[] = {
    { 1, 1, MB6Ev_Pitfall },
    { 0, 0, NULL }
};

event_list_entry mb6ev_PitfallEvent2[] = {
    { 1, 1, MB6Ev_Pitfall },
    { 0, 0, NULL }
};

event_list_entry mb6ev_BranchMerge20Event[] = {
    { 1, 1, MB6Ev_BranchMerge20 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_KeyManMasuEvent[] = {
    { 1, 2, MB6Ev_KeyManMasu },
    { 0, 0, NULL }
};

event_list_entry mb6ev_StarMasuEvent[] = {
    { 1, 1, MB6Ev_StarMasu },
    { 0, 0, NULL }
};

DecisionTreeNonLeafNode mb6_KoopaKardComTree[] = {
    { 4, { .data = 0x00F50014 }, { .data = 0x0B541E1E } },
    { 0, { .data = 0x00000000 }, { .data = 0x1B541E1E } }
};

u32 mb6_BankMotTbl[] = { 1, 0xA009D };

event_list_entry mb6ev_BankMasuEvent[] = {
    { 1, 1, MB6Ev_BankMasu },
    { 0, 0, NULL }
};

/* Item shop selection tables, indexed by shop and difficulty/rank. */
u8 mb6_ShopListNoTbl[2][3][4] = {
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 2, 3, 4, 4 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 2, 3, 4, 4 } }
};

s8 mb6ev_ShopItemList[][5][7] = {
    { { 0, 1, 4, 5, 10, 14, 19 }, { 0, 1, 4, 5, 10, 12, 19 }, { 0, 1, 4, 5, 10, 19, -1 }, { 0, 1, 4, 8, 10, 12, 19 }, { 0, 1, 8, 10, 12, 14, 19 } },
    { { 1, 2, 3, 6, 13, 11, 19 }, { 1, 2, 3, 6, 9, 13, 19 }, { 1, 2, 3, 7, 13, 19, -1 }, { 1, 3, 6, 7, 9, 13, 19 }, { 1, 3, 6, 7, 9, 11, 19 } }
};

u8 mb6_ShopRandomListNoTbl[2][3][4] = {
    { { 0, 0, 1, 1 }, { 1, 2, 2, 3 }, { 2, 3, 3, 4 } },
    { { 0, 0, 1, 1 }, { 1, 2, 2, 3 }, { 2, 3, 3, 4 } }
};

s8 mb6_ShopRandomPctTbl[2][5][10] = {
    { { 25, 55, 65, 76, 81, 86, 91, 96, 98, 100 }, { 30, 50, 60, 70, 75, 85, 90, 95, 97, 100 }, { 25, 45, 52, 62, 67, 82, 88, 95, 97, 100 }, { 20, 35, 40, 45, 55, 75, 85, 95, 97, 100 }, { 15, 25, 30, 40, 45, 70, 80, 92, 95, 100 } },
    { { 33, 53, 68, 73, 78, 83, 93, 98, 100, 0 }, { 25, 40, 55, 63, 73, 81, 91, 98, 100, 0 }, { 20, 38, 58, 68, 75, 82, 90, 98, 100, 0 }, { 15, 35, 55, 65, 72, 79, 85, 97, 100, 0 }, { 15, 25, 45, 55, 65, 75, 80, 95, 100, 0 } }
};

u8 mb6_ShopRandomItemTbl[2][10] = {
    { 0, 1, 4, 5, 8, 10, 12, 14, 15, 16 },
    { 1, 2, 3, 6, 7, 9, 13, 11, 17, 1 }
};

s32 mb6_ShopListMes[5][2] = {
    { 0x3B05, 0x3D05 },
    { 0x3B06, 0x3D06 },
    { 0x3B07, 0x3D07 },
    { 0x3B08, 0x3D08 },
    { 0x3B09, 0x3D09 }
};

s32 mb6_ShopEnterMes[2] = { 0x3B00, 0x3D00 };

s32 mb6_ShopNoCoinMes[2] = { 0x3B01, 0x3D01 };

s32 mb6_ShopBagFullMes[2] = { 0x3B02, 0x3D02 };

s32 mb6_ShopLastTurnMes[2] = { 0x3B03, 0x3D03 };

s32 mb6_ShopLeaveMes[2] = { 0x3B04, 0x3D04 };

u32 mb6_ShopMotTbl1[] = { 1, 0xA0017 };

u32 mb6_ShopMotTbl2[] = { 1, 0xA00F0 };

s32 mb6ev_ShopSide = 0;

event_list_entry mb6ev_ShopMasuEvent[] = {
    { 1, 1, MB6Ev_ShopMasu },
    { 0, 0, NULL }
};

Vec2f mb6ev_TeresaSprPos[] = {
    { 76.0f, 52.0f },
    { 244.0f, 52.0f },
    { 76.0f, 192.0f },
    { 244.0f, 192.0f }
};

Vec2f mb6ev_TeresaSprDir[] = {
    { -1.0f, -1.0f },
    { 1.0f, -1.0f },
    { -1.0f, 1.0f },
    { 1.0f, 1.0f }
};

u8 mb6ev_TeresaCoinByTurn[][3] = {
    { 1, 5, 15 },
    { 6, 15, 25 },
    { 16, 25, 27 },
    { 26, 35, 30 },
    { 36, 45, 32 },
    { 46, 50, 35 }
};

u8 mb6ev_TeresaCoinCutByPress[][3] = {
    { 0, 0, 0 },
    { 1, 10, 1 },
    { 11, 11, 4 },
    { 12, 14, 2 },
    { 15, 15, 4 },
    { 16, 23, 3 },
    { 24, 33, 4 },
    { 34, 37, 5 },
    { 38, 39, 2 },
    { 40, 49, 6 },
    { 50, 54, 5 },
    { 55, 63, 7 },
    { 64, 64, 8 },
    { 65, 255, 9 }
};

u8 mb6_TeresaResultTbl[] = { 9, 7, 4, 1, 0, 0, 0, 0 };

s32 mb6_TeresaComRankPct[] = { 50, 80, 100 };

s32 mb6_TeresaMirrorF[] = { 1, 0, 1, 0, 0, 1, 0 };

event_list_entry mb6ev_TeresaEvent[] = {
    { 1, 1, MB6Ev_Teresa },
    { 0, 0, NULL }
};

event_list_entry mb6ev_GateClose0Event[] = {
    { 1, 1, MB6_GateClose0 },
    { 0, 0, NULL }
};

event_list_entry mb6ev_GateClose1Event[] = {
    { 1, 1, MB6_GateClose1 },
    { 0, 0, NULL }
};

event_table_entry mb6_CommonEventTbl[] = {
    { 22, mb6ev_StarMasuEvent },
    { 9, mb6ev_StarMasuEvent },
    { 19, mb6ev_StarMasuEvent },
    { 39, mb6ev_StarMasuEvent },
    { 47, mb6ev_StarMasuEvent },
    { 78, mb6ev_StarMasuEvent },
    { 69, mb6ev_StarMasuEvent },
    { 85, mb6ev_StarMasuEvent },
    { 89, mb6ev_BankMasuEvent },
    { 34, mb6ev_BankMasuEvent },
    { 108, mb6ev_ShopMasuEvent },
    { 121, mb6ev_ShopMasuEvent },
    { 136, mb6ev_GateClose0Event },
    { 141, mb6ev_GateClose1Event },
    { -1, NULL }
};

event_table_entry mb6_TeresaEventTbl[] = {
    { 127, mb6ev_TeresaEvent },
    { -1, NULL }
};

Vec2f mb6ev_ItemUsePos[] = {
    { 164.0f, 76.0f },
    { 140.0f, 76.0f },
    { 164.0f, 76.0f },
    { 140.0f, 76.0f }
};

Vec2f mb6ev_ItemStartPos[] = {
    { 132.0f, 62.0f },
    { 220.0f, 62.0f },
    { 132.0f, 180.0f },
    { 220.0f, 180.0f }
};

Vec2f mb6ev_RobItemEndPos[] = {
    { 164.0f, 66.0f },
    { 164.0f, 66.0f },
    { 164.0f, 66.0f },
    { 164.0f, 66.0f }
};

Vec2f mb6ev_RobItemStartPos[] = {
    { 164.0f, 76.0f },
    { 164.0f, 76.0f },
    { 164.0f, 76.0f },
    { 164.0f, 76.0f }
};

DecisionTreeNonLeafNode mb6_ShopPhoneComTree[] = {
    { 13, { .data = 0x00000000 }, { .data = 0x0A142850 } },
    { 13, { .data = 0x00000001 }, { .data = 0x064C9932 } },
    { 13, { .data = 0x00000002 }, { .data = 0x03C78F1E } },
    { 13, { .data = 0x00000003 }, { .data = 0x08D1A346 } },
    { 13, { .data = 0x00000004 }, { .data = 0x078F1E3C } },
    { 13, { .data = 0x00000005 }, { .data = 0x064C9932 } },
    { 13, { .data = 0x00000006 }, { .data = 0x03C78F1E } },
    { 13, { .data = 0x00000007 }, { .data = 0x078F1E3C } },
    { 0, { .data = 0x00000000 }, { .data = 0x064C9932 } }
};

s32 mb6_PhoneEffectAngle[] = { 20, 60, 30, 50, 70 };

DecisionTreeNonLeafNode mb6ev_KeyDropComTree[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x0C993264 } }
};

Vec2f mb6ev_BooRepellentPuffOfs[] = {
    { -10.0f, 0.0f },
    { 10.0f, -5.0f },
    { 10.0f, 5.0f },
    { -5.0f, -5.0f },
    { 10.0f, 0.0f },
    { -5.0f, 5.0f }
};

s32 mb6ev_GameGuyTarget = -1;

u8 mb6_GambleMgTbl[] = { 67, 68, 69, 0 };

u8 mb6_GambleMgPct[] = { 20, 60, 100, 0 };

GameGuyReward mb6_GambleRewardTbl[] = {
    { 0, 50 },
    { 2, 80 },
    { 4, 90 },
    { 8, 94 },
    { 16, 97 },
    { 32, 99 },
    { 64, 100 }
};

RGB mb6ev_After5Color[] = {
    { 240, 222, 53 },
    { 247, 26, 66 }
};

event_list_entry mb6ev_TurnStatusEvent[] = {
    { 7, 1, MB6Ev_NKinokoTurnStart },
    { 7, 1, MB6Ev_RKinokoTurnStart },
    { 0, 0, NULL }
};

event_table_entry mb6_TurnStatusEventTbl[] = {
    { -5, mb6ev_TurnStatusEvent },
    { -1, NULL }
};

s16 mb6ev_BombMasu[] = {
    3, 4, 5, 6, 7, 8, 9, 10,
    55, 66, 77, 88, 1, 119, -1, 0
};

s16 mb6ev_RandomMasu[] = {
    32, 35, 36, 37, 38, 39, 40, 41,
    42, 43, 45, 46, 47, 48, 49, 50,
    51, -1
};

u8 mb6ev_RandomMasuTypeTbl[] = {
    1, 1, 2, 2, 6, 6, 12, 9,
    15, 5, 0, 0
};

event_list_entry mb6ev_RandomMasuSetEvent[] = {
    { 7, 1, MB6Ev_RandomMasuSet },
    { 0, 0, NULL }
};

event_list_entry mb6ev_RandomMasuPickEvent[] = {
    { 7, 1, MB6Ev_RandomMasuPick },
    { 0, 0, NULL }
};

event_list_entry mb6ev_WarpHoleEvent[] = {
    { 1, 1, MB6Ev_WarpHole },
    { 0, 0, NULL }
};

event_table_entry mb6_SpecialEventTbl[] = {
    { 107, mb6ev_BranchMerge1Event },
    { 119, mb6ev_Branch1Event },
    { 129, mb6ev_Branch2Event },
    { 145, mb6ev_Branch3Event },
    { 122, mb6ev_Branch4Event },
    { 116, mb6ev_Branch5Event },
    { 151, mb6ev_Branch6Event },
    { 114, mb6ev_Branch7Event },
    { 149, mb6ev_Branch8Event },
    { 123, mb6ev_Branch9Event },
    { 126, mb6ev_Branch10Event },
    { 115, mb6ev_Branch11Event },
    { 113, mb6ev_Branch12Event },
    { 55, mb6ev_Branch13RevEvent },
    { 7, mb6ev_Branch14RevEvent },
    { 71, mb6ev_Branch15RevEvent },
    { 82, mb6ev_Branch16RevEvent },
    { 153, mb6ev_Branch18RevEvent },
    { 21, mb6ev_Branch19RevEvent },
    { 92, mb6ev_BranchMerge2Event },
    { 44, mb6ev_BranchMerge3Event },
    { 3, mb6ev_BranchMerge4Event },
    { 111, mb6ev_BranchMerge5Event },
    { 110, mb6ev_BranchMerge6Event },
    { 109, mb6ev_BranchMerge7Event },
    { 27, mb6ev_BranchMerge8Event },
    { 11, mb6ev_BranchMerge9Event },
    { 112, mb6ev_BranchMerge10Event },
    { 117, mb6ev_BranchMerge11Event },
    { 41, mb6ev_BranchMerge12Event },
    { 59, mb6ev_BranchMerge13Event },
    { 52, mb6ev_BranchMerge14Event },
    { 60, mb6ev_BranchMerge15Event },
    { 80, mb6ev_BranchMerge16Event },
    { 81, mb6ev_BranchMerge17Event },
    { 63, mb6ev_BranchMerge18Event },
    { 70, mb6ev_BranchMerge19Event },
    { 124, mb6ev_PitfallEvent1 },
    { 125, mb6ev_PitfallEvent2 },
    { 0, mb6ev_BranchMerge20Event },
    { 131, mb6ev_KeyManMasuEvent },
    { 150, mb6ev_KeyManMasuEvent },
    { 137, mb6ev_KeyManMasuEvent },
    { 130, mb6ev_KeyManMasuEvent },
    { -2, mb6ev_RandomMasuSetEvent },
    { -3, mb6ev_RandomMasuPickEvent },
    { 132, mb6ev_WarpHoleEvent },
    { 118, mb6ev_WarpHoleEvent },
    { 134, mb6ev_WarpHoleEvent },
    { -1, NULL }
};

RectF mb6_OpScissorRect = { 0.0f, 0.0f, 320.0f, 240.0f };

/* CPU item-use and player-target decisions. */
DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub1[] = {
    { 12, { .data = 0x00000005 }, { .data = 0x00000000 } },
    { 10, { .data = 0x00120003 }, { .data = 0x0B54233C } },
    { 12, { .data = 0x00000014 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x0003050B }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000B0D14 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000D0004 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000E0003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100009 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 12, { .data = 0x00000019 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x00010001 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00030004 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000B050C }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub2[] = {
    { 12, { .data = 0x00000014 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x0001050F }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0006000E }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00070000 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub3[] = {
    { 12, { .data = 0x00000014 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00050005 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00060001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub4Sub1[] = {
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000D0004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub4[] = {
    { 12, { .data = 0x00000019 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x000B000B }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000B1114 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 4, { .data = 0x00000000 }, { .node_data = mb6_ComGoldKinokoTreeSub4Sub1 } },
    { 10, { .data = 0x00050005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub5Sub1[] = {
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000D0004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub5[] = {
    { 12, { .data = 0x00000014 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x000B0D14 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 4, { .data = 0x00000000 }, { .node_data = mb6_ComGoldKinokoTreeSub5Sub1 } },
    { 12, { .data = 0x00000019 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x000B070C }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00050005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub6[] = {
    { 12, { .data = 0x00000014 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x00010B0F }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub7[] = {
    { 12, { .data = 0x00000005 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000F0004 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00110001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTreeSub8[] = {
    { 12, { .data = 0x00000019 }, { .data = 0x01428A1E } },
    { 10, { .data = 0x00010B0F }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComGoldKinokoTree[] = {
    { 2, { .data = 0x00000001 }, { .node_data = mb6_ComGoldKinokoTreeSub1 } },
    { 2, { .data = 0x00000002 }, { .node_data = mb6_ComGoldKinokoTreeSub2 } },
    { 2, { .data = 0x00000004 }, { .node_data = mb6_ComGoldKinokoTreeSub3 } },
    { 2, { .data = 0x00000008 }, { .node_data = mb6_ComGoldKinokoTreeSub4 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6_ComGoldKinokoTreeSub5 } },
    { 2, { .data = 0x00000020 }, { .node_data = mb6_ComGoldKinokoTreeSub6 } },
    { 2, { .data = 0x00000040 }, { .node_data = mb6_ComGoldKinokoTreeSub7 } },
    { 2, { .data = 0x00000080 }, { .node_data = mb6_ComGoldKinokoTreeSub8 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComKSuitTree[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x0A141932 } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub1[] = {
    { 10, { .data = 0x0001050C }, { .data = 0x0001038A } },
    { 11, { .data = 0x0001050C }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub2[] = {
    { 10, { .data = 0x0002000D }, { .data = 0x0001038A } },
    { 11, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub3[] = {
    { 10, { .data = 0x00060006 }, { .data = 0x0001038A } },
    { 11, { .data = 0x00060006 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub4[] = {
    { 10, { .data = 0x000B0A10 }, { .data = 0x0001038A } },
    { 11, { .data = 0x000B0A10 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub5[] = {
    { 10, { .data = 0x000B0006 }, { .data = 0x0001038A } },
    { 11, { .data = 0x000B0006 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub6[] = {
    { 10, { .data = 0x00040003 }, { .data = 0x0001038A } },
    { 10, { .data = 0x000F0004 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00100001 }, { .data = 0x0001038A } },
    { 11, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000F0004 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00100001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub7[] = {
    { 10, { .data = 0x000F0004 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00110001 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00120005 }, { .data = 0x0001038A } },
    { 11, { .data = 0x000F0004 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00110001 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00120005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTreeSub8[] = {
    { 10, { .data = 0x00030006 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00010001 }, { .data = 0x0001038A } },
    { 11, { .data = 0x00030006 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00010001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A1E } }
};

DecisionTreeNonLeafNode mb6_ComWarpBlockTree[] = {
    { 2, { .data = 0x00000001 }, { .node_data = mb6_ComWarpBlockTreeSub1 } },
    { 2, { .data = 0x00000002 }, { .node_data = mb6_ComWarpBlockTreeSub2 } },
    { 2, { .data = 0x00000004 }, { .node_data = mb6_ComWarpBlockTreeSub3 } },
    { 2, { .data = 0x00000008 }, { .node_data = mb6_ComWarpBlockTreeSub4 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6_ComWarpBlockTreeSub5 } },
    { 2, { .data = 0x00000020 }, { .node_data = mb6_ComWarpBlockTreeSub6 } },
    { 2, { .data = 0x00000040 }, { .node_data = mb6_ComWarpBlockTreeSub7 } },
    { 2, { .data = 0x00000080 }, { .node_data = mb6_ComWarpBlockTreeSub8 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub1[] = {
    { 10, { .data = 0x0001050C }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub2[] = {
    { 10, { .data = 0x00020005 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub3[] = {
    { 10, { .data = 0x00060006 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub4[] = {
    { 10, { .data = 0x000B0A10 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub5[] = {
    { 10, { .data = 0x000B0006 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub6[] = {
    { 10, { .data = 0x00040003 }, { .data = 0x0001038A } },
    { 10, { .data = 0x000F0004 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00100001 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub7[] = {
    { 10, { .data = 0x00110001 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00120005 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMajinLampTreeSub8[] = {
    { 10, { .data = 0x00030006 }, { .data = 0x0001038A } },
    { 10, { .data = 0x00010001 }, { .data = 0x0001038A } },
    { 0, { .data = 0x00000000 }, { .data = 0x0C992D50 } }
};

DecisionTreeNonLeafNode mb6_ComMagicLampTree[] = {
    { 2, { .data = 0x00000001 }, { .node_data = mb6_ComMajinLampTreeSub1 } },
    { 2, { .data = 0x00000002 }, { .node_data = mb6_ComMajinLampTreeSub2 } },
    { 2, { .data = 0x00000004 }, { .node_data = mb6_ComMajinLampTreeSub3 } },
    { 2, { .data = 0x00000008 }, { .node_data = mb6_ComMajinLampTreeSub4 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6_ComMajinLampTreeSub5 } },
    { 2, { .data = 0x00000020 }, { .node_data = mb6_ComMajinLampTreeSub6 } },
    { 2, { .data = 0x00000040 }, { .node_data = mb6_ComMajinLampTreeSub7 } },
    { 2, { .data = 0x00000080 }, { .node_data = mb6_ComMajinLampTreeSub8 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub1[] = {
    { 11, { .data = 0x00010509 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x0003080B }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000B1114 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000E0003 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub2[] = {
    { 11, { .data = 0x0002000D }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub3[] = {
    { 11, { .data = 0x00060005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub4[] = {
    { 11, { .data = 0x000B0D0F }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub5[] = {
    { 11, { .data = 0x000B0005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub6[] = {
    { 11, { .data = 0x000F0004 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00100000 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub7[] = {
    { 11, { .data = 0x00110001 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00120004 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTreeSub8[] = {
    { 11, { .data = 0x00010001 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00030005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTree[] = {
    { 10, { .data = 0x00010001 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00030002 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000B090C }, { .data = 0x0B54233C } },
    { 2, { .data = 0x00000001 }, { .node_data = mb6_ComNKinokoTreeSub1 } },
    { 2, { .data = 0x00000002 }, { .node_data = mb6_ComNKinokoTreeSub2 } },
    { 2, { .data = 0x00000004 }, { .node_data = mb6_ComNKinokoTreeSub3 } },
    { 2, { .data = 0x00000008 }, { .node_data = mb6_ComNKinokoTreeSub4 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6_ComNKinokoTreeSub5 } },
    { 2, { .data = 0x00000020 }, { .node_data = mb6_ComNKinokoTreeSub6 } },
    { 2, { .data = 0x00000040 }, { .node_data = mb6_ComNKinokoTreeSub7 } },
    { 2, { .data = 0x00000080 }, { .node_data = mb6_ComNKinokoTreeSub8 } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoSelfTree[] = {
    { 15, { .data = 0x00010001 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00030002 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000B090C }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree1[] = {
    { 15, { .data = 0x00010509 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x0003080B }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000B1114 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000E0003 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree2[] = {
    { 15, { .data = 0x0002000D }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree3[] = {
    { 15, { .data = 0x00060005 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree4[] = {
    { 15, { .data = 0x000B0D0F }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree5[] = {
    { 15, { .data = 0x000B0005 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree6[] = {
    { 15, { .data = 0x000F0004 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100000 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree7[] = {
    { 15, { .data = 0x00110001 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120004 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComNKinokoTargetTree8[] = {
    { 15, { .data = 0x00010001 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00030005 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode *mb6_ComNKinokoTargetTrees[] = { mb6_ComNKinokoTargetTree1, mb6_ComNKinokoTargetTree2, mb6_ComNKinokoTargetTree3, mb6_ComNKinokoTargetTree4, mb6_ComNKinokoTargetTree5, mb6_ComNKinokoTargetTree6, mb6_ComNKinokoTargetTree7, mb6_ComNKinokoTargetTree8 };

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub1[] = {
    { 10, { .data = 0x00010D0F }, { .data = 0x0B54233C } },
    { 10, { .data = 0x0002090D }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub2[] = {
    { 10, { .data = 0x0002060A }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00020005 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub3[] = {
    { 10, { .data = 0x0006070C }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00060006 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub4[] = {
    { 10, { .data = 0x00030003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00060004 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000B1114 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000B0003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000B0A10 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub5[] = {
    { 10, { .data = 0x000B070D }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000E0003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000F0003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000B0006 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub6[] = {
    { 10, { .data = 0x00030003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00050005 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x000D0004 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100208 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00110001 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000F0004 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00100001 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub7[] = {
    { 10, { .data = 0x0003080A }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100809 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120607 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x000F0004 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00110001 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00120002 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTreeSub8[] = {
    { 10, { .data = 0x0003070A }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00040003 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00050005 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00100909 }, { .data = 0x0B54233C } },
    { 10, { .data = 0x00120407 }, { .data = 0x0B54233C } },
    { 11, { .data = 0x00030006 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTree[] = {
    { 2, { .data = 0x00000001 }, { .node_data = mb6_ComRKinokoTreeSub1 } },
    { 2, { .data = 0x00000002 }, { .node_data = mb6_ComRKinokoTreeSub2 } },
    { 2, { .data = 0x00000004 }, { .node_data = mb6_ComRKinokoTreeSub3 } },
    { 2, { .data = 0x00000008 }, { .node_data = mb6_ComRKinokoTreeSub4 } },
    { 2, { .data = 0x00000010 }, { .node_data = mb6_ComRKinokoTreeSub5 } },
    { 2, { .data = 0x00000020 }, { .node_data = mb6_ComRKinokoTreeSub6 } },
    { 2, { .data = 0x00000040 }, { .node_data = mb6_ComRKinokoTreeSub7 } },
    { 2, { .data = 0x00000080 }, { .node_data = mb6_ComRKinokoTreeSub8 } },
    { 0, { .data = 0x00000000 }, { .data = 0x01428A14 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree1[] = {
    { 15, { .data = 0x00010D0F }, { .data = 0x0C993264 } },
    { 15, { .data = 0x0002090D }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree2[] = {
    { 15, { .data = 0x0002060A }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree3[] = {
    { 15, { .data = 0x0006070C }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree4[] = {
    { 15, { .data = 0x00030003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00040003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00060004 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000B1114 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000B0003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree5[] = {
    { 15, { .data = 0x000B070D }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000E0003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000F0003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree6[] = {
    { 15, { .data = 0x00030003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00050005 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x000D0004 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100208 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00110001 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree7[] = {
    { 15, { .data = 0x0003080A }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100809 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120607 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoSelfTree8[] = {
    { 15, { .data = 0x0003070A }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00040003 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00050005 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100909 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120407 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree1[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree2[] = {
    { 15, { .data = 0x00020005 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree3[] = {
    { 15, { .data = 0x00060006 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree4[] = {
    { 15, { .data = 0x000B0A10 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree5[] = {
    { 15, { .data = 0x000B0006 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree6[] = {
    { 15, { .data = 0x000F0004 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00100001 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree7[] = {
    { 15, { .data = 0x000F0004 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00110001 }, { .data = 0x0C993264 } },
    { 15, { .data = 0x00120002 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComRKinokoTargetTree8[] = {
    { 15, { .data = 0x00030006 }, { .data = 0x0C993264 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode *mb6_ComRKinokoSelfTrees[] = { mb6_ComRKinokoSelfTree1, mb6_ComRKinokoSelfTree2, mb6_ComRKinokoSelfTree3, mb6_ComRKinokoSelfTree4, mb6_ComRKinokoSelfTree5, mb6_ComRKinokoSelfTree6, mb6_ComRKinokoSelfTree7, mb6_ComRKinokoSelfTree8 };

DecisionTreeNonLeafNode *mb6_ComRKinokoTargetTrees[] = { mb6_ComRKinokoTargetTree1, mb6_ComRKinokoTargetTree2, mb6_ComRKinokoTargetTree3, mb6_ComRKinokoTargetTree4, mb6_ComRKinokoTargetTree5, mb6_ComRKinokoTargetTree6, mb6_ComRKinokoTargetTree7, mb6_ComRKinokoTargetTree8 };

DecisionTreeNonLeafNode mb6_ComLuckyLampTree[] = {
    { 0, { .data = 0x00000000 }, { .node_data = mb6_ComWarpBlockTree } }
};

DecisionTreeNonLeafNode mb6_ComShopKeyTree1[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComShopKeyTree2[] = {
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComShopSkipTree1[] = {
    { 2, { .data = 0x00000058 }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComShopSkipTree2[] = {
    { 2, { .data = 0x0000009F }, { .data = 0x0B54233C } },
    { 0, { .data = 0x00000000 }, { .data = 0x00000000 } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree1Sub1Sub1[] = {
    { 1, { .data = 0x00000028 }, { .data = 0x0C96A846 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00028A1E } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree1Sub1[] = {
    { 9, { .data = 0x00000002 }, { .node_data = mb6_ComShopEnterTree1Sub1Sub1 } },
    { 1, { .data = 0x00000032 }, { .data = 0x0C96A846 } },
    { 1, { .data = 0x00000028 }, { .data = 0x0A11A0BC } },
    { 1, { .data = 0x0000001E }, { .data = 0x064C9932 } },
    { 0, { .data = 0x00000000 }, { .data = 0x02879432 } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree1[] = {
    { 2, { .data = 0x00000001 }, { .node_data = mb6_ComShopEnterTree1Sub1 } },
    { 1, { .data = 0x00000019 }, { .data = 0x0C96A846 } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree2Sub2Sub1[] = {
    { 1, { .data = 0x00000019 }, { .data = 0x0C96A846 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00028A1E } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree2Sub2[] = {
    { 9, { .data = 0x00000007 }, { .node_data = mb6_ComShopEnterTree2Sub2Sub1 } },
    { 1, { .data = 0x00000032 }, { .data = 0x0C96A846 } },
    { 1, { .data = 0x00000028 }, { .data = 0x0A11A0BC } },
    { 1, { .data = 0x0000001E }, { .data = 0x064C9932 } },
    { 0, { .data = 0x00000000 }, { .data = 0x02879432 } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree2Sub1Sub1[] = {
    { 1, { .data = 0x00000028 }, { .data = 0x0C96A846 } },
    { 0, { .data = 0x00000000 }, { .data = 0x00028A1E } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree2Sub1[] = {
    { 9, { .data = 0x00000004 }, { .node_data = mb6_ComShopEnterTree2Sub1Sub1 } },
    { 1, { .data = 0x00000032 }, { .data = 0x0C96A846 } },
    { 1, { .data = 0x00000028 }, { .data = 0x0A11A0BC } },
    { 1, { .data = 0x0000001E }, { .data = 0x064C9932 } },
    { 0, { .data = 0x00000000 }, { .data = 0x02879432 } }
};

DecisionTreeNonLeafNode mb6_ComShopEnterTree2[] = {
    { 2, { .data = 0x00000020 }, { .node_data = mb6_ComShopEnterTree2Sub1 } },
    { 2, { .data = 0x00000040 }, { .node_data = mb6_ComShopEnterTree2Sub2 } },
    { 1, { .data = 0x00000019 }, { .data = 0x0C96A846 } },
    { 0, { .data = 0x00000000 }, { .data = 0x0B54233C } }
};

s32 mb6_ComShopLeaveF = 0;

/* Item priorities and weights for each star position. */
u8 mb6_ComShopItemList1[] = {
    14, 10, 0, 3, 2, 4, 19, 11,
    5, 6, 12, 13, 9, 7, 8, 1
};

u8 mb6_ComShopItemList2[] = {
    14, 1, 11, 10, 19, 12, 0, 6,
    9, 3, 13, 4, 8, 7, 2, 5
};

u8 mb6_ComShopItemList3[] = {
    14, 11, 6, 9, 12, 7, 3, 13,
    2, 4, 10, 19, 0, 8, 5, 1
};

u8 mb6_ComShopItemList4[] = {
    14, 5, 9, 10, 11, 7, 19, 12,
    0, 6, 3, 13, 4, 8, 2, 1
};

u8 mb6_ComShopItemList5[] = {
    14, 8, 13, 11, 10, 19, 6, 7,
    12, 0, 9, 3, 4, 2, 5, 1
};

u8 mb6_ComShopItemList6[] = {
    14, 3, 11, 10, 19, 12, 0, 6,
    9, 13, 4, 8, 7, 2, 5, 1
};

u8 mb6_ComShopItemList7[] = {
    14, 2, 9, 3, 6, 7, 8, 5,
    4, 19, 11, 13, 10, 12, 0, 1
};

u8 mb6_ComShopItemList8[] = {
    14, 4, 19, 9, 11, 10, 3, 12,
    7, 0, 1, 6, 13, 8, 2, 5
};

u8 *mb6_ComShopItemPrio[] = { mb6_ComShopItemList1, mb6_ComShopItemList2, mb6_ComShopItemList3, mb6_ComShopItemList4, mb6_ComShopItemList5, mb6_ComShopItemList6, mb6_ComShopItemList7, mb6_ComShopItemList8 };

s8 mb6_ComShopItemPctList1[] = {
    90, 70, 60, 30, 20, 20, 20, 20,
    10, 10, 10, 10, 10, 10, 10, 10
};

s8 mb6_ComShopItemPctList2[] = {
    80, 50, 20, 20, 20, 10, 20, 10,
    10, 10, 20, 10, 10, 10, 10, 0
};

s8 mb6_ComShopItemPctList3[] = {
    80, 30, 50, 30, 30, 20, 20, 20,
    20, 20, 30, 20, 30, 10, 10, 10
};

s8 mb6_ComShopItemPctList4[] = {
    90, 50, 20, 30, 20, 10, 20, 10,
    30, 10, 10, 10, 10, 10, 10, 10
};

s8 mb6_ComShopItemPctList5[] = {
    90, 50, 30, 30, 30, 20, 20, 20,
    10, 30, 10, 10, 10, 10, 10, 10
};

s8 mb6_ComShopItemPctList6[] = {
    90, 50, 30, 60, 20, 20, 30, 20,
    10, 10, 10, 10, 10, 10, 10, 10
};

s8 mb6_ComShopItemPctList7[] = {
    70, 40, 40, 40, 30, 20, 30, 30,
    20, 40, 40, 30, 40, 10, 40, 10
};

s8 mb6_ComShopItemPctList8[] = {
    80, 50, 60, 20, 20, 30, 20, 30,
    10, 30, 20, 10, 10, 10, 10, 10
};

s8 *mb6_ComShopItemOdds[] = { mb6_ComShopItemPctList1, mb6_ComShopItemPctList2, mb6_ComShopItemPctList3, mb6_ComShopItemPctList4, mb6_ComShopItemPctList5, mb6_ComShopItemPctList6, mb6_ComShopItemPctList7, mb6_ComShopItemPctList8 };

DecisionTreeNonLeafNode *mb6_ComShopKeyTree[] = { mb6_ComShopKeyTree1, mb6_ComShopKeyTree2 };

DecisionTreeNonLeafNode *mb6_ComShopExtraTree[] = { mb6_ComShopSkipTree1, mb6_ComShopSkipTree2 };

DecisionTreeNonLeafNode *mb6_ComShopEnterTree[] = { mb6_ComShopEnterTree1, mb6_ComShopEnterTree2, NULL };

/* Runtime board state. */
static Object *mb6_MillenniumStarModelBase;
static s32 mb6_UnusedWord1; /* Unused word between model state and the following array. */
static Object *mb6_MillenniumStarModel[8];
static Process *mb6_MillenniumStarEffProc[8];
static s32 mb6ev_MillenniumStarInProc;
static Object *mb6ev_MillenniumStarInModel;
static Unk3 *mb6_BranchStickHelp;
static Unk3 *mb6_BranchBtnHelp;
static Unk3 *mb6_BranchMapScrollHelp;
static Unk3 *mb6_BranchMapOverheadHelp;
static Unk3 *mb6_BranchItemHelp;
static s32 mb6_ComTeresaType;
static s32 mb6_ComTeresaTarget;
static Object *mb6_TeresaModelBase;
static Object *mb6_TeresaModel[1];
static Object *mb6_BankCoinBaseMdl;
static Object *mb6_BankCoinMdl[10];
static Object *mb6_KeyGateModelBase;
static Object *mb6_KeyGateModel[2];
static Object *mb6_WarpHoleMdl[3];
static Object *mb6_BombMdl;
static Object *mb6_PathSwitchMdl[2];
static s32 mb6ev_RouletteStopIdx;
static s32 mb6ev_RouletteIdx;
static s32 mb6ev_ShopCurShop;
static s32 mb6ev_ShopCurList;
static u8 *mb6ev_ShopItemEnabled;
static Object *mb6ev_TeresaCoinModel;
static s32 mb6ev_PhoneSprId;
static s32 mb6ev_BooRepellentPlayer;
static s32 mb6ev_BooRepellentPuffSpr;
static Object *mb6ev_KoopaKardCoinModel;
static Object *mb6ev_KoopaKardModel;
static s32 mb6_ComBarterTarget;
static s32 mb6_ComPlunderTarget;
static Object *mb6ev_LuckyCharmModel;
static s32 mb6_UnusedWord2; /* Unused word between model state and the following array. */
static s32 mb6ev_After5GrpId[4];
static Object *mb6ev_After5Model;
static s32 mb6_UnusedWord3; /* Unused word between model state and the following array. */
static Object *mb6ev_StatusMarkModel[4];
static omObjData *mb6ev_StatusMarkObj[4];
static s32 mb6_ComRKinokoTarget;
static s32 mb6_ComNKinokoTarget;

/* Definitions stay beside their users to preserve the order of .rodata literals. */
extern const u8 mb6ev_ChoicePadBit[];
extern const ChanceTable mb6ev_RouletteComPctHit;
extern const ChanceTable mb6ev_RouletteComPct;
extern const ChanceTable mb6ev_RouletteLinkTbl;
extern const ChanceTable mb6ev_RouletteLinkIdxTbl;
extern const char mb6_BombAnimName[];
extern const ModelIdTable mb6ev_BombBlastMdlTbl;
extern const MessageTable mb6ev_BombMesTbl;
extern const MasuIdTable mb6ev_WarpHoleDestMasu;

void Hu3DModelFaceReverse(s16 arg0);
void MBDDebugComboKill(Object *arg0, Vec *arg1, s32 arg2);
void MB6Ev_RandomMasuPick(void);
void MB6_BombKill(void);

// Returns the space beside the current star.
s16 MB6Ev_StarGuideMasuGet(void) {
    return mb6ev_StarGuideMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// Shuffles the order of the eight star places.
void MB6Ev_StarShuffle(void) {
    s32 i;
    s32 idx1;
    s32 idx2;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 0x3C; i++) {
        idx1 = rand8() & 7;
        idx2 = rand8() & 7;

        if (idx1 != idx2) {
            if (idx1 < mb6ev_StarSwapMinIndex[idx2]) {
                continue;
            }
            if (idx2 < mb6ev_StarSwapMinIndex[idx1]) {
                continue;
            }
            {
                s32 swap = mb6ev_StarShuffleOrder[idx1];
                mb6ev_StarShuffleOrder[idx1] = mb6ev_StarShuffleOrder[idx2];
                mb6ev_StarShuffleOrder[idx2] = swap;
                swap = mb6ev_StarSwapMinIndex[idx1];
                mb6ev_StarSwapMinIndex[idx1] = mb6ev_StarSwapMinIndex[idx2];
                mb6ev_StarSwapMinIndex[idx2] = swap;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        loc->star_spawn_indices[i] = mb6ev_StarShuffleOrder[i];
    }
}

// Moves on to the next star place, reshuffling after the last one.
void MB6Ev_StarNextPos(void) {
    GW_SYSTEM *loc;
    s32 lastPlace;
    s32 firstPlace;

    loc = &GwSystem;
    loc->current_star_spawn++;
    if (loc->current_star_spawn >= 8) {
        lastPlace = loc->star_spawn_indices[7];
        loc->current_star_spawn = 0;
        GWBoardFlagSet(4);
        MB6Ev_StarShuffle();
        firstPlace = loc->star_spawn_indices[0];
        if ((lastPlace ^ firstPlace) == 0) {
            loc->star_spawn_indices[0] = loc->star_spawn_indices[7];
            loc->star_spawn_indices[7] = firstPlace;
        }
    }
}

// Sets the star space flags and space type for the current star.
void MB6Ev_StarMasuInit(void) {
    s32 i;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 8; i++) {
        GWBoardFlagSet(mb6ev_StarFlag[i]);
    }
    MBMasuTypeSet(mb6ev_StarMasu[loc->star_spawn_indices[loc->current_star_spawn]], 0xE);
    GWBoardFlagClear(mb6ev_StarFlag[loc->star_spawn_indices[loc->current_star_spawn]]);
}

// Returns 1 if `space` has the current star, otherwise 0.
s32 MB6Ev_StarCheck(s16 space) {
    s32 i;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 8; i++) {
        if (space == mb6ev_StarMasu[i]) {
            if (i == loc->star_spawn_indices[loc->current_star_spawn]) {
                loc->unk_0E = mb6ev_StarFlag[i];
                return 1;
            }
            break;
        }
    }
    return 0;
}

// Process that makes the Millennium Star appear at the space in its user data.
void MB6Ev_MillenniumStarIn(void) {
    SpaceData *space = HuPrcCurrentGet()->user_data;
    Object *model;
    s32 obj;
    f32 scale;
    f32 angle;
    s32 i;

    HuAudFXPlay(0x11B);
    mb6ev_MillenniumStarInModel = MBModelCreate(0x3A, NULL);
    model = mb6ev_MillenniumStarInModel;
    HuAuraCreateDefault(model->omObj1->model[0]);
    model->flags |= 4;
    MBModelCameraFace(model);
    HuVecCopy3F(&model->coords, &space->coords);
    model->velocity.x = 50.0f;
    obj = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(obj, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(obj, 30.0f);
    HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
    Hu3DModelCameraSet(obj, 1);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(obj, scale * 30.0f);
    HuPrcSleep(30);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    while (1) {
        HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (scale > 0.6f) {
            scale -= 0.04f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        if (model->velocity.x > 10.0f) {
            model->velocity.x -= 1.2f;
        }
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        if ((model->velocity.x <= 10.0f) & (scale <= 0.6f)) {
            if (angle == 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, 0.0f);
    HuParticleEmitterKill(obj);
    mb6ev_MillenniumStarInProc = 0;
    omDelPrcObj(NULL);
}

// Makes the guide (Tumble) hop and waits until it has landed.
void MB6Ev_StarGuideJumpWait(omObjData **guide) {
    omObjData *s0 = *guide;

    s0->scale.y = 4.0f;
    s0->scale.z = -0.6f;
    HuPrcSleep(3);
    while (s0->scale.z != 0.0f) {
        HuPrcVSleep();
    }
}

// The opening star tour: a guide shows the first star place.
void MB6Ev_StarMapView(void) {
    struct UnkMBGuideData *data;
    GW_SYSTEM *loc = &GwSystem;
    SpaceData *space;
    s32 idx;

    D_800A12D4_main = 0;
    data = MBGuideCreate(0, 0);
    HuAudSeqPlay(0x12);
    MBGuideFaceCreate(data->obj, 2, 0xF, mb6ev_StarGuideFaceTbl[0]);
    MBPlayerMapModelSet();
    MBModelDispOff(mb6_MillenniumStarModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    WipeCreateIn(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    MB6Ev_StarGuideJumpWait((omObjData **)data);
    HuWinMesSet(
        data->amount,
        (loc->current_star_spawn == 0 && GWBoardFlagCheck(4) == 0)
            ? (((loc->current_board_index == 2) ? 0x5E09 : 0) | 0x5E00)
            : (((loc->current_board_index == 2) ? 0x5E09 : 0) | 0x5E01),
        -1, -1);
    HuWinStyledOpen(data->amount, 1);
    HuAudFXPlay(0x2A7);
    MBWinAnyInputTextWait(data->amount);
    MBMotionShiftSet(data->obj, -1, 0, 6, 2);
    HuWinStyledClose(data->amount, 1);
    Hu3DMotionClear(data->obj->omObj1->model[0]);
    if (loc->current_board_index != 2 || (rand8() & 1)) {
        space = MBMasuGet(mb6ev_StarGuideMasu[loc->star_spawn_indices[loc->current_star_spawn]]);
    }
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    idx = MBRand(7.0f);
    MBGuideFaceSet(data->obj, mb6ev_StarGuideFaceTbl[idx]);
    MBMotionSet(data->obj, -1, 2);
    if (loc->current_board_index != 2) {
        Process *prc = omAddPrcObj(MB6Ev_MillenniumStarIn, 0x4800, 0, 0);
        mb6ev_MillenniumStarInProc = (s32)prc;
        prc->user_data = space;
        HuPrcSleep(30);
    } else {
        mb6ev_MillenniumStarInProc = 0;
    }
    HuWinMesSet(data->amount, mb6ev_StarGuideMesTbl[idx], -1, -1);
    HuWinStyledOpen(data->amount, 1);
    MBWinAnyInputTextWait(data->amount);
    MBMotionShiftSet(data->obj, -1, 0, 6, 2);
    HuWinStyledClose(data->amount, 1);
    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(30);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x11);
    D_800A12D4_main = 1;
    MBPlayerMapModelReset();
    HuAuraKill(mb6ev_MillenniumStarInModel->omObj1->model[0]);
    MBModelKill(mb6ev_MillenniumStarInModel);
    MBModelDispOn(mb6_MillenniumStarModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    MBGuideKill(data);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Process that flies the star to the player and adds it to their total.
void MB6Ev_StarGet(void) {
    Object *playerModel = HuPrcCurrentGet()->user_data;
    GW_PLAYER *player = MBPlayerGet(-1);
    Object *model;
    Vec camPos;
    f32 scale;
    f32 angle;
    s32 obj;
    s32 i;

    HuAudFXPlay(0x11B);
    model = MBModelCreate(0x1A, NULL);
    model->flags |= 4;
    MBModelCameraFace(model);
    if (MBMasuLinkMasuIdGet(MBPlayerGet(-1)->clink, MBPlayerGet(-1)->cidx) == 0x7F) {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 15.0f;
    } else {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z + 30.0f);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 35.0f;
    }

    obj = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(obj, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(obj, 15.0f);
    Hu3DModelCameraSet(obj, 1);
    HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(obj, scale * 15.0f);
    HuPrcSleep(20);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    HuVecCopyXYZ(&camPos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    MBPlayerPosMoveCreate(&model->coords, &camPos, &model->coords, 40);

    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuParticleEmitterKill(obj);
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerVibrate(-1, 5);
    if (mb6ev_StarStolenF != 0) {
        HuAudSeqVolFadeOut(0xE);
    } else {
        HuAudSeqPlay(0x6F);
    }

    GwPlayer[GwSystem.current_player_index].star += 1;
    if (GwPlayer[GwSystem.current_player_index].star >= 100) {
        GwPlayer[GwSystem.current_player_index].star = 99;
    }

    MBPlayerMotionSet(-1, 6, 0);
    CharFXPlayPlayer(0x262, GwSystem.current_player_index);
    if (mb6ev_StarStolenF != 0) {
        HuPrcSleep(16);
        HuSndMusPause(D_800CDBC8_main);
        HuAudSubSeqPlaySilent(0x6F);
        HuAudSubSeqVolFadeIn(0);
        HuPrcSleep(110);
        HuSndMusResume(D_800CDBC8_main, 0);
        HuAudSeqVolFadeIn(0xF);
    } else {
        HuPrcSleep(60);
    }
    omDelPrcObj(NULL);
}

// Runs MB3Ev_StarGet and waits for it. `source` is the object the star comes from.
void MB6Ev_StarGetStart(Object *source) {
    Process *prc;

    mbItemBtnF = 0;
    prc = omAddPrcObj(MB6Ev_StarGet, 0x4800, 0, 0);
    prc->user_data = source;
    HuPrcChildLink(HuPrcCurrentGet(), prc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// Lets the current player look around the map.
void MB6_MapScroll(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Map view used from item menus. It leaves the camera button flag alone.
void MB6_MapScrollCancel(void) {
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    mbItemBtnF = 1;
}

// Shows the button help shown while choosing a path.
void MB6_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb6_BranchStickHelp = MBHelpWinCreate(0, 0x92, 1);
    mb6_BranchBtnHelp = MBHelpWinCreate(1, 0xA0, 1);
    mb6_BranchItemHelp = MBHelpWinCreate(0xD, 0xAE, 1);
    mb6_BranchMapScrollHelp = MBHelpWinCreate(3, 0xBC, 1);
    mb6_BranchMapOverheadHelp = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// Removes the path choice help.
void MB6_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MBHelpWinKill(mb6_BranchStickHelp);
    MBHelpWinKill(mb6_BranchBtnHelp);
    MBHelpWinKill(mb6_BranchItemHelp);
    MBHelpWinKill(mb6_BranchMapScrollHelp);
    MBHelpWinKill(mb6_BranchMapOverheadHelp);
}

// Runs the shop item menu. A computer player's choice is entered for them.
s32 MB6_ComShopItemChoice(u8 *enabled) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb6ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = MB6_ComShopItemCalc();
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < 9; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Runs the shop's first menu, for people and computer players.
s32 MB6_ComShopEnterChoice(void) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb6ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = 1; // dead store; matches sMBKettouChoiceExec
                presses = MB6_ComShopEnterCalc();
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Computer player: decides whether to ask Boo for a star (1), coins (0) or nothing (2).
void MB6_ComTeresaTypeCalc(void) {
    s32 i;
    s32 current = GwSystem.current_player_index;

    for (i = 0; i < 4; i++) {
        if (i != current && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i != 4) {
        if (GwPlayer[current].coin >= 50) {
            if (MBRand(100.0f) < GwPlayer[current].coin + 10) {
                mb6_ComTeresaType = 1;
                if (GwPlayer[current].star < 99) {
                    return;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (i != current && GwPlayer[i].coin >= 5) {
            break;
        }
    }
    if (i != 4) {
        mb6_ComTeresaType = 0;
    } else {
        mb6_ComTeresaType = 2;
    }
}

// Computer player: picks whom Boo should steal from.
void MB6_ComTeresaTargetCalc(void) {
    s32 byRank[4];
    s32 i;
    s32 j;
    s32 cur = GwSystem.current_player_index;

    for (i = 0; i < 4; i++) {
        byRank[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        j = MBPlayerStealRankGet(i);
        while (1) {
            if (byRank[j] == -1) {
                break;
            }
            j++;
        }
        byRank[j] = i;
    }
    MB6_ComTeresaTypeCalc();
    if (mb6_ComTeresaType == 1) {
        for (i = 0; i < 4; i++) {
            if (byRank[i] != cur && GwPlayer[byRank[i]].star != 0) {
                mb6_ComTeresaTarget = byRank[i];
                break;
            }
        }
    } else if (mb6_ComTeresaType == 0) {
        for (i = 0; i < 4; i++) {
            if (byRank[i] != cur && GwPlayer[byRank[i]].coin >= 5) {
                mb6_ComTeresaTarget = byRank[i];
                break;
            }
        }
    }
    if (i == 4) {
        mb6_ComTeresaType = 2;
    }
}

// Runs one of Boo's menus. `menuType` selects the type menu (0) or the player menu (1).
s32 MB6_ComTeresaChoice(u8 *enabled, s32 menuType, s32 noCancel) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb6ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (menuType == 0) {
                    MB6_ComTeresaTargetCalc();
                    presses = mb6_ComTeresaType + 1;
                } else {
                    presses = mb6_ComTeresaTarget + 1;
                }
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    while (1) {
        i = HuWinChoiceWait(mbDlgWinId, i, noCancel);
        if (noCancel == 0) {
            if (i == -1) {
                return -1;
            }
        }
        if (enabled[i] != 0) {
            return i;
        }
    }
}

// Boo menu: coins or a star.
s32 MB6_ComTeresaTypeChoice(u8 *enabled) {
    return MB6_ComTeresaChoice(enabled, 0, 1);
}

// Boo menu: which player.
s32 MB6_ComTeresaPlayerChoice(u8 *enabled) {
    return MB6_ComTeresaChoice(enabled, 1, 0);
}

// Entry point 0: sets board index 5 and starts overlay 0x47.
void MB6_BoardInit(void) {
    GwSystem.current_board_index = 5;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x47, 0, 0x192);
}

// Entry point 1: resets the board's saved state for a new game.
void MB6_SaveInit(void) {
    omInitObjMan(0xA, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    GWBoardFlagSet(3);
    MB6Ev_StarShuffle();
    GwSystem.bank_coins = 0;
    GwSystem.slow_dice_flags = 0;
    GwSystem.forceShopHost = 0;
    GwSystem.wackyWatchUsedState = 0;
    GwSystem.boardData.halfWordBytes[0] = 0;
    GwSystem.boardData.halfWordBytes[1] = 5;
    GwSystem.boardData.halfWordBytes[2] = -1;
    MB6Ev_RandomMasuPick();
    omOvlReturnEx(1);
}

// Sets up lights, item event hooks, the star, gates, bomb, path switches and other objects.
void MB6_ObjectSetup(void) {
    Vec dir;
    SpaceData *space;
    s32 i;

    omInitObjMan(0xA0, 0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    MBObjectSetup(0x12, 0x23F, 0x14, 0);
    MBMasuBlockTblExtSet(mb6_MasuBlockTblExt);
    MBMasuBlockTblSet(mb6_MasuBlockTbl);
    space = MBMasuGet(0x6C);
    MBVecDirGet(&space->coords, &MBMasuGet(0x90)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    space = MBMasuGet(0x79);
    MBVecDirGet(&space->coords, &MBMasuGet(0x8C)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    MBItemHookSet(0, &MB6Ev_Teresa); // boo event
    MBItemHookSet(1, &MB6Ev_ItemMajinLamp); // magic lamp
    MBItemHookSet(9, &MB6Ev_ItemMajinLampStar);
    MBItemHookSet(2, &MB6Ev_ItemWarpBlock); // warp block
    MBItemHookSet(3, &MB6Ev_ItemRobBox); // plunder chest
    MBItemHookSet(4, &MB6Ev_KSuitStart); // activate bowser suit
    MBItemHookSet(5, &MB6Ev_KSuitEnd); // when landing on a space as bowser suit
    MBItemHookSet(6, &MB6Ev_ItemKinoko); // mushroom/golden mushroom/bowser suit
    MBItemHookSet(7, &MB6Ev_ItemShake); // dueling glove/boo bell (?)
    MBItemHookSet(8, &MB6Ev_ItemPhoneMove);
    MBItemHookSet(0xA, &MB6Ev_ItemNKinoko); // poison mushroom
    MBItemHookSet(0xB, &MB6Ev_ItemRKinoko); // reverse mushroom
    MBItemHookSet(0xE, &MB6Ev_ItemShopPhone);
    MBItemHookSet(0xF, &MB6Ev_ItemKoopaPhone);  // bowser phone
    MBItemHookSet(0x10, &MB6Ev_ItemStarYoke); // lucky lamp
    MBItemHookSet(0x11, &MB6Ev_ItemKeyManUse); // skeleton key throw away event
    MBItemHookSet(0x12, &MB6Ev_ItemNullUse); // boo repellant/koopa kard thrown away
    MBItemHookSet(0x13, &MB6Ev_ItemExchangeBox); // barter box
    MBItemHookSet(0x14, &MB6Ev_ItemGambleCoin); // game guy coin
    MBItemHookSet(0x15, &MB6Ev_ItemAfter5); // wacky watch
    MBItemHookSet(0xC, &MB6Ev_ItemKoopaNKinoko);
    MBItemHookSet(0xD, &MB6Ev_ItemKoopaRKinoko);
    MBComItemDecideHookSet(MB6_ComItemDecide);

    for (i = 0; i < ARRAY_COUNT(mb6ev_StarGuideMasu); i++) {
        MBMasuStarSet(i, mb6ev_StarGuideMasu[i]);
    }

    if (GWBoardFlagCheck(0xE) != 0) {
        GWBoardFlagClear(0xE);
        MB6Ev_StarNextPos();
    }

    MB6Ev_StarMasuInit();
    MB6_MillenniumStarCreateAll();
    MB6_TeresaGuideCreateAll();
    MB6_BankCoinCreateAll();
    MB6_GateCreateAll();
    MB6_BankMapIconCreate();
    MB6_ShopMapIconCreate();
    MB6_WarpExitCreate();
    MB6_WarpHoleCreateAll();
    MB6_BombCreate();
    MB6_PathSwitchCreate();
    MB6Ev_RandomMasuSet();
    MB6_KinokoIconInitAll();
    MBMasuTypeListCreate();
}

// Entry point 2: first time the board is loaded.
void MB6_Create(void) {
    HuAudSeqPlay(0x1D);
    D_800CE198_main = 0x1D;
    func_800F8D6C_shared_board(0x1D);
    Hu3DCamInit(2);
    MB6_ObjectSetup();
    MBMasuEventTblAdd(mb6_CommonEventTbl);
    MBMasuEventTblAdd(mb6_SpecialEventTbl);
    MBHatenaFuncSet(&MB6Ev_Hatena);
    MBMasuEventTblAdd(mb6_TeresaEventTbl);
    MBMasuEventTblAdd(mb6_TurnStatusEventTbl);
    MBStart(0);
}

// Entry point 3: the board is loaded again, such as after a minigame.
void MB6_BoardReload(void) {
    Hu3DCamInit(1);
    MB6_ObjectSetup();
    MBStart(1);
}

// Creates the Millennium Star model at star place `place` and its map icon.
void MB6_MillenniumStarCreate(s16 place) {
    Object *obj;

    if (mb6_MillenniumStarModel[place] != NULL) {
        return;
    }
    obj = MBModelCreate(0x3A, NULL);
    HuAuraCreateDefault(obj->omObj1->model[0]);
    if (mb6_MillenniumStarModelBase == NULL) {
        mb6_MillenniumStarModelBase = obj;
    }
    mb6_MillenniumStarModel[place] = obj;
    obj->flags |= 2;
    HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
    obj->velocity.x = 10.0f;
    mb6_MillenniumStarEffProc[place] = MBModelFloatCreate(obj, 6.0f, 2.0f);
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb6_MillenniumStarModelMasu[place])->coords);
    MBMapFullIconObjAdd(0xB, obj, mb6_MillenniumStarMapIconOfs[place][0], mb6_MillenniumStarMapIconOfs[place][1]);
}

// Stops the floating processes of the Millennium Stars and frees the bomb animation.
void MB6_MillenniumStarKill(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        Process *prc = mb6_MillenniumStarEffProc[i];

        if (prc != NULL) {
            omDelPrcObj(prc);
            mb6_MillenniumStarEffProc[i] = NULL;
        }
    }
    MB6_BombKill();
}

// Creates the Millennium Stars for star places not yet taken.
void MB6_MillenniumStarCreateAll(void) {
    s32 i;

    mb6_MillenniumStarModelBase = 0;
    for (i = 0; i < 8; i++) {
        mb6_MillenniumStarModel[i] = 0;
        mb6_MillenniumStarEffProc[i] = NULL;
        MBKinokoEffKillHookSet(MB6_MillenniumStarKill);
        if (!GWBoardFlagCheck(mb6_MillenniumStarFlag[i])) {
            MB6_MillenniumStarCreate(i);
        }
    }
}

// Creates the hidden Boo model and its map icon.
void MB6_TeresaGuideCreate(s16 teresaNo) {
    Object *obj;

    if (mb6_TeresaModel[teresaNo] != NULL) {
        return;
    }
    if (mb6_TeresaModelBase == NULL) {
        obj = MBModelCreate(0xA, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        mb6_TeresaModelBase = obj;
    } else {
        obj = MBModelLinkCreate(mb6_TeresaModelBase);
    }
    MBModelDispOff(obj);
    mb6_TeresaModel[teresaNo] = obj;
    obj->flags |= 2;
    obj->velocity.x = 15.0f;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb6_TeresaMasu[teresaNo])->coords);
    MBMapFullIconObjAdd(0xA, obj, mb6_TeresaMapIconOfs[teresaNo][0], mb6_TeresaMapIconOfs[teresaNo][1]);
}

// Creates the board's Boo.
void MB6_TeresaGuideCreateAll(void) {
    s32 i;

    mb6_TeresaModelBase = 0;
    for (i = 0; i <= 0; i++) {
        mb6_TeresaModel[i] = NULL;
        MB6_TeresaGuideCreate(i);
    }
}

// Shows one coin in each bank pile for every ten coins banked (five at most).
void MB6_BankCoinHide(void) {
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 2; i++) {
        count = (GwSystem.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (j = 0; j < count; j++) {
            MBModelDispOn(mb6_BankCoinMdl[i * 5 + j]);
        }
        for (; j < 5; j++) {
            MBModelDispOff(mb6_BankCoinMdl[i * 5 + j]);
        }
    }
}

// Creates one coin of the bank piles, hidden.
void MB6_BankCoinCreate(s16 coinNo) {
    Object *obj;

    if (mb6_BankCoinMdl[coinNo] != NULL) {
        return;
    }
    if (mb6_BankCoinBaseMdl == NULL) {
        obj = MBModelCreate(0x1E, NULL);
        MBModelTempAllocFree(obj);
        mb6_BankCoinBaseMdl = obj;
    } else {
        obj = MBModelLinkCreate(mb6_BankCoinBaseMdl);
    }
    mb6_BankCoinMdl[coinNo] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb6_BankCoinMasu[coinNo / 5])->coords);
    HuVecAdd(&obj->coords, &mb6_BankCoinOfs[coinNo % 5], &obj->coords);
    obj->omObj1->rot.x = mb6_BankCoinRot[coinNo % 5].x;
    obj->omObj1->rot.z = mb6_BankCoinRot[coinNo % 5].z;
    MBModelDispOff(obj);
}

// Creates all ten bank coins and shows the right number.
void MB6_BankCoinCreateAll(void) {
    s32 i;

    mb6_BankCoinBaseMdl = 0;
    for (i = 0; i < 0xA; i++) {
        mb6_BankCoinMdl[i] = NULL;
        MB6_BankCoinCreate(i);
    }
    MB6_BankCoinHide();
}

// Creates one locked gate, turned to face along its path.
void MB6_GateCreate(s16 gateNo) {
    Object *obj;
    s32 unk[2]; // unreferenced; preserves an 8-byte stack slot

    if (mb6_KeyGateModel[gateNo] != NULL) {
        return;
    }
    if (mb6_KeyGateModelBase == NULL) {
        s32 board = GwSystem.current_board_index;

        obj = MBModelCreate(mb6_GateMdlTbl[board], mb6_GateMotTbl[board]);
        MBModelTempAllocFree(obj);
        mb6_KeyGateModelBase = obj;
    } else {
        obj = MBModelLinkCreate(mb6_KeyGateModelBase);
    }
    mb6_KeyGateModel[gateNo] = obj;
    obj->flags |= 2;
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb6_GateMasu[gateNo])->coords);
    {
        SpaceData *masuA = MBMasuGet(mb6_GateDirMasu[gateNo][0]);
        SpaceData *masuB = MBMasuGet(mb6_GateDirMasu[gateNo][1]);

        MBVecDirGet(&masuB->coords, &masuA->coords, &obj->rot);
    }
    MBMapFullIconObjAdd(0xC, obj, mb6_GateMapPos[gateNo][0], mb6_GateMapPos[gateNo][1]);
}

// Creates both locked gates.
void MB6_GateCreateAll(void) {
    s32 i;

    mb6_KeyGateModelBase = 0;
    for (i = 0; i < 2; i++) {
        mb6_KeyGateModel[i] = NULL;
        MB6_GateCreate(i);
    }
}

// Process that plays the second gate opening sound after a delay.
void MB6Ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb6_KeyGateOpenSfx2Delay[GwSystem.current_board_index]);
    HuAudFXPlay((s16)mb6_KeyGateOpenSfx2[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens gate `gateNo`. `side` picks the side it is opened from.
void MB6Ev_KeyGateOpen(s32 gateNo, s32 side) {
    MBMotionSet(mb6_KeyGateModel[gateNo], side - 1, 0);
    Hu3DMotionAttrChange(mb6_KeyGateModel[gateNo]->omObj1->model[0], 5, 0);
    if (mb6_KeyGateOpenSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb6_KeyGateOpenSfx[GwSystem.current_board_index]);
    }

    if (mb6_KeyGateOpenSfx2[GwSystem.current_board_index] != -1) {
        omAddPrcObj(MB6Ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Waits according to the walk speed, then closes the gate.
void MB6_GateCloseProc(void) {
    s32 gateNo;
    s32 sleepTime;

    gateNo = (s32)HuPrcCurrentGet()->user_data;

    switch (GwSystem.walk_speed) {
        case 0:
            sleepTime = 5;
            break;
        case 1:
            sleepTime = 10;
            break;
        default:
            sleepTime = 15;
            break;
    }

    HuPrcSleep(sleepTime);
    Hu3DMotionAttrChange(mb6_KeyGateModel[gateNo]->omObj1->model[0], 1, 4);

    if (mb6_GateCloseSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb6_GateCloseSfx[GwSystem.current_board_index]);
    }

    omDelPrcObj(NULL);
}

// Starts closing gate `gateNo`.
void MB6_GateClose(s32 gateNo) {
    Process *process = omAddPrcObj(MB6_GateCloseProc, 0x1000, 0, 0);

    process->user_data = (void *)gateNo;
}

// Adds the map icons for the two banks.
void MB6_BankMapIconCreate(void) {
    s32 i;

    mb6_KeyGateModelBase = 0;
    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(8, &MBMasuGet(mb6_BankIconMasu[i])->coords,
                                         mb6_BankMapIconOfs[i][0], mb6_BankMapIconOfs[i][1]);
    }
}

// Adds the map icons for the two shops.
void MB6_ShopMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(9, &MBMasuGet(mb6_ShopMapIconMasu[i])->coords,
                                         mb6_ShopMapIconOfs[i][0], mb6_ShopMapIconOfs[i][1]);
    }
}

// Creates the model at the space where the warp holes and the pitfall come out.
void MB6_WarpExitCreate(void) {
    SpaceData *masu = MBMasuGet(0x8B);
    Object *obj = MBModelFileCreate(0x130186, -1, 1.0f, 0, 0);

    MBModelTempAllocFree(obj);
    mb6_WarpExitMdl = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &masu->coords);
}

// Creates the three warp hole models.
void MB6_WarpHoleCreateAll(void) {
    s32 i;
    Object *obj;

    for (i = 0; i < 3; i++) {
        if (i == 0) {
            obj = MBModelFileCreate(0x130185, -1, 1.0f, 0, 0);
            MBModelTempAllocFree(obj);
            mb6_WarpHoleBaseMdl = obj;
        } else {
            obj = MBModelLinkCreate(mb6_WarpHoleBaseMdl);
        }
        mb6_WarpHoleMdl[i] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb6_WarpHoleMasu[i])->coords);
    }
}

// Shows the current bomb count on the bomb model.
void MB6_BombCountUpdate(void) {
    HmfAnimBankSet(mb6_BombAnimId, (u8)GwSystem.boardData.bytes[3]);
    Hu3DModelRemakeStatic(mb6_BombMdl->omObj1->model[0]);
}

// Frees the bomb's countdown animation.
void MB6_BombAnimKill(void) {
    if (mb6_BombAnimData != NULL) {
        DataClose(mb6_BombAnimData);
        mb6_BombAnimData = NULL;
    }
    if (mb6_BombAnimId != -1) {
        HmfAnimKill2(mb6_BombAnimId);
        mb6_BombAnimId = -1;
    }
}

// Keep rodata definitions interleaved with functions to preserve the original constant order.
const u8 mb6ev_ChoicePadBit[4] = { 1, 2, 4, 8 };

// Creates the bomb model and its countdown animation.
void MB6_BombCreate(void) {
    Object *obj = MBModelFileCreate(0x130189, -1, 1.0f, 0, 0);
    void *data;

    mb6_BombMdl = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(0x94)->coords);
    data = DataRead(0x13018A);
    mb6_BombAnimData = data;
    mb6_BombAnimId = HmfAnimCreate(HmfModelData[obj->omObj1->model[0]].hmf, data, 0, "count_1_DEF");
    MB6_BombCountUpdate();
}

// Frees what the bomb allocated.
void MB6_BombKill(void) {
    MB6_BombAnimKill();
}

// Creates the two path switch models and poses the one selected by the switch state.
void MB6_PathSwitchCreate(void) {
    s32 i;
    Object *obj;
    SpaceData *masuA;

    for (i = 0; i < 2; i++) {
        Object **objArr = mb6_PathSwitchMdl;
        s16 *coordsArr = mb6_PathSwitchMasu;
        SpacePair *masuAArr = mb6_PathSwitchDirMasu;
        SpacePair *masuBArr = (SpacePair *)&mb6_PathSwitchDirMasu[0][1];

        if (i == 0) {
            obj = MBModelFileCreate(0x130187, -1, 1.0f, 0, 0);
            MBModelTempAllocFree(obj);
            mb6_PathSwitchBaseMdl = obj;
        } else {
            obj = MBModelLinkCreate(mb6_PathSwitchBaseMdl);
        }
        objArr[i] = obj;
        obj->flags |= 2;
        masuA = MBMasuGet(coordsArr[i]);
        HuVecCopy3F(&obj->coords, &masuA->coords);
        masuA = MBMasuGet(masuAArr[i][0]);
        MBVecDirGet(&masuA->coords, &MBMasuGet(masuBArr[i][0])->coords, &obj->rot);
        if (GwSystem.boardData.halfWordBytes[0] == i) {
            Hu3DMotionTimeSet(obj->omObj1->model[0], 1000.0f);
        }
        Hu3DMotionAttrChange(obj->omObj1->model[0], 6, 1);
    }
}

// Path event: moves the player on to a fixed space.
void MB6Ev_BranchMerge1(void) {
    MBMoveNextMasuSet(-1, 1, 0xA);
    MBMoveBackMasuSet(-1, 1, 0xA);
}

// Process that flips in a sprite, then fades it out.
void MB6Ev_ActionTimeSpr(void) {
    void *data;
    s32 spriteId;
    s32 grp;
    s32 count;
    s32 wrapped;
    s32 fading;
    s32 mask;
    s32 clampedAlpha;
    s32 alpha;
    f32 angle;
    f32 speed;

    data = DataRead(0x1300F7);
    spriteId = HuSprResRead(data);
    DataClose(data);
    grp = HuSprGrpCreate(1, 5);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, 0xA0, 0x5A);

    angle = 0.0f;
    speed = 30.0f;
    count = 0;
    wrapped = 0;

    while (1) {
        if (angle >= 90.0f && wrapped == 0) {
            wrapped = 1;
            count++;
        }
        if (angle >= 360.0f) {
            wrapped = 0;
            angle -= 360.0f;
        }
        if (angle >= 180.0f && angle <= 360.0f) {
            HuSprAttrSet(grp, 0, 2);
        } else {
            HuSprAttrReset(grp, 0, 2);
        }
        HuSprScaleSet(grp, 0, 1.0f, sindf(angle >= 180.0f ? angle - 180.0f : angle));
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        angle += speed;
    }

    HuSprAttrReset(grp, 0, 2);
    HuSprScaleSet(grp, 0, 1.0f, 1.0f);
    HuPrcSleep(20);

    angle = 90.0f;
    count = 0;
    fading = 0;
    wrapped = 0;
    alpha = 255;

    while (1) {
        if (angle >= 360.0f && wrapped == 0) {
            wrapped = 1;
            count++;
        }
        if (angle >= 360.0f) {
            wrapped = 0;
            angle -= 360.0f;
        }
        if (fading == 0 && count != 0) {
            if (angle >= 90.0f && angle < 180.0f) {
                fading = 1;
            }
        }
        if (fading != 0) {
            alpha -= 21;
            mask = -(alpha > 0);
            clampedAlpha = mask & alpha;
            alpha = clampedAlpha;
        }
        HuSprAlphaSet(grp, 0, alpha);
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        angle += speed;
    }

    HuSprScaleSet(grp, 0, 1.0f, 0.0f);
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    omDelPrcObj(NULL);
}

// Starts that sprite process.
Process *MB6Ev_RouletteStartSprCreate(void) {
    return omAddPrcObj(MB6Ev_ActionTimeSpr, 0x1000, 0, 0);
}

// Process that cycles an arrow around four places until its user data is set, then blinks it.
void MB6Ev_RouletteArrow(void) {
    s32 masuTable[4] = { 0x6E, 0x6F, 0x98, 0x6D };
    u8 delayTable[10] = { 2, 4, 4, 4, 8, 8, 8, 8, 8, 8 };
    Process *prc = HuPrcCurrentGet();
    Object *model;
    SpaceData *space;
    s32 idx;
    s32 playedSfx = 0;
    s32 delay;

    model = MBModelFileCreate(0x130188, -1, 1.1f, 0, 0);
    MBModelTempAllocFree(model);
    delay = delayTable[MBRand(10.0f)];
    idx = MBRand(4.0f);

    while (prc->user_data == NULL) {
        idx++;
        idx &= 3;
        mb6ev_RouletteIdx = idx;
        space = MBMasuGet(masuTable[idx]);
        HuVecCopy3F(&model->coords, &space->coords);
        model->coords.z -= 1.0f;
        model->rot.x = sindf(180 - (idx * 90));
        model->rot.z = cosdf(180 - (idx * 90));
        HuAudFXPlay(0x1B6);
        HuPrcSleep(delay - 1);
    }

    mb6ev_RouletteStopIdx = idx;
    HuPrcSleep(10);
    idx = 0;

    if ((s32)prc->user_data != 2) {
        while ((s32)prc->user_data != 2) {
            if (playedSfx == 0) {
                HuAudFXPlay(0x1B7);
                playedSfx = 1;
            }
            idx++;
            if (idx & 2) {
                MBModelDispOff(model);
            } else {
                MBModelDispOn(model);
            }
            HuPrcVSleep();
        }
    }

    MBModelKill(model);
    prc->user_data = NULL;
    omDelPrcObj(NULL);
}

// Roulette: the player presses A to stop the arrow, which decides where they go.
void MB6Ev_Roulette(void) {
    RouletteWork work;
    Unk3 *helpWin;
    s16 msgWin;
    SpaceData *destMasu = MBMasuGet(0x99);
    GW_PLAYER *player = MBPlayerGet(-1);
    Process *arrowPrc;
    s16 comTarget;
    s32 playerIdx;
    s32 i;

    playerIdx = GwSystem.current_player_index;

    work.comHitPct = mb6ev_RouletteComPctHit;
    work.comPct = mb6ev_RouletteComPct;
    comTarget = 0;
    MBStatusHideAll();
    MBDiceNumberKill(playerIdx);
    MBVecDirGet(&player->player_obj->coords, &destMasu->coords, &work.dir);
    HuPrcChildLink(HuPrcCurrentGet(), MBVecTurnCreate(&player->player_obj->rot, &work.dir, &player->player_obj->rot, 5));
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.0f));
    HuPrcChildWait();
    HuVecCopy3F(&work.pos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&work.pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&work.pos, &destMasu->coords, &work.pos, 30));
    HuPrcChildWait();
    arrowPrc = omAddPrcObj(MB6Ev_RouletteArrow, 0x1000, 0, 0);
    HuPrcChildLink(HuPrcCurrentGet(), MB6Ev_RouletteStartSprCreate());
    HuPrcSleep(30);
    msgWin = HuWinCreate(0x6E, 0xB2, 0x64, 0x18, 0, 0);
    HuWinBGTPLvlSet(msgWin, 0x100);
    HuWinBGColSet(msgWin, 0x8C, 0xC8, 0x3C);
    helpWin = MBHelpWinCreate(0x14, 0xB4, 1);
    HuPrcChildWait();

    if (MBPlayerComCheck(-1) != 0) {
        if (MBComTreeExec(mb6ev_RouletteComTree) != 0) {
            comTarget = 1;
            if (MBComTreeExec(mb6ev_RouletteComTree2) != 0) {
                comTarget |= 2;
            } else {
                comTarget = 1;
            }
        } else {
            comTarget = 0;
        }
    }
    i = 0;

    while (1) {
        if (MBPlayerComCheck(-1) != 0) {
            if ((mb6ev_RouletteIdx == comTarget && MBRand(100.0f) < work.comHitPct.entries[player->cpu_difficulty])) {
                goto move;
            }
            if (MBRand(100.0f) < work.comPct.entries[player->cpu_difficulty]) {
                goto move;
            }
            goto sleep;
        }
        if (!(D_800C9520_main[GwPlayer[playerIdx].pad] & 0x8000)) {
            goto sleep;
        }

    move:
        CharFXPlayPlayer(0x3A, playerIdx);
        MBPlayerMotionSet(-1, 2, 0);
        MBModelJumpSet(player->player_obj, 16.0f, -0.95f);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(
                                              &player->player_obj->coords, &destMasu->coords, &player->player_obj->coords, 31));
        break;

    sleep:
        HuPrcVSleep();
        i++;
        if (i >= 150) {
            break;
        }
    }

    MBHelpWinKill(helpWin);
    HuWinKill(msgWin);

    if (i == 150) {
        arrowPrc->user_data = (void *)2;
        MBDlgResultWinExec(0x1000);
    } else {

        HuPrcChildWait();
        MBPlayerVibrate(-1, 2);
        MBPlayerMotionSet(-1, -1, 2);
        CharFXPlayPlayer(0x31, playerIdx);
        arrowPrc->user_data = (void *)1;
        HuPrcSleep(40);
        arrowPrc->user_data = (void *)2;

        if (mb6ev_RouletteStopIdx != 2) {
            s16 linkId;
            s16 linkIdx;

            MBMoveMasuSet(-1, 0x15, 0);
            work.linkTbl = mb6ev_RouletteLinkTbl;
            work.linkIdxTbl = mb6ev_RouletteLinkIdxTbl;
            linkId = ((s16 *)work.linkTbl.entries)[mb6ev_RouletteStopIdx * 2 + 1];
            linkIdx = ((s16 *)work.linkIdxTbl.entries)[mb6ev_RouletteStopIdx * 2 + 1];
            MBMoveNextMasuSet(-1, linkId, linkIdx);
            MBCameraFocusModeSet(1);
            MBStatusShowAll();
            MBDiceNumberDisp(playerIdx);
            HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
            HuPrcChildWait();
            return;
        } else {
            destMasu = MBMasuGet(0x77);
            MBVecDirGet(&player->player_obj->coords, &destMasu->coords, &player->player_obj->rot);
            CharFXPlayPlayer(0x3A, playerIdx);
            MBPlayerMotionSet(-1, 2, 0);
            MBModelJumpSet(player->player_obj, 15.0f, -2.0f);
            HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(
                                                  &player->player_obj->coords, &destMasu->coords, &player->player_obj->coords, 14));
            HuPrcChildWait();
            MBPlayerMotionSet(-1, -1, 2);
            CharFXPlayPlayer(0x31, playerIdx);
        }
    }

    MBMoveNextMasuSet(-1, 2, 0);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&work.pos, &player->player_obj->coords, &work.pos, 20));
    HuPrcChildWait();

    MBCameraFocusModeSet(1);
    MBStatusShowAll();
    MBDiceNumberDisp(playerIdx);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
    HuPrcChildWait();
}

// Junction: asks which path to take, and may lead on to the roulette.
void MB6Ev_Branch1(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch1Masu, (BranchPair *)mb6ev_Branch1Link, mb6ev_Branch1ComTree);
    if (player->nlink == 0x15) {
        MB6Ev_Roulette();
    }
    omDelPrcObj(NULL);
}

// Junction with a fixed route when arriving from space 0x5C.
void MB6Ev_Branch2(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x5C && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 3, 4);
        player->rev &= ~1;
    } else {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch2Masu, (BranchPair *)mb6ev_Branch2Link, mb6ev_Branch2ComTree);
    }
}

// Junction: asks which path to take.
void MB6Ev_Branch3(void) {
    MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch3Masu, (BranchPair *)mb6ev_Branch3Link, mb6ev_Branch3ComTree);
    omDelPrcObj(NULL);
}

// Junction: asks which path to take.
void MB6Ev_Branch4(void) {
    MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch4Masu, (BranchPair *)mb6ev_Branch4Link, mb6ev_Branch4ComTree);
    omDelPrcObj(NULL);
}

// Junction that offers a choice only while the path switch is 0.
void MB6Ev_Branch5(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (GwSystem.boardData.halfWordBytes[0] == 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch5Masu, (BranchPair *)mb6ev_Branch5Link, mb6ev_Branch5ComTree);
    } else {
        s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

        if (masu == 0x38) {
            MBMoveNextMasuSet(-1, 0xE, 0);
        } else {
            MBMoveNextMasuSet(-1, 0xD, 3);
            player->rev |= 1;
        }
    }
    omDelPrcObj(NULL);
}

// Junction that offers a choice only while the path switch is 1.
void MB6Ev_Branch6(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (GwSystem.boardData.halfWordBytes[0] == 1) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch6Masu, (BranchPair *)mb6ev_Branch6Link, mb6ev_Branch6ComTree);
    } else {
        s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

        if (masu == 0x1C) {
            MBMoveNextMasuSet(-1, 6, 0);
        } else {
            MBMoveNextMasuSet(-1, 5, 4);
            player->rev |= 1;
        }
    }
    omDelPrcObj(NULL);
}

// Junction: asks which path to take.
void MB6Ev_Branch7(void) {
    MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch7Masu, (BranchPair *)mb6ev_Branch7Link, mb6ev_Branch7ComTree);
    omDelPrcObj(NULL);
}

// Junction with a fixed route when arriving from space 0x96.
void MB6Ev_Branch8(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x96 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 7, 0);
        player->rev &= ~1;
    } else {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch8Masu, (BranchPair *)mb6ev_Branch8Link, mb6ev_Branch8ComTree);
    }
    omDelPrcObj(NULL);
}

// Junction that offers a choice only when arriving from space 0x3F.
void MB6Ev_Branch9(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu != 0x3F) {
        MBMoveNextMasuSet(-1, 0x11, 0);
        player->rev |= 1;
    } else {
        MBDlgResultWinExec(0xE01);
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch9Masu, (BranchPair *)mb6ev_Branch9Link, mb6ev_Branch9ComTree);
    }
}

// Junction that offers a choice only when arriving from space 0x40.
void MB6Ev_Branch10(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu != 0x40) {
        MBMoveNextMasuSet(-1, 0x12, 1);
        player->rev &= ~1;
    } else {
        MBDlgResultWinExec(0xE01);
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch10Masu, (BranchPair *)mb6ev_Branch10Link, mb6ev_Branch10ComTree);
    }
}

// Junction that offers a choice only while the path switch is 0 and player flag 0x80 is set.
void MB6Ev_Branch11(void) {
    GW_PLAYER *player;
    s32 masu;

    player = MBPlayerGet(-1);

    if (GwSystem.boardData.halfWordBytes[0] == 0 && (player->rev & 0x80)) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch11Masu, (BranchPair *)mb6ev_Branch11Link, mb6ev_Branch11ComTree);
    } else {
        masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);
        if (masu == 0x2D) {
            MBMoveNextMasuSet(-1, 0xB, 5);
        } else if (masu == 0x75) {
            MBMoveNextMasuSet(-1, 0xB, 5);
        } else {
            MBMoveNextMasuSet(-1, 0xB, 3);
            player->rev |= 1;
        }
    }
    omDelPrcObj(0);
}

// Junction that offers a choice only while the path switch is 1 and player flag 0x80 is set.
void MB6Ev_Branch12(void) {
    GW_PLAYER *player;
    s32 masu;

    player = MBPlayerGet(-1);

    if (GwSystem.boardData.halfWordBytes[0] == 1 && (player->rev & 0x80)) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch12Masu, (BranchPair *)mb6ev_Branch12Link, mb6ev_Branch12ComTree);
    } else {
        masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);
        if (masu == 0x32) {
            MBMoveNextMasuSet(-1, 0xB, 0xC);
        } else if (masu == 0x70) {
            MBMoveNextMasuSet(-1, 0xB, 0xC);
        } else {
            MBMoveNextMasuSet(-1, 0xB, 0xA);
            player->rev |= 1;
        }
    }
    omDelPrcObj(0);
}

// Junction used only when walking in reverse.
void MB6Ev_Branch13Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch13RevMasu, (BranchPair *)mb6ev_Branch13RevLink, mb6ev_Branch13RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB6Ev_Branch14Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch14RevMasu, (BranchPair *)mb6ev_Branch14RevLink, mb6ev_Branch14RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB6Ev_Branch15Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch15RevMasu, (BranchPair *)mb6ev_Branch15RevLink, mb6ev_Branch15RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB6Ev_Branch16Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch16RevMasu, (BranchPair *)mb6ev_Branch16RevLink, mb6ev_Branch16RevComTree);
    }
}

// Reverse junction run after coming out of a warp hole or pitfall.
void MB6Ev_Branch17Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch17RevMasu, (BranchPair *)mb6ev_Branch17RevLink, mb6ev_Branch17RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB6Ev_Branch18Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch18RevMasu, (BranchPair *)mb6ev_Branch18RevLink, mb6ev_Branch18RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB6Ev_Branch19Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MB6Ev_BranchMain((SpaceTriple *)mb6ev_Branch19RevMasu, (BranchPair *)mb6ev_Branch19RevLink, mb6ev_Branch19RevComTree);
    }
}

// Coming from space 0x5D: set the next space to chain 3, index 3.
void MB6Ev_BranchMerge2(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x5D) {
        MBMoveNextMasuSet(-1, 3, 3);
    }
}

// Coming from space 0x21: set the next space to chain 2, index 8.
void MB6Ev_BranchMerge3(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x21) {
        MBMoveNextMasuSet(-1, 2, 8);
    }
}

// Coming from space 0x04: set the next space to chain 2, index 13.
void MB6Ev_BranchMerge4(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x04) {
        MBMoveNextMasuSet(-1, 2, 0xD);
    }
}

// Coming from space 0x5A: set the next space to chain 21, index 0.
void MB6Ev_BranchMerge5(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x5A) {
        MBMoveNextMasuSet(-1, 0x15, 0);
    }
}

// Coming from space 0x62: set the next space to chain 21, index 0.
void MB6Ev_BranchMerge6(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x62) {
        MBMoveNextMasuSet(-1, 0x15, 0);
    }
}

// Coming from space 0x1F: set the next space to chain 21, index 0.
void MB6Ev_BranchMerge7(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x1F) {
        MBMoveNextMasuSet(-1, 0x15, 0);
    }
}

// Coming from space 0x1A: set the next space to chain 5, index 5.
void MB6Ev_BranchMerge8(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x1A) {
        MBMoveNextMasuSet(-1, 5, 5);
    }
}

// Coming from space 7: set the next space to chain 6, index 14,
// otherwise to chain 2, index 4.
void MB6Ev_BranchMerge9(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 7) {
        MBMoveNextMasuSet(-1, 6, 0xE);
    } else {
        MBMoveNextMasuSet(-1, 2, 4);
    }
}

// Coming from space 0x97: set the next space to chain 11, index 11,
// otherwise to chain 5, index 5.
void MB6Ev_BranchMerge10(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x97) {
        MBMoveNextMasuSet(-1, 0xB, 0xB);
    } else {
        MBMoveNextMasuSet(-1, 5, 5);
    }
}

// Coming from space 0x74: set the next space to chain 11, index 4,
// otherwise to chain 13, index 4.
void MB6Ev_BranchMerge11(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x74) {
        MBMoveNextMasuSet(-1, 0xB, 4);
    } else {
        MBMoveNextMasuSet(-1, 0xD, 4);
    }
}

// Coming from space 0x2A: set the next space to chain 11, index 20.
void MB6Ev_BranchMerge12(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x2A) {
        MBMoveNextMasuSet(-1, 0xB, 0x14);
    }
}

// Coming from space 0x3A: set the next space to chain 4, index 3.
void MB6Ev_BranchMerge13(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x3A) {
        MBMoveNextMasuSet(-1, 4, 3);
    }
}

// Coming from space 0x35: set the next space to chain 13, index 4.
void MB6Ev_BranchMerge14(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x35) {
        MBMoveNextMasuSet(-1, 0xD, 4);
    }
}

// Coming from space 0x3D: set the next space to chain 4, index 3.
void MB6Ev_BranchMerge15(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x3D) {
        MBMoveNextMasuSet(-1, 4, 3);
    }
}

// Coming from space 0x4F: set the next space to chain 15, index 4.
void MB6Ev_BranchMerge16(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x4F) {
        MBMoveNextMasuSet(-1, 0xF, 4);
    }
}

// Coming from space 0x47: set the next space to chain 3, index 8.
void MB6Ev_BranchMerge17(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x47) {
        MBMoveNextMasuSet(-1, 3, 8);
    }
}

// Coming from space 0x7B: set the next space to chain 15, index 4.
void MB6Ev_BranchMerge18(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x7B) {
        MBMoveNextMasuSet(-1, 0xF, 4);
    }
}

// Coming from space 0x45: set the next space to chain 16, index 8.
void MB6Ev_BranchMerge19(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x45) {
        MBMoveNextMasuSet(-1, 0x10, 8);
    }
}

// Half the time the player falls through and comes out at the warp exit, otherwise the route goes on.
void MB6Ev_Pitfall(void) {
    Vec forward;
    GW_PLAYER *player;
    Object *model1;
    Object *model2;
    SpaceData *masu;
    f32 scale;
    s32 playerIdx = GwSystem.current_player_index;

    player = MBPlayerGet(-1);
    MBPlayerMotionSet(-1, -1, 2);
    MBVecForwardSet(&forward);
    HuPrcChildLink(HuPrcCurrentGet(),
                   MBVecTurnCreate(&player->player_obj->rot, &forward, &player->player_obj->rot, 5));
    HuPrcSleep(0x1E);
    if (MBRand(2.0f) == 0) {
        MBDiceNumberKill(playerIdx);
        model1 = MBModelFileCreate(0x13018B, -1, 1.0f, 0, 0);
        Hu3DModelAttrChange(model1->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(model1->omObj1->model[0], 0);
        Hu3DModelRemakeStatic(model1->omObj1->model[0]);
        MBModelTempAllocFree(model1);
        HuVecCopy3F(&model1->coords, &player->player_obj->coords);
        model2 = MBModelFileCreate(0x13018C, -1, 1.0f, 0, 0);
        Hu3DModelTaskModeSet(model2->omObj1->model[0], 0);
        Hu3DModelAttrChange(model2->omObj1->model[0], 0x80000, 0x80000);
        Hu3DModelRemakeStatic(model2->omObj1->model[0]);
        MBModelTempAllocFree(model2);
        HuVecCopy3F(&model2->coords, &player->player_obj->coords);
        HuAudFXPlay(0x1BD);
        CharFXPlayPlayer(0x286, playerIdx);
        MBPlayerVibrate(-1, 4);
        scale = 1.0f;
        player->stat |= 4;
        while (player->player_obj->velocity.x >= -25.0f) {
            player->player_obj->velocity.x -= 3.0f;
            HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
            scale -= 0.1f;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            HuPrcVSleep();
        }
        scale = 0.0f;
        HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
        HuPrcChildWait();
        WipeCreateOut(0, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        MBModelKill(model2);
        MBModelKill(model1);
        HuVecCopy3F(&player->player_obj->coords, &MBMasuGet(0x8B)->coords);
        player->player_obj->velocity.x = -4.0f;
        MBVecForwardSet(&player->player_obj->rot);
        HuPrcSleep(2);
        WipeCreateIn(0, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x1BC);
        while (player->player_obj->velocity.x <= 15.0f) {
            player->player_obj->velocity.x += 1.5f;
            HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
            scale += 0.08f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
        player->stat &= ~4;
        masu = MBMasuGet(0x8A);
        MBVecDirGet(&player->player_obj->coords, &masu->coords, &player->player_obj->rot);
        MBPlayerMotionSet(-1, 2, 0);
        MBModelJumpSet(player->player_obj, 10.0f, -1.5f);
        HuPrcChildLink(HuPrcCurrentGet(),
                       MBPlayerPosMoveCreate(&player->player_obj->coords, &masu->coords, &player->player_obj->coords, 0xE));
        HuPrcChildWait();
        MBPlayerMotionSet(-1, -1, 2);
        MBVecForwardSet(&forward);
        HuPrcChildLink(HuPrcCurrentGet(),
                       MBVecTurnCreate(&player->player_obj->rot, &forward, &player->player_obj->rot, 5));
        HuPrcChildWait();
        MBDlgResultWinExec(0xE00);
        MBMoveMasuSet(-1, 1, 7);
        MBMoveBackMasuSet(-1, 1, 0);
        MBDiceNumberDisp(playerIdx);
        HuPrcSleep(0xA);
        MB6Ev_Branch17Rev();
    } else {
        s16 masuId = MBMasuLinkMasuIdGet(player->blink, player->bidx);

        if (masuId == 0x7B) {
            MBMoveNextMasuSet(-1, 0x12, 0);
        } else {
            MBMoveNextMasuSet(-1, 0x11, 1);
        }
    }
}

// Coming from space 0x6B: set the space behind to chain 1, index 9.
void MB6Ev_BranchMerge20(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x6B) {
        MBMoveBackMasuSet(-1, 1, 9);
    }
}

// Runs a menu at a gate. A computer player takes the first choice.
s32 MB6Ev_YesNoChoiceGet(s32 comChoice) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb6ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = 1;
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Locked gate: offers to use a Skeleton Key, and turns the player aside if the gate stays shut.
void MB6Ev_KeyManMasu(void) {
    GW_SYSTEM *loc;
    GW_PLAYER *player;
    s32 flag;
    s32 choice;
    void *prc;
    s16 fromMasu;
    s16 masuId;

    loc = &GwSystem;
    player = MBPlayerGet(GwSystem.current_player_index);
    flag = 1;

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x88) {
        if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x8D) {
            if (MBItemFind(GwSystem.current_player_index, 1) != -1) {
                MBDiceNumberKill(GwSystem.current_player_index);
                MBPlayerMotionSet(-1, -1, 2);
                fromMasu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                switch (fromMasu) {
                    case 0x83:
                    case 0x89:
                        MBPlayerTurnMasu(-1, 8, 0x88);
                        break;
                    default:
                        MBPlayerTurnMasu(-1, 8, 0x8D);
                        break;
                }
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
                HuPrcChildWait();
                MBPlayerVibrate(-1, 1);

                while (1) {
                    MBDlgWinCreate(0x38, 0x4103);
                    choice = MB6Ev_YesNoChoiceGet(0);
                    MBDlgWinClose();
                    MBDlgWinKill();

                    switch (choice) {
                        case 0:
                            MBDlgWinExec(0x38, 0x4104);
                            GwPlayer[loc->current_player_index].itemNo[MBItemFind(loc->current_player_index, 1)] = -1;
                            MBItemRemoveEmpty(GwSystem.current_player_index);
                            MBStatusItemIconSprReinit(-1);
                            fromMasu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                            switch (fromMasu) {
                                case 0x83:
                                    MB6Ev_KeyGateOpen(0, 0);
                                    break;
                                case 0x89:
                                    MB6Ev_KeyGateOpen(0, 1);
                                    break;
                                case 0x96:
                                    MB6Ev_KeyGateOpen(1, 0);
                                    break;
                                default:
                                    MB6Ev_KeyGateOpen(1, 1);
                                    break;
                            }
                            flag = 0;
                            prc = MBPlayerVibrateObjCreate(-1, 2, 5);
                            HuPrcSleep(0x14);
                            MBPlayerVibrateObjKill(prc);
                            break;
                        case 1:
                            MBDlgWinExec(0x38, 0x4105);
                            break;
                        case 2:
                            MB6_MapScroll();
                            continue;
                        default:
                            break;
                    }
                    break;
                }

                MBDiceNumberDisp(loc->current_player_index);
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                HuPrcChildWait();
            } else {
                MBDlgWinExec(-1, 0x4106);
            }
        }
    }

    if (flag != 0) {
        masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        switch (masuId) {
            case 0x83:
                MBMoveNextMasuSet(-1, 1, 1);
                player->rev |= 1;
                break;
            case 0x89:
                MBMoveNextMasuSet(-1, 1, 5);
                player->rev &= ~1;
                break;
            case 0x96:
                MBMoveNextMasuSet(-1, 6, 0xE);
                player->rev |= 1;
                break;
            default:
                MBMoveNextMasuSet(-1, 6, 5);
                player->rev &= ~1;
                break;
        }
    }

    omDelPrcObj(NULL);
}

// Empty. Called at the end of the bank event.
void MB6Ev_BankMasuEnd(void) {
}

// Empty. Called at the end of the star space event.
void MB6Ev_StarMasuEnd(void) {
}

// Empty. Called at the end of the Boo event.
void MB6Ev_TeresaEnd(void) {
}

// Runs a menu. For a computer player, `comRule` is 0 or 1 (random player, weighted by rank), 2 (take `comChoice`) or a decision tree.
s32 MB6Ev_ChoiceGet(s32 comRule, s32 comChoice) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb6ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                switch (comRule) {
                    case 0:
                        presses = func_800EF0D8_shared_board(0) + 1;
                        break;
                    case 1:
                        presses = func_800EF0D8_shared_board(1) + 1;
                        break;
                    case 2:
                        presses = comChoice + 1;
                        break;
                    default:
                        presses = MBComTreeExec((void *)comRule) + 1;
                        break;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Shows a message in a window, waits for the player, then closes the window.
void MB6Ev_MesWinShow(s16 charId, s32 mesNum, s16 align, s32 playerNo) {
    s16 winSize[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, winSize, mesNum);
    winId = MBWinCreate(charId, winSize, align);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesNum, -1, -1);
    HuWinPortraitOpen(winId);
    MBWinPlayerWait(winId, playerNo);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Process that keeps the selected item icon hidden.
void MB6_ItemIconHide(void) {
    while (1) {
        MBStatusItemAttrSet(GwSystem.current_player_index, MBItemSelNoGet(), 0x8000);
        HuPrcVSleep();
    }
}

// Passing the star space: sells the star for 20 coins.
void MB6Ev_StarMasu(void) {
    GW_SYSTEM *loc;
    s16 spaceIdx;
    s16 choice;

    spaceIdx = MBMasuCurGet();
    loc = &GwSystem;
    spaceIdx = MB6Ev_StarCheck(spaceIdx);
    if (spaceIdx == 1) {
        MBDiceNumberKill(loc->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        MBPlayerTurnMasu(-1, 8, MB6Ev_StarGuideMasuGet());
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuAudFXPlay(0x159);

        if (GwPlayer[loc->current_player_index].itemTurn != 0) {
            MBDlgWinInsertCreate(0x16, 0x4805, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
        }

        if (GwPlayer[loc->current_player_index].star >= 99) {
            MBDlgWinExec(0x16, 0x4804);
        } else {
            if (GwPlayer[loc->current_player_index].coin >= 20) {
            purchaseMenu:
                MBDlgWinInsertCreate(0x16, 0x4800, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
                choice = MB6Ev_ChoiceGet(2, 0);
                MBDlgWinClose();
                MBDlgWinKill();

                switch (choice) {
                    case 0:
                        MBCoinChangeCreate(loc->current_player_index, -20);
                        MBCoinTakeCreate(loc->current_player_index, -20);
                        HuPrcSleep(30);
                        MBDlgWinExec(0x16, 0x4802);
                        if (D_800A12D0_main != 0) {
                            HuAudSeqStop();
                            HuSndMusFadeOut(D_800C9930_main, 60);
                            D_800C9930_main = -1;
                        } else {
                            HuAudSeqFadeOut(0x5A);
                        }
                        MB6Ev_StarGetStart(mb6_MillenniumStarModelBase);
                        HuPrcSleep(30);
                        func_800EDA58_shared_board();
                        func_800FF7F0_shared_board(2);
                        MB6Ev_StarMasuEnd();
                        return;
                    case 1:
                        if (D_800A12D0_main != 0) {
                            HuSndMusFadeOut(D_800C9930_main, 60);
                            HuSndMusStart(D_800CE198_main);
                            HuAudSeqVolFadeOut(0);
                            HuAudSeqVolFadeIn(0x5A);
                            D_800C9930_main = -1;
                        }
                        MBDlgWinExec(0x16, 0x4803);
                        MBDiceNumberDisp(loc->current_player_index);
                        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                        HuPrcChildWait();
                        MB6Ev_StarMasuEnd();
                        return;
                    case 2:
                        MB6_MapScroll();
                        goto purchaseMenu;
                    default:
                        MB6Ev_StarMasuEnd();
                        return;
                }
            } else {
                MBDlgWinExec(0x16, 0x4801);
            }
        }

        if (D_800A12D0_main != 0) {
            HuSndMusFadeOut(D_800C9930_main, 60);
            HuSndMusStart(D_800CE198_main);
            HuAudSeqVolFadeOut(0);
            HuAudSeqVolFadeIn(0x5A);
            D_800C9930_main = -1;
        }

        MBDiceNumberDisp(loc->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }

    MB6Ev_StarMasuEnd();
}

// Passing a bank: pay 5 coins, or collect everything when landing on it or using a Koopa Kard.
void MB6Ev_BankMasu(void) {
    Object *model;
    Object *effectModel;
    SpaceData *spaceA;
    SpaceData *spaceB;
    GW_SYSTEM *sys;
    Vec *vec;
    s16 mgId;
    s32 choice;
    s32 flag;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 wave;
    char numStr[0x10];
    char totalStr[0x10];
    Vec bankDir;

    flag = 0;
    mgId = MBMasuCurGet();
    sys = &GwSystem;
    spaceA = NULL;
    spaceB = NULL;
    if (MBDiceValGet(sys->current_player_index) <= 0) {
        MBPlayerVibrate(-1, 3);
    }
    MBPlayerMotionSet(-1, -1, 2);

    switch (mgId) {
        case 0x59:
            MBPlayerTurnMasu(-1, 8, 0x8F);
            spaceA = MBMasuGet(0x8F);
            spaceB = MBMasuGet(0x59);
            break;
        case 0x22:
            MBPlayerTurnMasu(-1, 8, 0x8E);
            spaceA = MBMasuGet(0x8E);
            spaceB = MBMasuGet(0x22);
            break;
    }

    HuPrcSleep(8);
    if (MBDiceValGet(sys->current_player_index) > 0) {
        MBDiceNumberKill(sys->current_player_index);
    }
    HuAudFXPlay(0x114);

    model = MBModelCreate(0x32, NULL);
    MBModelTempAllocFree(model);
    vec = &bankDir;
    HuVecSubtract(vec, &spaceB->coords, &spaceA->coords);
    MBVecNormalize(vec);
    HuVecCopy3F(&model->rot, vec);
    model->scale.y = 0.0f;
    HuVecCopy3F(&model->coords, &spaceA->coords);
    MBMotionSet(model, -1, 1);
    MBModelDispFlagOn(model);

    effectModel = MBModelCreate(0x35, mb6_BankMotTbl);
    MBModelTempAllocFree(effectModel);
    HuVecCopy3F(&effectModel->rot, vec);
    HuVecCopy3F(&effectModel->coords, &spaceA->coords);
    effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 0.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    if (50.0f < angle) {
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        do {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
            angle -= scaleStep;
        } while (50.0f < angle);
    }

    model->scale.z = model->scale.x = model->scale.y = 1.0f;
    MBModelDispFlagOn(effectModel);

    if (MBItemFind(-1, 0xF) != -1) {
    dialogLoop:
        MBDlgWinInsertCreate(-1, 0x3A1D, 0, 0, 0, 0, 0);
        choice = MB6Ev_ChoiceGet((s32)mb6_KoopaKardComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                flag = 1;
                break;
            case 2:
                MB6_MapScroll();
                goto dialogLoop;
        }
    }

    MBMotionSet(model, -1, 0);
    Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
    while (MBMotionCheck(model) == 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x259);
    MBMotionSet(effectModel, 0, 0);
    while (MBMotionCheck(effectModel) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(effectModel, -1, 2);

    if (flag != 0) {
        sprintf(numStr, mb6_BombAnimName, GwSystem.bank_coins);
        if (GwSystem.bank_coins != 0) {
            MBDlgWinInsertCreate(2, 0x3A1E, (s32)numStr, 0, 0, 0, 0);
        } else {
            MBDlgWinInsertCreate(2, 0x3A1F, 0, 0, 0, 0, 0);
        }
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBDlgWinKill();

        if (GwSystem.bank_coins != 0) {
            mbItemBtnF = 0;
            MB6Ev_KoopaKard();
            mbItemBtnF = 1;
        } else {
            MBDlgWinInsertCreate(2, 0x3A21, 0, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            GwPlayer[sys->current_player_index].itemNo[MBItemFind(-1, 0xF)] = -1;
            MBItemRemoveEmpty(sys->current_player_index);
            MBStatusItemIconSprReinit(sys->current_player_index);
        }

        if (MBDiceValGet(sys->current_player_index) > 0) {
            MBDiceNumberDisp(sys->current_player_index);
        }
    } else {
        if (MBDiceValGet(sys->current_player_index) > 0) {
            if ((GwPlayer[sys->current_player_index].coin != 0) && (GwPlayer[sys->current_player_index].coin < 5)) {
                sprintf(numStr, mb6_BombAnimName, GwPlayer[sys->current_player_index].coin);
                sprintf(totalStr, mb6_BombAnimName, GwSystem.bank_coins + GwPlayer[sys->current_player_index].coin);
                MBDlgWinInsertCreate(2, 0x1201, (s32)numStr, (s32)totalStr, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += GwPlayer[sys->current_player_index].coin;
                MB6_BankCoinHide();
                MBCoinChangeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                MBCoinTakeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                HuPrcSleep(30);
                MBDlgWinReopen();
            } else if (GwPlayer[sys->current_player_index].coin == 0) {
                sprintf(numStr, mb6_BombAnimName, GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1202, (s32)numStr, 0, 0, 0, 0);
            } else {
                sprintf(numStr, mb6_BombAnimName, GwSystem.bank_coins + 5);
                MBDlgWinInsertCreate(2, 0x1200, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += 5;
                MB6_BankCoinHide();
                MBCoinChangeCreate(sys->current_player_index, -5);
                MBCoinTakeCreate(sys->current_player_index, -5);
                HuPrcSleep(30);
                MBDlgWinReopen();
            }
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            MBDiceNumberDisp(sys->current_player_index);
            HuPrcSleep(10);
        } else {
            if (GwSystem.bank_coins != 0) {
                sprintf(numStr, mb6_BombAnimName, GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1203, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinNextWait();
                MBDlgWinClose();
                MBCoinChangeCreate(sys->current_player_index, GwSystem.bank_coins);
                MBCoinTakeCreate(sys->current_player_index, GwSystem.bank_coins);
                GwSystem.bank_coins = 0;
                MB6_BankCoinHide();
                MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
                MBPlayerMotionSet(-1, 5, 0);
                CharFXPlayPlayer(0x274, sys->current_player_index);
                HuPrcSleep(30);
                MBPlayerMotionSet(-1, -1, 2);
                MBDlgWinReopen();
                MBDlgWinNextWait();
                MBDlgWinClose();
                MBDlgWinKill();
            } else {
                MBDlgWinExec(2, 0x1204);
            }
        }
    }

    HuAudFXPlay(0x115);
    MBMotionSet(model, -1, 4);
    Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
    Hu3DMotionTimeSet(
        model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
    while (MBMotionStartCheck(model) == 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 50.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    angle = 90.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 0.0f;
    for (; scaleLimit < angle; angle -= scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    model->scale.y = 0;
    model->scale.x = 0;
    model->scale.z = 0;
    MBModelKill(model);
    MBModelKill(effectModel);
    MB6Ev_BankMasuEnd();
}

// Returns the menu position of item `itemId` in the current shop list, or -1.
s32 MB6Ev_ShopItemIndexGet(s32 itemId) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb6ev_ShopItemEnabled[i] != 0) {
            if (mb6ev_ShopItemList[mb6ev_ShopCurShop][mb6ev_ShopCurList][i] == itemId) {
                return i;
            }
        }
    }
    return -1;
}

// Returns the number of items in the current shop list.
s32 MB6_ShopItemNumGet(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb6ev_ShopItemList[mb6ev_ShopCurShop][mb6ev_ShopCurList][i] == -1) {
            break;
        }
    }
    return i;
}

// Process that squashes and stretches the sprite in its user data.
void MB6Ev_ShopItemSprBounce(void) {
    s32 sprite = (s32)HuPrcCurrentGet()->user_data;
    f32 angle;
    f32 scaleX;

    MBPlayerGet(GwSystem.current_player_index);
    MBPlayerVibrate(-1, 2);
    HuAudFXPlay(0x15A);

    for (angle = 0.0f; angle < 180.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 1.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.5f);
        HuPrcVSleep();
    }

    for (; angle < 360.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 0.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.25f);
        HuPrcVSleep();
    }

    HuSprScaleSet(sprite, 0, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// The shop: greets, lists items that depend on turn and rank, and sells one.
void MB6Ev_ShopMasu(void) {
    GW_SYSTEM *system = &GwSystem;
    SpaceData *spaceA;
    SpaceData *spaceB;
    Object *model;
    Object *playerObj;
    Unk3 *helpWin;
    void *data;
    Process *prc;
    u8 enabled[9];
    u8 itemFlags[6][4];
    Vec shopDir;
    s32 dlgWin;
    s16 shopIdx;
    s32 flag2;
    s32 id;
    s32 slot;
    s32 row;
    s32 row2;
    s32 sel;
    s32 choice;
    s32 count;
    s32 item;
    s8 *itemPtr;
    s8(*shopTable)[5][7];
    s8(*shopItems)[7];
    s32 timer;
    s32 randVal;
    s32 i;
    s32 j;
    s32 grp;
    s32 grp2;
    s16 spriteId;
    s32 spriteId2;
    s16 sprY;
    s16 masuId;
    s16 camMasu;
    GW_PLAYER *player;
    Object *effectModel;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 wave;
    f32 scale;
    player = MBPlayerGet(-1);
    spaceA = NULL;
    spaceB = NULL;
    model = NULL;
    effectModel = NULL;
    MBPlayerMotionSet(-1, -1, 2);

    masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    switch (masuId) {
        case 0x6C:
            camMasu = 0x90;
            spaceA = MBMasuGet(0x90);
            spaceB = MBMasuGet(0x6C);
            mb6ev_ShopSide = 0;
            break;
        case 0x79:
            camMasu = 0x8C;
            spaceA = MBMasuGet(0x8C);
            spaceB = MBMasuGet(0x79);
            mb6ev_ShopSide = 1;
            break;
        default:
            camMasu = -1;
            break;
    }

    if (camMasu != -1) {
        MBPlayerTurnMasu(-1, 8, camMasu);
        HuPrcSleep(8);
    }
    MBDiceNumberKill(system->current_player_index);

    switch (GwSystem.forceShopHost) {
        case 0:
            shopIdx = !MBRandCheck100(0x42);
            break;
        case 1:
            shopIdx = 0;
            break;
        default:
            shopIdx = 1;
            break;
    }

    dlgWin = 3;
    if (shopIdx != 0) {
        dlgWin = 5;
    }

    if (camMasu != -1) {
        flag2 = (shopIdx << 1) >> 1;
        id = (-shopIdx & 0x31) | 0x30;
        HuAudFXPlay(0x114);
        model = MBModelCreate(id, NULL);
        MBModelTempAllocFree(model);
        HuVecSubtract(&shopDir, &spaceB->coords, &spaceA->coords);
        MBVecNormalize(&shopDir);
        HuVecCopy3F(&model->rot, &shopDir);
        model->scale.y = 0.0f;
        MBMotionSet(model, -1, 1);
        MBModelDispFlagOn(model);
        HuVecCopy3F(&model->coords, &spaceA->coords);

        if (flag2 != 0) {
            effectModel = MBModelCreate(0x39, mb6_ShopMotTbl2);
        } else {
            effectModel = MBModelCreate(0x1B, mb6_ShopMotTbl1);
        }
        MBModelTempAllocFree(effectModel);
        HuVecCopy3F(&effectModel->rot, &shopDir);
        HuVecCopy3F(&effectModel->coords, &spaceA->coords);
        effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 0.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        for (; 50.0f < angle; angle -= scaleStep) {
            scaleK = 0.2f;
            scaleBase = 0.8f;
            scaleStep = 11.25f;
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = model->scale.x = model->scale.z = 1.0f;
        MBModelDispFlagOn(effectModel);
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, 0, 0);

        if (shopIdx != 0) {
            HuAudFXPlay(0x2A0);
        } else {
            if (GwPlayer[system->current_player_index].coin < 5 || MBItemFindEmpty(system->current_player_index) == -1) {
                HuAudFXPlay(0x29A);
            } else if (system->current_turn != system->total_turns) {
                HuAudFXPlay(0x298);
            } else {
                HuAudFXPlay(0x29A);
            }
        }

        while (MBMotionCheck(effectModel) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, -1, 2);
    }

    if (system->current_turn == system->total_turns) {
        MBDlgWinExec(dlgWin, mb6_ShopLastTurnMes[shopIdx]);
        goto end;
    }
    if (MBItemFindEmpty(system->current_player_index) == -1) {
        MBDlgWinExec(dlgWin, mb6_ShopBagFullMes[shopIdx]);
        goto end;
    }
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(dlgWin, mb6_ShopNoCoinMes[shopIdx]);
        goto end;
    }

itemSelect:
    MBDlgWinCreate(dlgWin, mb6_ShopEnterMes[shopIdx]);
    choice = MB6_ComShopEnterChoice();
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 0:

        restart:
            i = BoardGetTurnTier(-1);
            row = mb6_ShopListNoTbl[shopIdx][i][BoardPlayerRankCalc(system->current_player_index)];
            count = 0;
            for (j = 0; j < 7; j++) {
                if (mb6ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (mb6ev_ShopItemList[shopIdx][row][j] >= 6) {
                    break;
                }
                enabled[j] = 1;
                count++;
            }
            i = 0;
            for (; j < 7; j++, i++) {
                enabled[j] = 1;
                itemFlags[i][0] = 0;
                if (mb6ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (D_80100F94_shared_board[mb6ev_ShopItemList[shopIdx][row][j]] >
                    GwPlayer[system->current_player_index].coin) {
                    enabled[j] = 0;
                    itemFlags[i][0] = 1;
                }
                itemFlags[i][1] = 0;
                count++;
            }
            for (; j < 9; j++) {
                enabled[j] = 1;
            }

            MBDlgWinInsertCreate(dlgWin, mb6_ShopListMes[row][slot = shopIdx], (s32)itemFlags[0],
                                 (s32)itemFlags[1], (s32)itemFlags[2], (s32)itemFlags[3], (s32)itemFlags[4]);
            func_800ECAA8_shared_board(0);
            mb6ev_ShopCurShop = slot;
            mb6ev_ShopCurList = row;
            mb6ev_ShopItemEnabled = enabled;
            sel = MB6_ComShopItemChoice(enabled);
            MBDlgWinClose();
            MBDlgWinKill();

            if (sel == count) {
                mbItemBtnF = 0;
                MBItemSelNoClear();
                MBItemDescExec(system->current_player_index);
                mbItemBtnF = 1;
                goto restart;
            }
            if (sel == count + 1 || sel == -1) {
                goto itemSelect;
            }

            playerObj = player->player_obj;
            i = shopIdx;
            shopTable = mb6ev_ShopItemList;
            shopItems = shopTable[i];
            itemPtr = (s8 *)(row * 7);
            itemPtr += (s32)shopItems;
            itemPtr += sel;
            MBCoinChangeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            MBCoinTakeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            HuPrcSleep(30);

            if (*itemPtr == 0x13) {
                item = i + 0x13;
            } else {
                GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] =
                    mb6ev_ShopItemList[shopIdx][row][sel];
                item = mb6ev_ShopItemList[shopIdx][row][sel];
            }

            grp = HuSprGrpCreate(1, 5);
            i = 0;
            data = DataRead(D_8010197C_shared_board[item]);
            spriteId = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(grp, 0, spriteId, 0);
            HuSprPriSet(grp, 0, 0xA);
            HuSprAnmModeSet(grp, 0, 0);
            HuSprAttrSet(grp, 0, 0x180C);
            HuSprPosSet(grp, 0, 0xA0, 0x5A);
            HuSprAlphaSet(grp, 0, 0);
            MBVecForwardSet(&shopDir);
            MBVecTurnCreate(&player->player_obj->rot, &shopDir, &player->player_obj->rot, 0xA);
            HuAudFXPlay(0x19);
            for (; i < 10; i++) {
                HuSprAlphaSet(grp, 0, i * 25);
                HuPrcVSleep();
            }
            HuSprAlphaSet(grp, 0, 0x100);

            if (mb6ev_ShopItemList[shopIdx][row][sel] == 0x13) {
                while (MBItemFindEmpty(system->current_player_index) != -1) {
                    row2 = mb6_ShopRandomListNoTbl[shopIdx][BoardGetTurnTier(-1)]
                                                [BoardPlayerRankCalc(system->current_player_index)];
                    randVal = MBRand(100.0f);
                    for (i = 0; i < 10; i++) {
                        if (randVal < mb6_ShopRandomPctTbl[shopIdx][row2][i]) {
                            break;
                        }
                    }
                    item = mb6_ShopRandomItemTbl[shopIdx][i];

                    if (camMasu != -1) {
                        helpWin = MBHelpWinCreate(0x15, 0xA0, 1);
                    } else {
                        playerObj->flags |= 0x10;
                        helpWin = MBHelpWinCreate(0x15, 0xA0, 0);
                    }
                    timer = 30;

                    if ((*(u16 *)((u8 *)D_800C9520_main + (GwPlayer[system->current_player_index].pad << 1)) & 0x8000) == 0) {
                        row = (s32)D_800C9520_main;
                        while (1) {
                            if (MBPlayerComCheck(-1) != 0) {
                                timer--;
                                if (timer == -1) {
                                    break;
                                }
                            }
                            HuPrcVSleep();
                            if (((u16 *)row)[GwPlayer[system->current_player_index].pad] & 0x8000) {
                                break;
                            }
                        }
                    }
                    MBHelpWinKill(helpWin);

                    MBPlayerMotionSet(system->current_player_index, 2, 0);
                    MBModelJumpSet(playerObj, 2.0f, -0.3f);
                    HuPrcSleep(5);
                    prc = omAddPrcObj(MB6Ev_ShopItemSprBounce, 0x4002, 0, 0);
                    prc->user_data = (void *)grp;
                    MBModelJumpWait(playerObj);
                    MBPlayerMotionSet(-1, -1, 2);

                    grp2 = HuSprGrpCreate(1, 5);
                    i = 0;
                    data = DataRead(D_8010197C_shared_board[item]);
                    spriteId2 = HuSprResRead(data);
                    DataClose(data);
                    HuSprResSet(grp2, 0, spriteId2, 0);
                    HuSprPriSet(grp2, 0, 0xB);
                    HuSprAnmModeSet(grp2, 0, 0);
                    HuSprAttrSet(grp2, 0, 0x1000);
                    HuSprPosSet(grp2, 0, 0xA0, 0x5A);
                    HuSprAlphaSet(grp2, 0, 0);
                    MBVecForwardSet(&shopDir);
                    MBVecTurnCreate(&player->player_obj->rot, &shopDir, &player->player_obj->rot, 0xA);

                    sprY = 0x5A;
                    scale = 0.0f;
                    do {
                        HuSprPosSet(grp2, 0, 0xA0, sprY);
                        HuSprAlphaSet(grp2, 0, i * 25);
                        HuSprScaleSet(grp2, 0, scale, scale);
                        i++;
                        HuPrcVSleep();
                        sprY -= 3;
                        scale += 0.1f;
                    } while (i < 10);
                    HuSprScaleSet(grp2, 0, 1.0f, 1.0f);
                    HuSprAlphaSet(grp2, 0, 0x100);
                    HuPrcSleep(10);
                    GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] = item;
                    HuSprGrpKill(grp2);
                    HuSprKill(spriteId2);
                }
                if (camMasu == -1) {
                    playerObj->flags &= ~0x10;
                }
            }

            HuPrcSleep(5);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            CharFXPlayPlayer(0x274, system->current_player_index);
            HuPrcSleep(20);
            HuPrcVSleep();
            MBPlayerMotionShiftSet(-1, -1, 0, 5, 2);
            HuPrcSleep(10);
            HuSprGrpKill(grp);
            HuSprKill(spriteId);
            break;
        case 1:
            MBDlgWinExec(dlgWin, mb6_ShopLeaveMes[shopIdx]);
            break;
        case 2:
            if (camMasu == -1) {
                MB6_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB6_MapScroll();
            }
            goto itemSelect;
    }

end:
    if (camMasu != -1) {
        HuAudFXPlay(0x115);
        MBMotionSet(model, -1, 4);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 50.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        angle = 90.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 0.0f;
        for (; scaleLimit < angle; angle -= scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = 0;
        model->scale.x = 0;
        model->scale.z = 0;
        MBModelKill(model);
        MBModelKill(effectModel);
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcSleep(10);
}

// Fades a model in.
void MB6Ev_TeresaFadeIn(Object *obj) {
    s32 i;

    MBModelDispOn(obj);
    for (i = 0; i < 0x100; i += 0xC) {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], i);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0xFF);
    Hu3DModelTPLvlSet(obj->omObj2->model[0], 0xFF);
}

// Fades a model out and hides it.
void MB6Ev_TeresaFadeOut(Object *obj) {
    s32 i;

    for (i = 0xFF; i >= 0; i -= 0xC) {
        Hu3DModelTPLvlSet(obj->omObj1->model[0], i);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], i);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(obj->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(obj->omObj2->model[0], 0);
    MBModelDispOff(obj);
}

// Boo takes a star from the player, unless a Boo Repellent stops it. Returns 1 if taken.
s32 MB6Ev_TeresaStarSteal(s32 playerIndex) {
    s32 blockedF = 0;
    s16 grp;
    void *data;
    s16 spriteId;
    s32 i;
    s32 duration;
    Process *process;

    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, mb6ev_TeresaSprPos[playerIndex].x,
                        mb6ev_TeresaSprPos[playerIndex].y);
    HuSprAlphaSet(grp, 0, 0);
    HuAudFXPlay(0x134);

    for (i = 0; i < 0x11; i++) {
        HuSprPosSet(grp, 0,
                            (i * mb6ev_TeresaSprDir[playerIndex].x) +
                                mb6ev_TeresaSprPos[playerIndex].x,
                            (i * mb6ev_TeresaSprDir[playerIndex].y) +
                                mb6ev_TeresaSprPos[playerIndex].y);
        HuSprAlphaSet(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprAlphaSet(grp, 0, 0xFF);

    if (MBItemFind(playerIndex, 0xC) != -1) {
        blockedF = 1;
        process = omAddPrcObj(MB6_BooRepellentUse, 0x4002, 0, 0);
        process->user_data = (void *)playerIndex;
    }

    if (!blockedF) {
        GwPlayer[playerIndex].star--;
    }
    MBPlayerVibrate(playerIndex, 5);
    HuAudFXPlay(0x257);

    duration = blockedF ? 0x78 : 0x1E;
    for (i = 0; i < duration; i++) {
        HuSprPosSet(grp, 0,
                            (mb6ev_TeresaSprDir[playerIndex].x * 16.0f) +
                                mb6ev_TeresaSprPos[playerIndex].x,
                            (mb6ev_TeresaSprDir[playerIndex].y * 16.0f) +
                                mb6ev_TeresaSprPos[playerIndex].y +
                                (sindf(i * 90) * 4.0f));
        HuPrcVSleep();
    }

    for (i = 0x10; i >= 0; i--) {
        HuSprPosSet(grp, 0,
                            (i * mb6ev_TeresaSprDir[playerIndex].x) +
                                mb6ev_TeresaSprPos[playerIndex].x,
                            (i * mb6ev_TeresaSprDir[playerIndex].y) +
                                mb6ev_TeresaSprPos[playerIndex].y);
        HuSprAlphaSet(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    return !blockedF;
}

// Process: closes the message window and removes it.
void MB6Ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// The coin tug of war: the victim taps A to save coins. Returns the coins lost, -1 for all, or -2 if blocked.
s32 MB6Ev_TeresaSteal(s32 playerIndex) {
    s32 blockedF;
    s16 grp;
    void *data;
    s16 spriteId;
    s16 playerGrp;
    s16 playerSpriteId;
    s32 i;
    s32 state;
    s32 ret;
    s16 delay;
    s32 angle;
    s32 presses;
    void *vib;
    Process *process;

    blockedF = 0;
    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, mb6ev_TeresaSprPos[playerIndex].x,
                        mb6ev_TeresaSprPos[playerIndex].y);
    HuSprAlphaSet(grp, 0, 0);

    {
        playerGrp = HuSprGrpCreate(1, 5);
        ret = 0;
        data = DataRead(D_80101040_shared_board[GwPlayer[playerIndex].chr]);
        playerSpriteId = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(playerGrp, 0, playerSpriteId, 0);
        HuSprPriSet(playerGrp, 0, 0xA);
        HuSprAnmModeSet(playerGrp, 0, 1);
        if (playerIndex & 1) {
            HuSprAttrSet(playerGrp, 0, 0x1001);
        } else {
            HuSprAttrSet(playerGrp, 0, 0x1000);
        }
        if (MBItemFind(playerIndex, 0xC) != -1) {
            HuSprAttrSet(playerGrp, 0, 0x8000);
        }
        HuSprPosSet(playerGrp, 0,
                            mb6ev_TeresaSprPos[playerIndex].x -
                                (mb6ev_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                            mb6ev_TeresaSprPos[playerIndex].y +
                                (mb6ev_TeresaSprDir[playerIndex].y * 16.0f));
        HuSprAlphaSet(playerGrp, 0, 0);
        HuAudFXPlay(0x133);

        for (i = 0; i < 0x11; i++) {
            HuSprPosSet(grp, 0,
                                (i * mb6ev_TeresaSprDir[playerIndex].x) +
                                    mb6ev_TeresaSprPos[playerIndex].x,
                                (i * mb6ev_TeresaSprDir[playerIndex].y) +
                                    mb6ev_TeresaSprPos[playerIndex].y);
            HuSprAlphaSet(grp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
        HuSprAlphaSet(grp, 0, 0xFF);
        HuSprAlphaSet(playerGrp, 0, 0xFF);

        MBWinInsertOpen(MBItemFind(playerIndex, 0xC) == -1 ? 0x620E : 0x620F,
                        (char *)mbCharNameMesTbl[GwPlayer[playerIndex].chr], 0, 0, 0, 0);
        MBPlayerVibrate(playerIndex, 2);
        MBWinWaitForPlayer(playerIndex);
        if (MBItemFind(playerIndex, 0xC) != -1) {
            omAddPrcObj(MB6Ev_MesWinCloseProc, 0x1000, 0, 0);
            HuPrcSleep(0x14);
        }

        presses = 0;
        state = 0;
        if (MBItemFind(playerIndex, 0xC) != -1) {
            presses = 1;
            blockedF = 1;
            process = omAddPrcObj(MB6_BooRepellentUse, 0x4002, 0, 0);
            process->user_data = (void *)playerIndex;
        }
        HuAudFXPlay(0x133);
        vib = MBPlayerVibrateObjCreate(playerIndex, 3, 5);
        delay = MBRand(10.0f) + 1;
        i = 0;
        angle = 0;

        for (; i < 0x78; i++, delay--) {
            if (delay == 0) {
                HuAudFXPlay(0x257);
                delay = MBRand(15.0f) + 0x1E;
            }
            state -= !(state < 2);
            if (state == 0) {
                HuSprPosSet(
                    grp, 0,
                    (mb6ev_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb6ev_TeresaSprPos[playerIndex].x,
                    (mb6ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb6ev_TeresaSprPos[playerIndex].y + (sindf(i * 90) * 2.0f));
            } else if (state == 9) {
                HuSprPosSet(
                    grp, 0,
                    (mb6ev_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb6ev_TeresaSprPos[playerIndex].x + (sindf(angle * 90) * 2.0f),
                    (mb6ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb6ev_TeresaSprPos[playerIndex].y);
                HuSprPosSet(
                    playerGrp, 0,
                    mb6ev_TeresaSprPos[playerIndex].x - 8.0f +
                        (sindf(angle * 90) * 2.0f),
                    (mb6ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb6ev_TeresaSprPos[playerIndex].y);
                angle++;
            }

            if (GwPlayer[playerIndex].stat & 1) {
                if (state == 0) {
                    goto tryInput;
                } else {
                    if (GwPlayer[playerIndex].cpu_difficulty == 0) {
                        if ((6 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 1) {
                        if ((7 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 2) {
                        if ((8 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if ((9 - MBRand(2.0f)) >= state) {
                        goto tryInput;
                    }
                }
            } else if (D_800C9520_main[GwPlayer[playerIndex].pad] & 0x8000) {
            tryInput:
                if (!blockedF) {
                    presses++;
                    state = 10;
                    if (!ret) {
                        HuSprAnmSet(playerGrp, 0, 1, 0);
                        HuSprAnmModeSet(playerGrp, 0, 1);
                        ret = 1;
                        HuSprPosSet(
                            playerGrp, 0, mb6ev_TeresaSprPos[playerIndex].x - 8.0f,
                            (mb6ev_TeresaSprDir[playerIndex].y * 16.0f) +
                                mb6ev_TeresaSprPos[playerIndex].y);
                    }
                }
            }
            if ((state == 0) && (ret == 1)) {
                HuSprAnmSet(playerGrp, 0, 0, 0);
                HuSprAnmModeSet(playerGrp, 0, 1);
                ret = 0;
                HuSprPosSet(
                    playerGrp, 0,
                    mb6ev_TeresaSprPos[playerIndex].x -
                        (mb6ev_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                    (mb6ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb6ev_TeresaSprPos[playerIndex].y);
            }
            HuPrcVSleep();
        }
    }

    MBPlayerVibrateObjKill(vib);
    if (!blockedF) {
        omAddPrcObj(MB6Ev_MesWinCloseProc, 0x1000, 0, 0);
    }

    if (presses == 0) {
        for (i = 0x10; i >= 0; i -= 2) {
            HuSprPosSet(grp, 0,
                                (i * mb6ev_TeresaSprDir[playerIndex].x) +
                                    mb6ev_TeresaSprPos[playerIndex].x,
                                (i * mb6ev_TeresaSprDir[playerIndex].y) +
                                    mb6ev_TeresaSprPos[playerIndex].y);
            HuSprAlphaSet(grp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 0x10; i >= -0x10; i -= 2) {
            HuSprPosSet(grp, 0,
                                (i * mb6ev_TeresaSprDir[playerIndex].x) +
                                    mb6ev_TeresaSprPos[playerIndex].x,
                                (i * mb6ev_TeresaSprDir[playerIndex].y) +
                                    mb6ev_TeresaSprPos[playerIndex].y);
            HuSprPosSet(playerGrp, 0,
                                ((i - 0x10) * mb6ev_TeresaSprDir[playerIndex].x) +
                                    mb6ev_TeresaSprPos[playerIndex].x - 8.0f,
                                (i * mb6ev_TeresaSprDir[playerIndex].y) +
                                    mb6ev_TeresaSprPos[playerIndex].y);
            if (blockedF) {
                i -= 2;
            }
            HuPrcVSleep();
        }
        HuSprAnmSet(playerGrp, 0, 0, 0);
        HuSprAnmModeSet(playerGrp, 0, 1);
        for (i = 0x10; i >= 0; i -= 2) {
            HuSprAlphaSet(grp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    HuSprGrpKill(playerGrp);
    HuSprKill(playerSpriteId);

    ret = -2;
    if (!blockedF) {
        for (i = 0; i < ARRAY_COUNTU(mb6ev_TeresaCoinByTurn); i++) {
            if ((GwSystem.current_turn >= mb6ev_TeresaCoinByTurn[i][0]) &&
                (GwSystem.current_turn <= mb6ev_TeresaCoinByTurn[i][1])) {
                break;
            }
        }
        ret = mb6ev_TeresaCoinByTurn[i][2];
        for (i = 0; i < ARRAY_COUNTU(mb6ev_TeresaCoinCutByPress); i++) {
            if ((presses >= mb6ev_TeresaCoinCutByPress[i][0]) &&
                (presses <= mb6ev_TeresaCoinCutByPress[i][1])) {
                break;
            }
        }
        ret -= mb6ev_TeresaCoinCutByPress[i][2];
        if (ret >= GwPlayer[playerIndex].coin) {
            ret = -1;
        }
    }
    return ret;
}

const ChanceTable mb6ev_RouletteComPctHit = { { 50, 70, 90, 100 } };

const ChanceTable mb6ev_RouletteComPct = { { 10, 7, 3, 0 } };

const ChanceTable mb6ev_RouletteLinkTbl = { { 4, 3, 2, 5 } };

const ChanceTable mb6ev_RouletteLinkIdxTbl = { { 0, 0, 13, 0 } };

const char mb6_BombAnimName[] = "%d";

// Process for one spinning coin rising into the object in its user data.
void MB6Ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb6ev_TeresaCoinModel);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (1) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one coin effect.
void MB6Ev_TeresaCoinCreate(s32 teresa) {
    Process *process = omAddPrcObj(MB6Ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = (void *)teresa;
}

// The Boo event: choose coins (5) or a star (50) and whom to steal from.
void MB6Ev_Teresa(void) {
    char inserts[4][16];
    u8 choices[8];
    Vec direction;
    s32 rankedPlayers[3];
    Object *model = NULL;
    SpaceData *space;
    Vec *spaceCoords;
    GW_PLAYER *player;
    GW_SYSTEM *sys;
    Process *process;
    void *coinEffect;
    s32 resultAmount;
    s32 selectedByCpu;
    s16 target;
    s32 menuResult;
    s32 playerChoice;
    s32 rank;
    s32 count;
    s32 i;
    s32 j;
    s32 amountDifference;
    s16 spaceId;
    f32 angle;
    f32 scale;
    f32 rate;
    f32 teresaHeight;
    Object *teresaMdl;
    s32 linkedF;
    s32 estimatedAmount;
    s16 camMasu;
    s16 menu;
    s32 cameraSet;

    resultAmount = 0;
    estimatedAmount = resultAmount;
    MBMasuCurGet();
    sys = &GwSystem;
    player = MBPlayerGet(-1);
    cameraSet = MBDiceNumberKill(sys->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    menu = 0;
    spaceId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    if (spaceId != 0x7F) {
        linkedF = -1;
        camMasu = -1;
        teresaMdl = MBModelLinkCreate(mb6_TeresaModelBase);
        MBModelDispOff(teresaMdl);
        teresaHeight = 30.0f;
        teresaMdl->velocity.x = teresaHeight;
        space = MBMasuGet(spaceId);
        HuVecCopyXYZ(&teresaMdl->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
    } else {
        linkedF = 0;
        camMasu = 0x80;
        space = MBMasuGet(0x80);
        teresaMdl = mb6_TeresaModel[0];
        HuAudFXPlay(0x125);
        model = MBModelCreate(0x33, NULL);
        if (mb6_TeresaMirrorF[sys->current_board_index] != 0) {
            Hu3DModelFaceReverse(model->omObj1->model[0]);
        }
        Hu3DModelRemakeStatic(model->omObj1->model[0]);
        MBModelTempAllocFree(model);
        spaceCoords = &space->coords;
        HuVecSubtract(&direction, &MBMasuGet(spaceId)->coords, spaceCoords);
        MBVecNormalize(&direction);
        HuVecCopy3F(&model->rot, &direction);
        model->scale.y = 0.0f;
        HuVecCopy3F(&model->coords, spaceCoords);
        MBMotionSet(model, -1, 1);
        MBModelDispOn(model);
        scale = 1.0f / sindf(50.0f);
        for (angle = 0.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb6_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (; angle > 50.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb6_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 1.0f;
        model->scale.x = 1.0f;
        model->scale.z = 1.0f;
        if (mb6_TeresaMirrorF[sys->current_board_index] != 0) {
            model->scale.x = -1.0f;
        }
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x257);
    MB6Ev_TeresaFadeIn(teresaMdl);
    space = MBMasuGet(spaceId);
    spaceId = camMasu;
    if (spaceId != -1) {
        MBDDebugComboKill(teresaMdl, &space->coords, 5);
        MBPlayerTurnMasu(-1, 5, spaceId);
        HuPrcSleep(5);
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
    }

    if (GwPlayer[sys->current_player_index].coin < 5) {
        MBDlgWinExec(7, 0x6201);
        goto finishMenu;
    }

restartMenu:
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index &&
            (GwPlayer[i].coin != 0 || GwPlayer[i].star != 0)) {
            break;
        }
    }
    if (i >= 4) {
        MBDlgWinExec(7, 0x6202);
        goto finishMenu;
    }
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].coin != 0) {
            break;
        }
    }
    if (i == 4) {
        inserts[0][0] = 1;
        choices[0] = 0;
    } else {
        inserts[0][0] = 8;
        choices[0] = 1;
    }
    inserts[0][1] = 0;
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i == 4) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].coin < 50) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].star < 99) {
        goto starChoiceAvailable;
    }

starChoiceUnavailable: {
    inserts[1][0] = 1;
    choices[1] = 0;
    goto starChoiceDone;
}

starChoiceAvailable: {
    inserts[1][0] = 8;
    choices[1] = 1;
}

starChoiceDone:
    inserts[1][1] = 0;
    choices[3] = 1;
    choices[2] = 1;
    MBDlgWinInsertCreate(7, 0x6200, (s32)inserts[0], (s32)inserts[1], 0, 0, 0);
    menuResult = MB6_ComTeresaTypeChoice(choices);
    menu = menuResult;
    MBDlgWinClose();
    MBDlgWinKill();
    switch ((s16)menuResult) {
        case 0:
        case 1:
            goto selectPlayer;
        case 2:
            goto menuResultTwo;
        case 3:
            goto menuResultThree;
        default:
            goto finishMenu;
    }

selectPlayer:
    i = 0;
    j = 0;
    while (i < 4) {
        if (i == sys->current_player_index) {
            choices[j] = 0;
            inserts[j][0] = 1;
        } else if (menu == 0) {
            if (GwPlayer[i].coin == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        } else {
            if (GwPlayer[i].star == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        }
        func_800E2260_shared_board(i, &inserts[j][1]);
        i++;
        j++;
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(7, 0x5C02, (s32)inserts[0], (s32)inserts[1], (s32)inserts[2], (s32)inserts[3], 0);
    playerChoice = MB6_ComTeresaPlayerChoice(choices);
    target = playerChoice;
    MBDlgWinClose();
    selectedByCpu = 0;
    MBDlgWinKill();
    switch ((s16)playerChoice) {
        case -1:
            goto restartMenu;
        case 4:
            goto selectCpuPlayer;
        case 5:
            if (linkedF == -1) {
                MB6_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB6_MapScroll();
            }
            goto selectPlayer;
        default:
            goto playerSelected;
    }

selectCpuPlayer: {
    i = 0;
    count = 0;
    while (i < 4) {
        for (j = 0; j < 4; j++) {
            if (i == BoardPlayerRankCalc(j) && sys->current_player_index != j) {
                rankedPlayers[count++] = j;
            }
        }
        i++;
    }
    rank = MBRand(100.0f);
    for (i = 0; i < 3; i++) {
        if (rank < mb6_TeresaComRankPct[i]) {
            break;
        }
    }
    if (menu != 0) {
        while (GwPlayer[rankedPlayers[i]].star == 0 || rankedPlayers[i] == sys->current_player_index) {
            i--;
        }
    } else {
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
        i = 2;
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
    }
    target = rankedPlayers[i];
    selectedByCpu = 1;
}

playerSelected:
    if (menu == 0) {
        MBCoinChangeCreate(sys->current_player_index, -5);
        MBCoinTakeCreate(sys->current_player_index, -5);
    } else {
        MBCoinChangeCreate(sys->current_player_index, -50);
        MBCoinTakeCreate(sys->current_player_index, -50);
    }
    HuPrcSleep(30);
    if (menu == 1) {
        if (selectedByCpu != 0) {
            MBDlgWinExec(7, 0x6206);
        }
    } else {
        for (i = 0; (u32)i < 6; i++) {
            if (GwSystem.current_turn >= mb6ev_TeresaCoinByTurn[i][0] &&
                GwSystem.current_turn <= mb6ev_TeresaCoinByTurn[i][1]) {
                break;
            }
        }
        estimatedAmount = mb6ev_TeresaCoinByTurn[i][2];
        if (selectedByCpu == 0) {
            MBDlgWinExec(7, MBRand(6.0f) + 0x6207);
        } else {
            MBDlgWinExec(7, 0x620D);
        }
    }
    MB6Ev_TeresaFadeOut(teresaMdl);
    if (menu == 0) {
        resultAmount = MB6Ev_TeresaSteal(target);
        MB6Ev_TeresaFadeIn(teresaMdl);
        if (resultAmount != -2) {
            if (resultAmount == -1) {
                resultAmount = GwPlayer[target].coin;
                sprintf(inserts[0], mb6_BombAnimName, resultAmount);
                MBDlgWinInsertCreate(7, 0x6214, (s32)inserts[0], 0, 0, 0, 0);
            } else {
                sprintf(inserts[0], mb6_BombAnimName, resultAmount);
                amountDifference = estimatedAmount - resultAmount;
                for (i = 0; i < 4; i++) {
                    if (amountDifference >= mb6_TeresaResultTbl[i]) {
                        break;
                    }
                }
                MBDlgWinInsertCreate(7, i + 0x6210, (s32)inserts[0], 0, 0, 0, 0);
            }
            MBDlgWinClose();
            MBDlgWinKill();
        }
        if (resultAmount != -2) {
            mbItemBtnF = 0;
            rate = (f32)resultAmount / 90.0f;
            angle = 0.0f;
            mb6ev_TeresaCoinModel = MBModelCreate(0x19, NULL);
            MBModelTempAllocFree(mb6ev_TeresaCoinModel);
            MBModelDispOff(mb6ev_TeresaCoinModel);
            coinEffect = MBPlayerVibrateObjCreate(target, 3, 5);
            while (resultAmount != 0) {
                angle += rate;
                if (angle >= 1.0f) {
                    angle -= 1.0f;
                    MB6Ev_TeresaCoinCreate((s32)teresaMdl);
                    MBCoinTakeCreate(sys->current_player_index, 1);
                    MBCoinTakeCreateSound(target, -1, 0);
                    resultAmount--;
                }
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(coinEffect);
            HuPrcSleep(20);
            MBModelKill(mb6ev_TeresaCoinModel);
            MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            CharFXPlayPlayer(0x274, sys->current_player_index);
            HuPrcSleep(45);
            mbItemBtnF = 1;
            goto outcomeDone;
        }
    } else {
        i = MB6Ev_TeresaStarSteal(target);
        MB6Ev_TeresaFadeIn(teresaMdl);
        if (i != 0) {
            MBDlgWinExec(7, 0x6205);
            mb6ev_StarStolenF = 1;
            MB6Ev_StarGetStart(teresaMdl);
            mb6ev_StarStolenF = 0;
            goto outcomeDone;
        } else {
            resultAmount = -2;
        }
    }

outcomeDone:
    if (linkedF == -1) {
        HuPrcSleep(20);
        MBPlayerMotionSet(-1, -1, 2);
    }
    if (resultAmount == -2) {
        HuPrcSleep(30);
        MBDlgWinExec(7, 0x6215);
    }
    goto finishMenu;

menuResultTwo:
    MB6Ev_TeresaFadeOut(teresaMdl);
    MBDlgWinExec(7, 0x6203);
    goto finishMenu;

menuResultThree:
    if (linkedF == -1) {
        MB6_MapScrollCancel();
        D_800CB99C_main = 1;
        omAllPause();
    } else {
        MB6_MapScroll();
    }
    goto restartMenu;

finishMenu:
    if (menu != 2) {
        MB6Ev_TeresaFadeOut(teresaMdl);
    }
    MBVecForwardSet(&teresaMdl->rot);
    if (linkedF == -1) {
        MBModelKill(teresaMdl);
    }
    if (camMasu != -1) {
        HuAudFXPlay(0x126);
        MBMotionSet(model, -1, 4);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
        scale = 1.0f / sindf(50.0f);
        for (angle = 50.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb6_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (angle = 90.0f; angle > 0.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb6_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 0.0f;
        model->scale.x = 0.0f;
        model->scale.z = 0.0f;
        MBModelKill(model);
    }
    if (cameraSet != 0) {
        MBDiceNumberDisp(sys->current_player_index);
    }
    if (linkedF != -1) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }
    MB6Ev_TeresaEnd();
}

// Event: closes the first gate.
void MB6_GateClose0(void) {
    MB6_GateClose(0);
}

// Event: closes the second gate.
void MB6_GateClose1(void) {
    MB6_GateClose(1);
}

// Creates a sparkle that drifts by `vel`, grows by `grow` and fades by `fade` each frame.
omObjData *MB6_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killF, Vec *vel, s32 type) {
    omObjData *obj;
    SparkleWork *data;
    Object *model;

    obj = omAddObj(0x1F4, 0, 0, -1, MB6_SparkleUpdate);
    data = obj->data = HuMemAllocTag(0x20, 0x7918);
    data->alpha = 255.0f;
    data->grow = grow;
    data->fade = fade;
    HuVecCopy3F(&data->vel, vel);
    if (type != 0) {
        model = MBModelFileCreate(0x1301F8, 0, 1.0f, 0, 0);
    } else {
        model = MBModelFileCreate(0x1301F7, 0, 1.0f, 0, 0);
    }
    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    model->coords.x = pos->x;
    model->coords.y = pos->y;
    model->coords.z = pos->z;
    Hu3DModelColorChangeInit(model->omObj1->model[0]);
    Hu3DModelTPLvlSet(model->omObj1->model[0], 0xFF);
    data->model = model;
    data->killF = killF;
    return obj;
}

// Moves, grows and fades one sparkle.
void MB6_SparkleUpdate(omObjData *obj) {
    SparkleWork *data = obj->data;
    Object *model = data->model;
    f32 scale;
    f32 alpha;

    HuVecAdd(&model->coords, &model->coords, &data->vel);
    scale = model->scale.z + data->grow;
    model->scale.z = scale;
    model->scale.y = scale;
    model->scale.x = scale;
    alpha = data->alpha - data->fade;
    data->alpha = alpha;
    if (alpha < 0.0f) {
        data->alpha = 0.0f;
        if (data->killF != 0) {
            MBModelKill(data->model);
            omDelObj(obj);
            return;
        }
        omSetStatBit(obj, 8);
    }
    Hu3DModelTPLvlSet(model->omObj1->model[0], (u8)data->alpha);
}

// Magic lamp: carries the player to the star space. Never returns.
void MB6Ev_ItemMajinLamp(void) {
    Vec pos;
    s8 link;
    s8 index;
    GW_PLAYER *player;
    Object *lamp;
    UnkVibrateProcess *vib;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    MB6Ev_ItemUseStart();
    lamp = MBModelCreate(0x24, NULL);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x127);
    HuAudSubSeqVolFadeOut(0xB4);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 4, 5);

    angle = 0xB4;
    i = 0;
    while (angle < 0x438) {
        Vec particleDir[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB6_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir[(i / 2) & 7], 0);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    MBMasuLinkFind(
        mb6ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
    player->clink = link;
    player->cidx = index;
    player->nlink = link;
    player->nidx = index + 1;
    player->blink = link;
    player->bidx = index - 1;
    player->rev &= ~FLAG_REV;
    func_800FC9E0_shared_board();
    HuAudFXPlay(0x128);
    omAllResume();

    while (1) {
        Vec particleDir2[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB6_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2[(i / 2) & 7], 0);
        }
        i++;
        HuPrcVSleep();
        angle += 0x14;
        if (angle == 0x500) {
            HuSndMusPause(0);
        }
    }
}

// Runs the star space event after the magic lamp.
void MB6Ev_ItemMajinLampStar(void) {
    s16 ret;

    D_800A12D0_main = 1;
    MBMasuEventCall(mb6ev_StarMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]], 1);
    D_800A12D0_main = 0;
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(-1);
    }
}

// Warp Block: swaps places with a random player and runs the new space's event.
void MB6Ev_ItemWarpBlock(void) {
    s32 currentPlayerIndex;
    GW_PLAYER *player;
    s16 playerIndex;
    s16 spaceIndex;
    s16 fxId;
    s16 ret;

    currentPlayerIndex = GwSystem.current_player_index;
    player = MBPlayerGet(CUR_PLAYER);
    MB6Ev_ItemUseStart();
    MBDiceBlockKill(currentPlayerIndex);
    MBPlayerVibrate(CUR_PLAYER, 3);
    GWBoardFlagSet(0x11);
    MBDiceBlockCreate(currentPlayerIndex);
    playerIndex = func_800EF0D8_shared_board(1);
    omAllResume();
    MBHelpBoardKill();
    HuPrcSleep(5);
    HuPrcSleep(25);
    MBPlayerMotionSet(currentPlayerIndex, 2, 0);
    MBModelJumpSet(GwPlayer[currentPlayerIndex].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    MBDiceBlockHit(currentPlayerIndex);
    MBPlayerMotionShiftSet(currentPlayerIndex, CUR_PLAYER, 0, 10, 2);
    HuPrcSleep(20);
    MBItemWarpBlockSwapInit();
    MBItemWarpBlockSwapPlayerSet(playerIndex);
    MBItemWarpBlockSwapCreate();
    GWBoardFlagClear(0x11);
    fxId = MBDiceBlockCreate(currentPlayerIndex);
    HuAudFXStop(fxId);
    MBDiceBlockHide(currentPlayerIndex);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    MBDiceValSet(currentPlayerIndex, CUR_PLAYER);
    spaceIndex = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    MBMasuCurSet(spaceIndex);
    MBMasuEventCall(spaceIndex, 1);
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(CUR_PLAYER);
    }
    MBDiceSoundStart(currentPlayerIndex);
}

// Process that slides a sprite and the item icon from one point to another.
void MB6Ev_ItemMove(void) {
    Process *process = HuPrcCurrentGet();
    WarpBlockSwapWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            HuSprPosSet(work->spriteGroup, 0,
                                work->startX + (deltaX * i), work->startY + (deltaY * i));
        }

        MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                           spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        HuSprPosSet(work->spriteGroup, 0, work->endX, work->endY);
    }

    MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                       work->endX + spriteX - work->startX,
                       work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

// Starts that slide. A duration of -1 means 25 frames.
Process *MB6Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY,
                                  s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(MB6Ev_ItemMove, 0x4002, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;
    if (duration == -1) {
        duration = 25;
    }
    work->duration = duration;
    work->spriteGroup = spriteGroup;
    return process;
}

// Mushroom: the item flies to the player and fades into them.
void MB6Ev_ItemKinoko(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB6Ev_ItemMoveCreate(
                                mbItemCursorGrpId, position[0], position[1],
                                mb6ev_ItemUsePos[system->current_player_index].x,
                                mb6ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        MBStatusItemOfsApply(system->current_player_index,
                             MBItemSelNoGet(), 0, 2.0f);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    MBPlayerMotionSet(-1, 5, 0);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(50);
    MBPlayerMotionSet(-1, -1, 2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item cursor from the menu to the player and fades it out.
void MB6Ev_ItemUseStart(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    MB6Ev_ItemMoveCreate(
        mbItemCursorGrpId, position[0], position[1],
        mb6ev_ItemStartPos[system->current_player_index].x,
        mb6ev_ItemStartPos[system->current_player_index].y, -1);
    HuPrcSleep(20);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuPrcSleep(2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item cursor to the status panel and fades it out.
void MB6Ev_ItemToStatus(void) {
    f32 position[2];
    s32 targetX;
    s32 targetY;
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusItemSprPosGet(GwSystem.current_player_index,
                                      MBItemSelNoGet(), &position[0], &position[1]);
    MBStatusItemPosGet(-1, MBItemSelNoGet(), &targetX, &targetY);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB6Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                            targetX, targetY, -1));
    HuPrcChildWait();

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Shows the used item rocking, then fading.
void MB6Ev_ItemShake(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;
    s32 j;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB6Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                            mb6ev_ItemUsePos[system->current_player_index].x,
                                            mb6ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    if ((GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 0xB) ||
        (GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 8)) {
        HuAudFXPlay(0x141);
    }

    for (i = 0; i <= 1080; i += 30) {
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
    }

    for (j = 1; j < 10; j++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (j * 25));
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
        i += 30;
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the used item to the player and fades it.
void MB6Ev_ItemPhoneMove(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB6Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                            mb6ev_ItemUsePos[system->current_player_index].x,
                                            mb6ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Slides an item icon to `target`. mode 0 fades out, 1 fades in, 2 plays a sound.
void MB6_ItemSprMove(s32 playerNo, s32 slot, s32 duration, f32 *target, s32 mode) {
    f32 position[2];
    f32 stepX;
    f32 stepY;
    f32 scale;
    s32 i;

    if (mode == 2) {
        HuAudFXPlay(0x145);
    }

    MBStatusItemSprPosGet(playerNo, slot, &position[0], &position[1]);
    stepX = (target[0] - position[0]) / duration;
    stepY = (target[1] - position[1]) / duration;

    for (i = 2; duration != 0; duration--, i++) {
        position[0] += stepX;
        position[1] += stepY;
        MBStatusItemPosSet(playerNo, slot, position[0], position[1]);

        if ((mode == 1) && (i < 11)) {
            MBStatusItemTPLvlSet(playerNo, slot, i * 25);
            scale = i * 0.07f;
            MBStatusItemScaleSet(playerNo, slot, scale + 0.3f,
                                 (f32)((f64)scale + 0.3));
        }
        HuPrcVSleep();
    }

    MBStatusItemPosSet(playerNo, slot, target[0], target[1]);

    if (mode == 0) {
        for (i = 1; i < 10; i++) {
            MBStatusItemTPLvlSet(playerNo, slot, 255 - (i * 25));
            MBStatusItemScaleSet(playerNo, slot, 1.0f - (i * 0.1f), 1.0f - (i * 0.1f));
            HuPrcVSleep();
        }
        MBStatusItemTPLvlSet(playerNo, slot, 0);
    }
}

// Turns the player into Bowser with the Bowser Suit.
void MB6Ev_KSuitStart(void) {
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitCreate();
    MBModelDispOff(D_801011FC_shared_board);
    D_801011FC_shared_board->omObj1->scale.x = 0.0f;
    D_801011FC_shared_board->omObj1->scale.y = 0.0f;
    D_801011FC_shared_board->omObj1->scale.z = 0.0f;
    MBPlayerVibrate(-1, 3);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(D_801011FC_shared_board);

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuPrcSleep(20);
    CharFXPlayPlayer(0x274, GwSystem.current_player_index);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(40);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x3A14);
}

// Takes the Bowser Suit off.
void MB6Ev_KSuitEnd(void) {
    Vec direction;
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&direction);
    MBVecTurnCreate(&player->player_obj->rot, &direction, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
}

// Process for one sprite flying out of the phone, in one of five directions.
void MB6_PhoneEffect(void) {
    s32 index;
    s32 group;
    s32 alpha;
    void *dialog;
    f32 x;
    f32 y;
    f32 angle;

    index = (s32)HuPrcCurrentGet()->user_data;
    dialog = MBPlayerVibrateObjCreate(-1, 1, 5);
    group = HuSprGrpCreate(1, 0);
    HuSprResSet(group, 0, mb6ev_PhoneSprId, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x1000);
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &x, &y);
    x += 20.0f;
    y -= 20.0f;
    HuSprPosSet(group, 0, x, y);
    HuSprColorSet(group, 0, 0xFF, 0xFF, 0);

    alpha = 0xFF;
    angle = (f32)mb6_PhoneEffectAngle[index];
    for (; alpha >= 0; alpha -= 0x14) {
        x += cosdf(angle) * 5.0f;
        y -= sindf(angle) * 5.0f;
        HuSprPosSet(group, 0, x, y);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
    }

    HuSprAlphaSet(group, 0, 0);
    MBPlayerVibrateObjKill(dialog);
    HuSprGrpKill(group);
    omDelPrcObj(0);
}

// Cellular Shopper: choose a shop and buy from it without going there.
void MB6Ev_ItemShopPhone(void) {
    GW_SYSTEM *loc;
    void *data;
    s32 choice;
    Process *process;
    s32 one;

    loc = &GwSystem;
    data = DataRead(0x001301B8);
    mb6ev_PhoneSprId = HuSprResRead(data);
    DataClose(data);
    MB6Ev_ItemPhoneMove();

    while (1) {
        MBDlgWinInsertCreate(-1, 0x3A01, 0, 0, 0, 0, 0);
        choice = MB6Ev_ChoiceGet((s32)mb6_ShopPhoneComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();

        if (choice < 2) {
            if (choice < 0) {
                process = omAddPrcObj(MB6_ItemIconHide, 0, 0, 0);
                omPrcSetStatBit(process, 0x80);
                MB6_MapScrollCancel();
                one = 1;
                D_800CB99C_main = one;
                omAllPause();
                omDelPrcObj(process);
                MBHelpBoardKill();
                continue;
            }
            GwSystem.forceShopHost = choice + 1;
            break;
        }

        process = omAddPrcObj(MB6_ItemIconHide, 0, 0, 0);
        omPrcSetStatBit(process, 0x80);
        MB6_MapScrollCancel();
        one = 1;
        D_800CB99C_main = one;
        omAllPause();
        omDelPrcObj(process);
        MBHelpBoardKill();
        continue;
    }

    {
        s32 i;

        HuPrcSleep(30);
        HuAudFXPlay(0x147);
        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB6_PhoneEffect, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);

        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB6_PhoneEffect, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);
    }

    GwPlayer[loc->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(loc->current_player_index);
    MBStatusItemTPLvlSet(loc->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprKill(mb6ev_PhoneSprId);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (choice != 0) {
        HuAudFXPlay(0x2A0);
    } else if (GwPlayer[loc->current_player_index].coin < 5 ||
               loc->current_turn == loc->total_turns) {
        HuAudFXPlay(0x29A);
    } else {
        HuAudFXPlay(0x298);
    }
    MB6Ev_ShopMasu();
    GwSystem.forceShopHost = 0;
}

// Bowser Phone: sends Bowser to a chosen player.
void MB6Ev_ItemKoopaPhone(void) {
    GW_SYSTEM *loc;
    void *data;
    s32 choice;
    Process *process;
    s32 one;

    loc = &GwSystem;
    data = DataRead(0x001301B8);
    mb6ev_PhoneSprId = HuSprResRead(data);
    DataClose(data);
    MB6Ev_ItemPhoneMove();

    {
        s32 i;

        HuPrcSleep(30);
        HuAudFXPlay(0x147);
        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB6_PhoneEffect, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);

        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB6_PhoneEffect, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);
    }

    HuAudFXPlay(0x29F);
retry:
    MBDlgWinInsertCreate(4, 0x3A0A,
                         mbCharNameMesTbl[GwPlayer[0].chr],
                         mbCharNameMesTbl[GwPlayer[1].chr],
                         mbCharNameMesTbl[GwPlayer[2].chr],
                         mbCharNameMesTbl[GwPlayer[3].chr], 0);
    if (GwPlayer[loc->current_player_index].coin != 0) {
        choice = MB6Ev_ChoiceGet(1, 0);
    } else {
        choice = MB6Ev_ChoiceGet(2, loc->current_player_index);
    }
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 4:
            choice = func_800EF0D8_shared_board(0);
            MBDlgWinInsertCreate(4, 0x3A0C, 0, 0, 0, 0, 0);
            break;
        case 5:
            process = omAddPrcObj(MB6_ItemIconHide, 0, 0, 0);
            omPrcSetStatBit(process, 0x80);
            MB6_MapScrollCancel();
            one = 1;
            D_800CB99C_main = one;
            omAllPause();
            omDelPrcObj(process);
            MBHelpBoardKill();
            goto retry;
        default:
            MBDlgWinInsertCreate(4, 0x3A0B,
                                 (s32)((char **)0x801014A0)[GwPlayer[choice].chr],
                                 0, 0, 0, 0);
            break;
    }
    MBDlgWinClose();
    MBDlgWinKill();

    HuAudFXPlay(0x29C);
    GwPlayer[loc->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(loc->current_player_index);
    MBStatusItemTPLvlSet(loc->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprKill(mb6ev_PhoneSprId);

    if (MBDiceTypeGet(loc->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FCA4C_shared_board();
    MBExitOvlDataSet(0x50, 0, 3, 1);
    MBHelpBoardKill();
    func_800FF7F0_shared_board(2);
    omAllResume();
    HuPrcSleep(-1);
}

// Lucky Lamp: moves the current star to its next place.
void MB6Ev_ItemStarYoke(void) {
    s32 i;
    s32 j;
    s32 wipeStarted;
    GW_SYSTEM *system = &GwSystem;
    Object *lamp;
    Object *starModel;
    Object *targetStar;
    Process *process;
    Process *dialogProcess;
    Vec direction;
    Vec pos;
    Vec destination;
    s32 angle;
    s32 alpha;
    f32 speed;
    f32 rotation;
    void *dialog;

    {
        GW_PLAYER *player;

        player = MBPlayerGet(-1);
        lamp = MBModelCreate(0x3C, NULL);
        MBMotionSet(lamp, -1, 1);
        Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
        lamp->velocity.x = 30.0f;
        lamp->flags |= 1;
        HuVecCopyXYZ(&lamp->scale, 0.0f, 0.0f, 0.0f);
        MBModelDispOff(lamp);
        MB6Ev_ItemUseStart();

        {
            s32 itemSlot = MBItemFind(-1, 9);

            GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
        }
        MBItemRemoveEmpty(system->current_player_index);

        starModel = MBModelCreate(0x3D, NULL);
        Hu3DModelColorChangeInit(starModel->omObj1->model[0]);
        Hu3DModelTPLvlSet(starModel->omObj1->model[0], 0xFF);
        Hu3DModelScaleSet(starModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&starModel->coords, &player->player_obj->coords);
        starModel->coords.y = 100.0f;
        while (starModel->coords.y > 30.0f) {
            starModel->coords.y -= 1.0f;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x127);
    HuSndMusFadeOut(D_800CDBC8_main, 0xB4);
    dialog = MBPlayerVibrateObjCreate(-1, 3, 5);

    for (angle = 180, i = 0; angle < 1080; angle += 20, i++) {
        Vec velocities[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB6_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                                     &velocities[(i / 2) & 7], 1);
        }
        HuPrcVSleep();
    }

    alpha = 0xFF;
    speed = 0.0f;
    while (1) {
        Vec velocities2[8] = {
            {
                1.0f,
                1.0f,
                1.0f,
            },
            { 1.0f, 2.0f, 1.0f },
            { 0.0f, 2.0f, 1.0f },
            { -1.0f, 1.0f, 1.0f },
            { -1.0f, -1.0f, 1.0f },
            { 0.0f, -1.0f, 1.0f },
            { -1.0f, 2.0f, 1.0f },
            { 1.0f, -1.0f, 1.0f }
        };

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB6_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                                     &velocities2[(i / 2) & 7], 1);
        }

        if (alpha > 0) {
            Hu3DModelTPLvlSet(starModel->omObj1->model[0], alpha & 0xFF);
            alpha -= 12;
        } else {
            MBModelDispOff(starModel);
            MBModelDispFlagOn(lamp);
            speed += 0.1f;
            lamp->scale.z = speed;
            lamp->scale.y = speed;
            lamp->scale.x = speed;
            if (speed > 1.0f) {
                HuAudSeqPlay(0x3D);
                break;
            }
        }
        i++;
        HuPrcVSleep();
    }

    lamp->scale.x = lamp->scale.y = lamp->scale.z = 1.0f;
    dialogProcess = MBModelFloatCreate(lamp, 3.0f, 2.0f);
    MBPlayerVibrateObjKill(dialog);
    HuPrcSleep(30);
    MBDlgWinExec(0x3C, 0x3A2F);
    omDelPrcObj(dialogProcess);

    i = 1;
    lamp->coords.y -= lamp->velocity.x;
    HuVecSubtract(&direction, &gCameraList->pos, &lamp->coords);
    MBVecNormalize(&direction);
    lamp->coords.y += lamp->velocity.x;

    while (lamp->velocity.x < 1800.0f) {
        lamp->coords.x += direction.x * 40.2f;
        lamp->velocity.x += direction.y * 40.0f;
        lamp->coords.z += direction.z * 40.2f;
        if ((lamp->velocity.x > 300.0f) && (i != 0)) {
            i = 0;
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x32);
            HuAudFXPlay(0x128);
        }
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    {
        SpaceData *space;
        SpaceData *nextSpace;

        space = MBMasuGet(mb6ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]]);
        nextSpace = MBMasuGet(mb6ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
        HuVecCopy3F(&destination, &space->coords);
        MBCameraPos3DSet(&destination);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&destination);
        lamp->flags &= ~1;
        HuVecCopy3F(&lamp->coords, &space->coords);
        HuVecSubtract(&direction, &nextSpace->coords, &space->coords);
        MBVecNormalize(&direction);
        lamp->coords.x -= direction.x * 20.0f;
        lamp->coords.z -= direction.z * 20.0f;
    }

    HuAudFXPlay(0x129);
    WipeCreateIn(0xB, 0x32);
    lamp->velocity.x = 100.0f;
    while (lamp->velocity.x > 30.0f) {
        HuPrcVSleep();
        lamp->velocity.x -= 3.0f;
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MBVecTurnCreate(&lamp->rot,
                                                     &direction,
                                                     &lamp->rot, 0x10));
    i = 0;
    HuPrcChildWait();
    dialogProcess = MBModelFloatCreate(lamp, 3.0f, 2.0f);
    MBDlgWinExec(0x3C, 0x3A30);
    HuAudFXPlay(0x12C);
    MBMotionSet(lamp, -1, 0);
    HuPrcSleep(20);

    wipeStarted = 1;
    for (j = 0; j < 8; j++) {
        if (mb6_MillenniumStarEffProc[j] != NULL) {
            omDelPrcObj(mb6_MillenniumStarEffProc[j]);
            mb6_MillenniumStarEffProc[j] = NULL;
        }
    }

    targetStar = mb6_MillenniumStarModel[system->star_spawn_indices[system->current_star_spawn]];
    HuAudSeqFadeOut(0x5A);
    rotation = 0.0f;
    while (targetStar->velocity.x < 400.0f) {
        targetStar->velocity.x += 3.0f;
        targetStar->coords.x += direction.x * 3.0f;
        targetStar->coords.z += direction.z * 3.0f;
        targetStar->rot.x = -sindf(rotation);
        targetStar->rot.z = cosdf(rotation);
        rotation += 45.0f;
        if (rotation > 360.0f) {
            rotation -= 360.0f;
        }
        if ((targetStar->velocity.x > 50.0f) && (wipeStarted != 0)) {
            if (MBDiceTypeGet(system->current_player_index) == 3) {
                GWBoardFlagSet(0x17);
            } else {
                GWBoardFlagClear(0x17);
            }
            wipeStarted = 0;
            WipeColorSet(0, 0, 0);
            omDelPrcObj(dialogProcess);
            func_800EDA58_shared_board();
            MBHelpBoardKill();
            func_800FF7F0_shared_board(2);
            func_800FCA14_shared_board();
            omAllResume();
        }
        HuPrcVSleep();
    }
    HuPrcSleep(-1);
}

// Skeleton Key used from the menu: offers to keep it or throw it away.
void MB6Ev_ItemKeyManUse(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 player;
    Process *process;
    s32 group;
    void *sprite;
    s32 spriteCount;
    s32 i;
    f32 position[2];
    s32 result;

    player = GwSystem.current_player_index;
    group = HuSprGrpCreate(1, 0);
    sprite = DataRead(D_8010197C_shared_board[1]);
    spriteCount = HuSprResRead(sprite);
    DataClose(sprite);
    HuSprResSet(group, 0, spriteCount, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x9000);
    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB6Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                            mb6ev_ItemUsePos[system->current_player_index].x,
                                            mb6ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    GwPlayer[player].itemNo[MBItemSelNoGet()] = -1;
    MBStatusItemTPLvlSet(player, MBItemSelNoGet(), 0);
    MBStatusItemSprPosGet(player, MBItemSelNoGet(), &position[0], &position[1]);
    HuSprPosSet(group, 0, position[0], position[1]);
    HuSprAttrReset(group, 0, 0x8000);
    MBItemRemoveEmpty(player);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
retry:
    MBDlgWinInsertCreate(0x38, 0x4100, 0, 0, 0, 0, 0);
    result = MB6Ev_ChoiceGet((s32)&mb6ev_KeyDropComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    switch (result) {
        case 0:
            MBDlgWinInsertCreate(0x38, 0x4101, 0, 0, 0, 0, 0);
            break;
        case 1:
            MBDlgWinInsertCreate(0x38, 0x4102, 0, 0, 0, 0, 0);
            HuSprAttrSet(group, 0, 0x8000);
            GwPlayer[player].itemNo[MBItemFindEmpty(player)] = 1;
            MBItemRemoveEmpty(player);
            GwSystem.cur_player_used_item &= ~1;
            break;
        default:
            HuSprAttrSet(group, 0, 0x8000);
            MB6_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            HuSprAttrReset(group, 0, 0x8000);
            goto retry;
    }
    MBDlgWinClose();
    MBDlgWinKill();
    if (result == 0) {
        HuPrcSleep(10);
        for (i = 1; i < 0x40; i++) {
            HuSprAlphaSet(group, 0, (u16)(255.0f - (f32)i * 3.984f));
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 0);
    }
    HuSprGrpKill(group);
    HuSprKill(spriteCount);
}

// Process for one puff that grows and fades at the threatened player.
void MB6Ev_BooRepellentPuff(void) {
    s32 playerIndex;
    s32 group;
    s16 setupGroup;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    f32 scale;
    s32 alpha;

    playerIndex = (s32)HuPrcCurrentGet()->user_data;
    group = HuSprGrpCreate(1, 0);
    setupGroup = group;
    HuSprResSet(setupGroup, 0, mb6ev_BooRepellentPuffSpr, 0);
    HuSprPriSet(setupGroup, 0, 9);
    HuSprAttrSet(setupGroup, 0, 0x1000);
    MBStatusItemPosGet(mb6ev_BooRepellentPlayer, 0, &xPos, &yPos);

    xPos = (s32)((mb6ev_TeresaSprDir[mb6ev_BooRepellentPlayer].x * 16.0f) +
                 mb6ev_TeresaSprPos[mb6ev_BooRepellentPlayer].x);
    yPos = (s32)((mb6ev_TeresaSprDir[mb6ev_BooRepellentPlayer].y * 16.0f) +
                 mb6ev_TeresaSprPos[mb6ev_BooRepellentPlayer].y);
    HuSprPosSet(
        setupGroup, 0, (f32)xPos + mb6ev_BooRepellentPuffOfs[playerIndex].x,
        (f32)yPos + mb6ev_BooRepellentPuffOfs[playerIndex].y);
    HuSprColorSet(group, 0, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(group, 0, 0xFF);

    scale = 0.0f;
    alpha = 0xFF;
    while (alpha >= 0) {
        HuSprScaleSet(group, 0, scale, scale);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 10;
        scale += 0.1f;
    }

    HuSprAlphaSet(group, 0, 0);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// A Boo Repellent is sprayed to block Boo, and is used up.
void MB6_BooRepellentUse(void) {
    s32 playerIndex;
    void *file;
    s32 itemSpriteId;
    s32 charmSpr;
    s32 group;
    s16 setupGroup;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    s32 i;
    s32 j;
    Process *childProcess;
    s32 fxId;

    playerIndex = (s32)HuPrcCurrentGet()->user_data;
    file = DataRead(0x21002C);
    itemSpriteId = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x1301BA);
    charmSpr = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x1301B9);
    mb6ev_BooRepellentPuffSpr = HuSprResRead(file);
    DataClose(file);

    group = HuSprGrpCreate(2, 2);
    setupGroup = group;
    HuSprAnmModeSet(setupGroup, 0, 1);
    HuSprResSet(setupGroup, 0, itemSpriteId, 0xC);
    HuSprPriSet(setupGroup, 0, 9);
    HuSprAttrSet(setupGroup, 0, 0x1000);
    HuSprParentSet(setupGroup, 0, -1);
    HuSprResSet(setupGroup, 1, charmSpr, 0);
    HuSprPriSet(setupGroup, 1, 9);
    HuSprAttrSet(setupGroup, 1, 0x9000);
    HuSprColorSet(setupGroup, 1, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(setupGroup, 1, 0xFF);
    HuSprScaleSet(setupGroup, 1, 2.0f, 2.0f);
    HuSprParentSet(setupGroup, 1, 0);

    yPos = 0xC8;
    if (playerIndex & 1) {
        HuSprAttrSet(setupGroup, 0, 1);
        HuSprAttrSet(setupGroup, 1, 1);
        HuSprPosSet(setupGroup, 1, 0x14, -5);
    } else {
        yPos = 0x78;
        HuSprPosSet(group, 1, -0x14, -5);
    }

    xPos = (playerIndex < 2) ? -0x20 : 0x110;
    HuPrcSleep(0x14);
    GwPlayer[playerIndex].itemNo[MBItemFind(playerIndex, 0xC)] = -1;
    MBItemRemoveEmpty(playerIndex);
    MBStatusItemIconSprReinit(playerIndex);

    do {
        if (playerIndex < 2) {
            xPos += 5;
            if (xPos >= 0x33) {
                break;
            }
        } else {
            xPos -= 5;
            if (xPos < 0xD2) {
                break;
            }
        }
        HuSprPosSet(group, 0, yPos, xPos);
        HuPrcVSleep();
    } while (1);

    HuPrcSleep(0xA);
    HuSprAttrReset(group, 1, 0x8000);
    fxId = HuAudFXPlay(0x14C);
    mb6ev_BooRepellentPlayer = playerIndex;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 6; i++) {
            childProcess = omAddPrcObj(MB6Ev_BooRepellentPuff, 0x4002, 0, 0);
            childProcess->user_data = (void *)i;
            HuPrcSleep(2);
        }
        HuPrcSleep(5);
    }

    HuPrcChildLink(HuPrcCurrentGet(), childProcess);
    HuPrcChildWait();
    HuAudFXStop(fxId);
    HuSprAlphaSet(group, 1, 0);

    for (i = 0xFF; i >= 0; i -= 0x1E) {
        HuSprAlphaSet(group, 0, i);
        HuPrcVSleep();
    }

    HuSprAlphaSet(group, 0, 0);
    HuSprGrpKill(group);
    HuSprKill(mb6ev_BooRepellentPuffSpr);
    HuSprKill(charmSpr);
    HuSprKill(itemSpriteId);
    omDelPrcObj(NULL);
}

// Fades out an item that has no effect.
void MB6Ev_ItemNullUse(void) {
    s32 i;

    HuPrcSleep(10);
    for (i = 1; i < 64; i++) {
        MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 255.0f - (i * 3.984f));
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 0);
}

// Process for one coin rising into the Koopa Kard.
void MB6_BankCoinFly(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb6ev_KoopaKardCoinModel);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (1) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one bank coin effect.
void MB6_BankCoinFlyCreate(Object *target) {
    Process *process = omAddPrcObj(MB6_BankCoinFly, 0x1000, 0, 0);

    process->user_data = target;
}

// Spins the Koopa Kard until told to stop, then shrinks it and uses the card up.
void MB6_KoopaKardSpin(void) {
    s32 *flag = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;
    f32 scale = 1.0f;
    GW_SYSTEM *loc = &GwSystem;

    while (1) {
        mb6ev_KoopaKardModel->rot.x = -sindf(angle);
        mb6ev_KoopaKardModel->rot.z = cosdf(angle);
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        if (*flag != 0) {
            mb6ev_KoopaKardModel->scale.z = scale;
            mb6ev_KoopaKardModel->scale.y = scale;
            mb6ev_KoopaKardModel->scale.x = scale;
            scale -= 0.1f;
            if (scale <= 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }
    mb6ev_KoopaKardModel->scale.x = mb6ev_KoopaKardModel->scale.y = mb6ev_KoopaKardModel->scale.z = 0.0f;
    GwPlayer[loc->current_player_index].itemNo[MBItemFind(-1, 0xF)] = -1;
    MBItemRemoveEmpty(loc->current_player_index);
    MBStatusItemIconSprReinit(loc->current_player_index);
    MBModelKill(mb6ev_KoopaKardModel);
    omDelPrcObj(0);
}

// Koopa Kard: moves all the bank's coins to the player.
void MB6Ev_KoopaKard(void) {
    s32 flag = 0;
    GW_SYSTEM *system = &GwSystem;
    void *data;
    UnkVibrateProcess *process;
    s32 positionX;
    s32 positionY;
    s32 bankCoins;
    s32 coinCount;
    s32 spriteId;
    f32 coinStep;
    f32 coinProgress;

    mbItemCursorGrpId = HuSprGrpCreate(1, 5);
    data = DataRead(D_80101040_shared_board[GwPlayer[system->current_player_index].chr]);
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(mbItemCursorGrpId, 0, spriteId, 0);
    HuSprPriSet(mbItemCursorGrpId, 0, 10);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    MBStatusItemPosGet(-1, 0, &positionX, &positionY);
    HuSprPosSet(mbItemCursorGrpId, 0, positionX, positionY);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    MBItemSelNoSet(MBItemFind(-1, 0xF));
    MB6Ev_ItemUseStart();

    mb6ev_KoopaKardModel = MBModelCreate(0x44, NULL);
    HuVecCopy3F(&mb6ev_KoopaKardModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    mb6ev_KoopaKardModel->velocity.x = 100.0f;
    while (30.0f < mb6ev_KoopaKardModel->velocity.x) {
        mb6ev_KoopaKardModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omAddPrcObj(MB6_KoopaKardSpin, 0x4002, 0, 0)->user_data = &flag;
    process = MBPlayerVibrateObjCreate(-1, 4, 5);

    bankCoins = GwSystem.bank_coins;
    coinStep = (f32)bankCoins / 30.0f;
    coinProgress = 0.0f;
    mb6ev_KoopaKardCoinModel = MBModelCreate(0x19, NULL);
    MBModelTempAllocFree(mb6ev_KoopaKardCoinModel);
    MBModelDispOff(mb6ev_KoopaKardCoinModel);
    if (bankCoins != 0) {
        while (bankCoins != 0) {
            coinProgress += coinStep;
            coinCount = 0;
            while (coinProgress >= 1.0f) {
                coinProgress -= 1.0f;
                coinCount++;
            }
            if (coinCount != 0) {
                MB6_BankCoinFlyCreate(mb6ev_KoopaKardModel);
                if (bankCoins - coinCount < 0) {
                    coinCount = bankCoins;
                }
                bankCoins -= coinCount;
                MBPlayerCoinAdd(system->current_player_index, coinCount);
                HuAudFXPlay(0x106);
                GwSystem.bank_coins -= coinCount;
                MB6_BankCoinHide();
                HuPrcSleep(5);
            }
        }
    }

    MBPlayerVibrateObjKill(process);
    flag = 1;
    HuPrcSleep(20);
    MBModelKill(mb6ev_KoopaKardCoinModel);
    MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(5);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(0x2D);
    MBPlayerMotionSet(-1, -1, 2);
}

// Player menu for items. `barterF` picks which stored computer target to use.
s32 MB6Ev_ItemTargetChoiceGet(u8 *enabled, s32 barterF) {
    s32 delay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 buttons[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)buttons = *(Unk4Bytes *)mb6ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                delay = 1; // Required for matching register allocation.
                if (barterF != 0) {
                    delay = mb6_ComBarterTarget + 1;
                } else {
                    delay = mb6_ComPlunderTarget + 1;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, buttons[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (delay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; delay != 0; j++) {
            if (--delay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3],
                                    MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Process that fades out the other player's item icons.
void MB6Ev_ItemStatusFadeOut(void) {
    Process *prc = HuPrcCurrentGet();
    s32 playerIdx = (s32)prc->user_data;
    s32 j;
    s32 val;
    s32 unk[2]; // unreferenced; preserves an 8-byte stack slot

    MBPlayerVibrate(((s16 *)&prc->user_data)[1], 4);

    for (val = 0x80; val > 0; val -= 0xA) {
        for (j = 0; j < 3; j++) {
            if (GwPlayer[playerIdx].itemNo[j] != -1) {
                MBStatusItemTPLvlSet(playerIdx, j, val);
            }
        }
        HuPrcVSleep();
    }

    for (j = 0; j < 3; j++) {
        if (GwPlayer[playerIdx].itemNo[j] != -1) {
            MBStatusItemTPLvlSet(playerIdx, j, 0);
        }
    }
    omDelPrcObj(NULL);
}

// Process that lays out and fades in the current player's item icons.
void MB6Ev_ItemStatusFadeIn(void) {
    Process *process = HuPrcCurrentGet();
    s32 playerIndex = (s32)process->user_data;
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 alpha;
    s32 itemIndex;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;

    for (i = 0, itemIndex = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            MBStatusItemScaleSet(system->current_player_index, i, 1.0f, 1.0f);
            MBStatusItemPosGet(playerIndex, itemIndex, &xPos, &yPos);
            MBStatusItemPosSet(system->current_player_index, i, xPos, yPos);
            itemIndex += (i != MBItemSelNoGet());
        }
    }

    for (alpha = 0; alpha < 0x80; alpha += 0x14) {
        for (i = 0; i < 3; i++) {
            if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
                if (i != MBItemSelNoGet()) {
                    MBStatusItemTPLvlSet(system->current_player_index, i, alpha);
                }
            }
        }
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            if (i != MBItemSelNoGet()) {
                MBStatusItemTPLvlSet(system->current_player_index, i, 0x80);
            }
        }
    }
    omDelPrcObj(NULL);
}

// Barter Box: swaps all items with a chosen player.
void MB6Ev_ItemExchangeBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Vec2f position;
    Vec2f target;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    u16 spriteId;
    Object *box;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer;
    s32 noAnimation = 0;
    s32 itemCount;
    s32 itemSlot;
    s32 sleepTime;
    s32 i;
    s32 j;
    s32 item;
    f32 angle;
    f32 angleStep;
    f32 spinStep;
    f32 scale;
    f32 scaleY;
    f32 itemAngle;
    f32 scaleZ;
    f32 finalScale;

    MB6Ev_ItemUseStart();
    box = MBModelCreate(0x20, NULL);
    Hu3DModelObjAllAttrChange(box->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(box->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(box->omObj1->model[0]);
    Hu3DModelDynamicFree(box->omObj1->model[0]);
    Hu3DModelScaleSet(box->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&box->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(box->omObj1->model[0], 2, 1);
    box->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (box->velocity.x > 30.0f) {
        box->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    for (itemSlot = 0; itemSlot < 4; itemSlot++) {
        if (GwSystem.current_player_index == itemSlot) {
            playerNames[itemSlot][0] = 1;
            choices[itemSlot] = 0;
        } else {
            playerNames[itemSlot][0] = 8;
            choices[itemSlot] = 1;
        }
        func_800E2260_shared_board(itemSlot, &playerNames[itemSlot][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB6Ev_ItemTargetChoiceGet(choices, 1);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    itemSlot = MBItemSelNoGet();
    if (GwPlayer[GwSystem.current_player_index].itemNo[itemSlot] == 0x10 &&
        MBItemFindEmpty(GwSystem.current_player_index) == 1 && MBItemFindEmpty(targetPlayer) == 0) {
        noAnimation = 1;
    }

    if (!noAnimation) {
        HuAudFXPlay(0x149);
        Hu3DMotionAttrChange(box->omObj1->model[0], 1, 0);
        HuPrcSleep(20);
        position.x = 160.0f;
        position.y = 84.0f;
        for (itemSlot = 0; itemSlot < 3; itemSlot++) {
            for (j = 0; j < 3; j++) {
                spriteId = 0x4790;
                if (j == itemSlot) {
                    spriteId = 0x4786;
                }
                MBStatusItemPriSet(system->current_player_index, j, spriteId);
            }
            if (GwPlayer[system->current_player_index].itemNo[itemSlot] != -1) {
                if (itemSlot != MBItemSelNoGet()) {
                    MB6_ItemSprMove(system->current_player_index, itemSlot, 10, &position.x, 0);
                    HuPrcSleep(2);
                }
            }
        }
        Hu3DMotionAttrChange(box->omObj1->model[0], 4, 4);
        while (HmfModelData[box->omObj1->model[0]].unk40 != 0.0f) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x150);
        HuPrcSleep(20);
        process = omAddPrcObj(MB6Ev_ItemStatusFadeOut, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        HuAudFXPlay(0x151);

        angle = 0.0f;
        spinStep = 5.0f;
        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            spinStep += 2.0f;
            if (spinStep > 45.0f) {
                spinStep = 45.0f;
                if (i++ >= 31) {
                    break;
                }
            }
            HuPrcVSleep();
        }

        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
                if (++i >= 2) {
                    break;
                }
            }
            spinStep -= 2.0f;
            if (spinStep < 5.0f) {
                spinStep = 5.0f;
            }
            HuPrcVSleep();
        }
        box->rot.x = 0.0f;
        box->rot.z = 1.0f;
        HuAudFXPlay(0x152);
        for (itemSlot = 0; itemSlot < 1441; itemSlot += 40) {
            scale = itemSlot;
            angleStep = sindf(scale) / 1.5f + 1.0f;
            scaleY = sindf(scale) / 1.5f + 1.0f;
            scaleZ = sindf(scale) / 1.5f + 1.0f;
            HuVecCopyXYZ(&box->scale, angleStep, scaleY, scaleZ);
            HuPrcVSleep();
        }

        HuAudFXPlay(0x149);
        Hu3DMotionAttrChange(box->omObj1->model[0], 4, 0);
        HuPrcSleep(20);
        process = omAddPrcObj(MB6Ev_ItemStatusFadeIn, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        itemCount = MBItemFindEmpty(targetPlayer);
        target.y = 70.0f;

        switch (itemCount) {
            case 0:
                break;
            case 1:
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB6_ItemSprMove(targetPlayer, 0, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB6_ItemSprMove(targetPlayer, 0, 7, &target.x, 2);
                break;
            case 2:
                target.x = 130.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB6_ItemSprMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 190.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB6_ItemSprMove(targetPlayer, 1, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB6_ItemSprMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB6_ItemSprMove(targetPlayer, 1, 7, &target.x, 2);
                break;
            default:
                target.x = 110.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB6_ItemSprMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 210.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB6_ItemSprMove(targetPlayer, 1, 10, &target.x, 1);
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 2, 160, 84);
                MB6_ItemSprMove(targetPlayer, 2, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB6_ItemSprMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB6_ItemSprMove(targetPlayer, 1, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 2, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 2, 0x478E);
                MB6_ItemSprMove(targetPlayer, 2, 7, &target.x, 2);
                break;
        }
        HuPrcSleep(2);
    }

    itemSlot = MBItemSelNoGet();
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    for (itemSlot = 0; itemSlot < 3; itemSlot++) {
        item = GwPlayer[targetPlayer].itemNo[itemSlot];
        GwPlayer[targetPlayer].itemNo[itemSlot] = GwPlayer[system->current_player_index].itemNo[itemSlot];
        GwPlayer[system->current_player_index].itemNo[itemSlot] = item;
    }
    if (!noAnimation) {
        MBStatusItemSprKill(-1);
        MBStatusItemSprKill(targetPlayer);
        sleepTime = 10;
    } else {
        sleepTime = 20;
    }
    HuPrcSleep(sleepTime);
    HuAudFXPlay(0x15B);
    finalScale = 0.1f;
    for (i = 0; i < 20; i++) {
        finalScale += 0.044999998f;
        Hu3DModelExplodeSet(box->omObj1->model[0], finalScale, finalScale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(box);

    if (noAnimation) {
        CharFXPlayPlayer(0x286, system->current_player_index);
        MBPlayerMotionSet(-1, 3, 0);
        HuPrcSleep(70);
    } else {
        CharFXPlayPlayer(0x274, system->current_player_index);
        MBPlayerMotionSet(-1, 5, 0);
        HuPrcSleep(50);
    }
    MBPlayerMotionShiftSet(-1, -1, 0, 10, 2);
    MBDlgWinInsertCreate(-1, noAnimation ? 0x3A2E : 0x3A2D,
                         mbCharNameMesTbl[GwPlayer[system->current_player_index].chr],
                         mbCharNameMesTbl[GwPlayer[targetPlayer].chr], 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
}

// Process that plays an effect over the Lucky Charm.
void MB6_GambleGuyEffect(void) {
    EffectWork *data = HuPrcCurrentGet()->user_data;
    Object *effect = data->effect;
    Object *target = data->target;

    MBMotionSet(effect, -1, data->motion);
    HuVecCopy3F(&effect->coords, &target->coords);
    effect->coords.y += target->velocity.x - 10.0f;
    MBModelDispFlagOn(effect);
    while (MBMotionCheck(effect) == 0 && data->stopF == 0) {
        HuPrcVSleep();
    }
    MBModelKill(effect);
    omDelPrcObj(0);
}

// Process that flies the Lucky Charm up, to the chosen player and back down.
void MB6_LuckyCharmFly(void) {
    s32 *processFlag = HuPrcCurrentGet()->user_data;
    Object *luckyCharmModel = mb6ev_LuckyCharmModel;
    Object *model;
    Process *process;
    EffectWork *work;
    s32 effect;
    f32 angle;
    f32 angleStep;
    f32 fallSpeed;
    f32 scale;
    s32 i;

    model = MBModelCreate(0x45, NULL);
    MBModelDispOff(model);
    effect = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(effect, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(effect, 10.0f);
    Hu3DModelCameraSet(effect, 1);
    HuAudFXPlay(0x24C);

    angle = 0.0f;
    angleStep = 2.0f;
    while (angleStep < 80.0f) {
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        angleStep += 1.0f;
        if (angleStep > 80.0f) {
            angleStep = 80.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14A);
    while (luckyCharmModel->velocity.x < 110.0f) {
        luckyCharmModel->velocity.x += 7.0f;
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    *processFlag = 0;
    while (*processFlag == 0) {
        if (mb6ev_GameGuyTarget != -1) {
            HuVecCopy3F(&luckyCharmModel->coords,
                        &MBPlayerGet(mb6ev_GameGuyTarget)->player_obj->coords);
            HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                               luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14B);
    fallSpeed = 3.0f;
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= fallSpeed;
        if (fallSpeed > 1.0f) {
            fallSpeed -= 0.2f;
        }
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    while (1) {
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        if (angleStep > 15.0f) {
            angleStep -= 3.0f;
        } else {
            angleStep -= 0.5f;
        }
        if (angleStep < 1.0f) {
            break;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    HuParticleEmitterKill(effect);
    process = omAddPrcObj(MB6_GambleGuyEffect, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x20);
    process->user_data = work;
    work->effect = model;
    work->target = luckyCharmModel;
    work->motion = 0;
    work->stopF = 0;
    HuPrcSleep(3);
    *processFlag = 0;
    HuAudFXPlay(0x24D);

    i = 0;
    scale = 0.1f;
    for (; i < 20; i++) {
        scale += 0.044999998f;
        Hu3DModelExplodeSet(luckyCharmModel->omObj1->model[0], scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(luckyCharmModel);
    omDelPrcObj(NULL);
}

// Lucky Charm: Game Guy makes the chosen player stake all their coins on a luck minigame.
void MB6Ev_ItemGambleCoin(void) {
    Object *gameGuyModel;
    Object *luckyCharmModel;
    Object *playerObj;
    Process *process;
    GW_SYSTEM *system;
    s32 choice;
    s32 itemSlot;
    s32 rewardIndex;
    s32 randomValue;
    s32 rewardAmount;
    s32 i;
    struct {
        s32 processFlag;
        s32 pad;
        char rewardText[0x10];
    } locals;

    system = &GwSystem;
    MB6Ev_ItemUseStart();
    itemSlot = MBItemFind(-1, 0x11);
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    gameGuyModel = MBModelCreate(0x3E, 0);
    Hu3DModelScaleSet(gameGuyModel->omObj1->model[0], 0, 0, 0);
    MBModelTempAllocFree(gameGuyModel);
    gameGuyModel->velocity.x = 30.0f;
    MBModelDispOff(gameGuyModel);

    luckyCharmModel = MBModelCreate(0x43, 0);
    mb6ev_LuckyCharmModel = luckyCharmModel;
    Hu3DModelObjAllAttrChange(luckyCharmModel->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(luckyCharmModel->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(luckyCharmModel->omObj1->model[0]);
    Hu3DModelDynamicFree(luckyCharmModel->omObj1->model[0]);
    HuVecCopy3F(&luckyCharmModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(luckyCharmModel->omObj1->model[0], 2, 1);
    luckyCharmModel->velocity.x = 100.0f;
    HuAudFXPlay(0x14B);
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

selectPlayer:
    MBDlgWinInsertCreate(-1, 0x5C00, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB6Ev_ChoiceGet(0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice >= 0) {
        if (choice < 4) {
            goto validChoice;
        }
        if (choice == 4) {
            choice = func_800EF0D8_shared_board(0);
            goto validChoice;
        }
    }
    MB6_MapScrollCancel();
    D_800CB99C_main = 1;
    omAllPause();
    goto selectPlayer;

validChoice:
    locals.processFlag = 1;
    process = omAddPrcObj(MB6_LuckyCharmFly, 0x4002, 0, 0);
    process->user_data = &locals.processFlag;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    if (choice != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        mb6ev_GameGuyTarget = choice;
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&MBPlayerGet(choice)->player_obj->coords);
        MBCameraPos3DSet(&MBPlayerGet(choice)->player_obj->coords);
        HuPrcVSleep();
        HuPrcSleep(10);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    } else {
        HuPrcSleep(30);
        mb6ev_GameGuyTarget = choice;
    }

    locals.processFlag = 1;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    playerObj = MBPlayerGet(choice)->player_obj;
    process = MBModelFloatCreate(gameGuyModel, 5.0f, 2.0f);
    HuVecCopy3F(&gameGuyModel->coords, &playerObj->coords);
    MBModelDispFlagOn(gameGuyModel);
    gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z = 0.0f;
    while (gameGuyModel->scale.x < 1.0f) {
        gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z += 0.2f;
        HuPrcVSleep();
    }

    MBPlayerVibrate(choice, 4);
    HuAudFXPlay(0x2A1);
    if (GwPlayer[choice].coin != 0) {
        MB6Ev_MesWinShow(10, 0x2F00, -1, choice);
        GwPlayer[choice].gameCoin = GwPlayer[choice].coin;
        MBCoinChangeCreate(choice, -GwPlayer[choice].coin);
        MBCoinTakeCreate(choice, -GwPlayer[choice].coin);
        HuPrcSleep(30);
        MB6Ev_MesWinShow(10, 0x2F02, -1, choice);
        omDelPrcObj(process);
        while (gameGuyModel->velocity.x >= 10.0f) {
            gameGuyModel->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        while (gameGuyModel->velocity.x < 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            playerObj->velocity.x += 4.0f;
            HuPrcVSleep();
        }
    } else {
        MB6Ev_MesWinShow(10, 0x2F01, -1, choice);
        omDelPrcObj(process);
        while (gameGuyModel->velocity.x <= 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            HuPrcVSleep();
        }
        MBModelKill(gameGuyModel);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (MBPlayerComCheck((s16)choice) != 0 && system->show_com_minigames != 0) {
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBModelKill(gameGuyModel);
        MBModelJumpSet(playerObj, 0, 0);
        playerObj->velocity.x = 0.0f;
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        randomValue = MBRand(100.0f) + 1;
        for (rewardIndex = 0; rewardIndex < 7; rewardIndex++) {
            if (randomValue <= mb6_GambleRewardTbl[rewardIndex].threshold) {
                break;
            }
        }
        if (mb6_GambleRewardTbl[rewardIndex].multiplier != 0) {
            rewardAmount = GwPlayer[choice].gameCoin * mb6_GambleRewardTbl[rewardIndex].multiplier;
            if (rewardAmount >= 1000) {
                rewardAmount = 999;
            }
            sprintf(locals.rewardText, mb6_BombAnimName, rewardAmount);
            MBDlgWinInsertCreate(-1, 0x2F03, (s32)locals.rewardText, 0, 0, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            MBCoinChangeCreate(choice, rewardAmount);
            MBCoinTakeCreate(choice, rewardAmount);
            HuPrcSleep(20);
        } else {
            MBDlgWinExec(-1, 0x2F04);
        }
        HuPrcSleep(10);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (MBDiceTypeGet(system->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].group = 1;
    }
    MBPlayerGet(choice)->group = 0;
    randomValue = MBRand(100.0f);
    for (rewardIndex = 0; (u32)rewardIndex < 3; rewardIndex++) {
        if (randomValue < mb6_GambleMgPct[rewardIndex]) {
            break;
        }
    }
    if (rewardIndex == 3) {
        rewardIndex = 2;
    }
    system->minigame_index = mb6_GambleMgTbl[rewardIndex];
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FC998_shared_board();
    omAllResume();
    func_800FF7F0_shared_board(2);
    HuPrcSleep(-1);
}

// Slides a sprite to `destPos` over `duration` frames.
void MB6Ev_After5ItemMove(s32 grp, s32 duration, f32 *destPos) {
    f32 curX;
    f32 curY;
    f32 stepX;
    f32 stepY;

    MBStatusSprPosGet((s16)grp, 0, &curX, &curY);
    stepX = (destPos[0] - curX) / duration;
    stepY = (destPos[1] - curY) / duration;
    while (duration != 0) {
        curX += stepX;
        curY += stepY;
        HuSprPosSet(grp, 0, curX, curY);
        HuPrcVSleep();
        duration--;
    }
    HuSprPosSet(grp, 0, destPos[0], destPos[1]);
}

// Process that places and fades in one of the Wacky Watch sprites.
void MB6Ev_After5LineShow(void) {
    s32 idx;
    s32 divisor;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;
    divisor = 10;

    switch (idx) {
        case 0:
            HuSprPosSet(mb6ev_After5GrpId[idx], 0, 0xB1, 0x2C);
            break;
        case 1:
            HuSprPosSet(mb6ev_After5GrpId[idx], 0, 0x7A, 0x39);
            break;
        default:
            HuSprPosSet(mb6ev_After5GrpId[idx], 0, 0xA0, 0x98);
            divisor = 30;
            break;
    }

    HuSprAttrReset(mb6ev_After5GrpId[idx], 0, 0x8000U);
    for (i = 0; i < 255; i += 255 / divisor) {
        HuSprAlphaSet(mb6ev_After5GrpId[idx], 0, i & 0xFFFF);
        HuPrcVSleep();
    }

    HuSprAlphaSet(mb6ev_After5GrpId[idx], 0, 0xFF);
    omDelPrcObj(0);
}

// Fades the color of the last Wacky Watch sprite.
void MB6Ev_After5NumFade(omObjData *obj) {
    RGB2 color;
    RGB2 step;
    s32 i;
    s32 j;

    for (i = 0; i <= 0; i++) {
        color.r = mb6ev_After5Color[i].r;
        color.g = mb6ev_After5Color[i].g;
        color.b = mb6ev_After5Color[i].b;

        step.r = (mb6ev_After5Color[i + 1].r - color.r) / 30;
        step.g = (mb6ev_After5Color[i + 1].g - color.g) / 30;
        step.b = (mb6ev_After5Color[i + 1].b - color.b) / 30;

        for (j = 0; j < 30; j++) {
            HuSprColorSet(mb6ev_After5GrpId[3], 0, color.r, color.g, color.b);
            color.r += step.r;
            color.g += step.g;
            color.b += step.b;
            HuPrcVSleep();
        }
        HuSprColorSet(mb6ev_After5GrpId[3], 0, mb6ev_After5Color[i + 1].r, mb6ev_After5Color[i + 1].g, mb6ev_After5Color[i + 1].b);
        HuPrcSleep(0xA);
    }

    omDelPrcObj(0);
}

// Process for the spinning effect model, advanced by the flag in its user data.
void MB6Ev_After5Effect(void) {
    s32 *state = HuPrcCurrentGet()->user_data;
    Object *model;
    f32 scale;
    f32 angle;
    f32 wait_angle_step;

    HuAudFXPlay(0x143);
    model = mb6ev_After5Model;
    MBModelDispFlagOn(model);

    angle = 0.0f;
    for (scale = 1.0f; scale < 18.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 1) {
        wait_angle_step = 20.0f;
        while (*state != 1) {
            HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += wait_angle_step;
            HuPrcVSleep();
        }
    }

    for (; scale < 40.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 2) {
        scale = 20.0f;
        while (*state != 2) {
            HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += scale;
            HuPrcVSleep();
        }
    }

    MBModelKill(model);
    omDelPrcObj(0);
}

// Wacky Watch: plays the animation and sets the "last five turns" state.
void MB6Ev_ItemAfter5(void) {
    s32 numSpr[4];
    f32 destPos[2];
    s32 iconX;
    s32 iconY;
    f32 startX;
    f32 startY;
    s32 effectState;
    Process *proc;
    f32 scale;
    f32 angle;
    s32 endX;
    s32 watchGrp;
    s32 watchSpr;
    void *vib;
    s32 shownF;
    s32 passedF;
    void *file;
    Object *effectMdl;
    s32 i;
    s32 j;
    GW_SYSTEM *system = &GwSystem;
    s32 showF;

    watchGrp = HuSprGrpCreate(1, 0);
    file = DataRead(D_8010197C_shared_board[18]);
    watchSpr = HuSprResRead(file);
    DataClose(file);
    HuSprResSet(watchGrp, 0, watchSpr, 0);
    HuSprPriSet(watchGrp, 0, 0x4776U);
    HuSprAttrSet(watchGrp, 0, 0x1000U);
    for (i = 0; i < 4; i++) {
        mb6ev_After5GrpId[i] = HuSprGrpCreate(1, 0);
        file = DataRead((i + 0x1BB) | 0x130000);
        numSpr[i] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(mb6ev_After5GrpId[i], 0, numSpr[i], 0);
        HuSprPriSet(mb6ev_After5GrpId[i], 0, 0x4780U);
        HuSprAttrSet(mb6ev_After5GrpId[i], 0, 0x980CU);
        HuSprAlphaSet(mb6ev_After5GrpId[i], 0, 0U);
        HuSprColorSet(mb6ev_After5GrpId[i], 0, 0xFF, 0xFF, 0);
    }
    effectMdl = MBModelCreate(0x46, NULL);
    mb6ev_After5Model = effectMdl;
    Hu3DModelAttrChange(effectMdl->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(effectMdl->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(effectMdl->omObj1->model[0]);
    Hu3DModelScaleSet(effectMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&effectMdl->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    MBModelTempAllocFree(effectMdl);
    MBModelDispOff(effectMdl);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000U);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusItemPosGet(system->current_player_index, MBItemSelNoGet(), &iconX, &iconY);
    HuSprPosSet(watchGrp, 0, iconX, iconY);
    destPos[0] = 160.0f;
    destPos[1] = 76.0f;
    HuAudFXPlay(0x145);
    MB6Ev_After5ItemMove(watchGrp, 0x1E, destPos);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    HuPrcSleep(0x1E);
    destPos[0] = 203.0f;
    destPos[1] = 44.0f;
    MB6Ev_After5ItemMove(watchGrp, 0xA, destPos);
    proc = omAddPrcObj(MB6Ev_After5LineShow, 0x4002U, 0, 0);
    proc->user_data = NULL;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    destPos[0] -= 76.0f;
    HuAudFXPlay(0x14D);
    MB6Ev_After5ItemMove(watchGrp, 0xA, destPos);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    proc = omAddPrcObj(MB6Ev_After5LineShow, 0x4002U, 0, 0);
    proc->user_data = (void *)1;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    destPos[1] += 64.0f;
    HuAudFXPlay(0x14D);
    MB6Ev_After5ItemMove(watchGrp, 0xA, destPos);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuAudFXPlay(0x14E);
    MBStatusSprPosGet(watchGrp, 0, &startX, &startY);
    for (angle = 0.0f, shownF = 0; angle < 90.0f; angle += 3.6f) {
        HuSprPosSet(watchGrp, 0, ((cosdf((2.0f * angle) + 270.0f) * 80.0f) + startX), (((1.0f - cosdf(angle)) * 90.0f) + startY));
        if (!(angle > 54.0f)) {
            passedF = 0;
        } else {
            passedF = 1;
        }
        showF = passedF != 0;
        if (showF && shownF == 0) {
            shownF = 1;
            proc = omAddPrcObj(MB6Ev_After5LineShow, 0x4002U, 0, 0);
            proc->user_data = (void *)2;
            HuPrcChildLink(HuPrcCurrentGet(), proc);
        }
        HuPrcVSleep();
    }

    endX = (s16)(s32)((cosdf(450.0f) * 80.0f) + startX);
    HuSprPosSet(watchGrp, 0, endX, (((1.0f - cosdf(90.0f)) * 90.0f) + startY));

    for (j = 255; j > 0; j -= 0x19, HuPrcVSleep()) {
        HuSprAlphaSet(watchGrp, 0, j);
    }

    HuSprGrpKill(watchGrp);
    HuSprKill(watchSpr);
    HuPrcChildWait();

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(mb6ev_After5GrpId[i], 0, 0x8000);
    }

    HuSprAttrReset(mb6ev_After5GrpId[3], 0, 0x8000U);
    HuSprAlphaSet(mb6ev_After5GrpId[3], 0, 0xFFU);
    HuSprPosSet(mb6ev_After5GrpId[3], 0, 0xA0, 0x78);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB6Ev_After5NumFade, 0x4002U, 0, 0));
    effectState = 0;
    omAddPrcObj(MB6Ev_After5Effect, 0x4002U, 0, 0)->user_data = &effectState;
    HuPrcChildWait();
    HuAudFXPlay(0x14F);
    vib = MBPlayerVibrateObjCreate(-1, 4, 5);

    for (i = 0; i <= 2880; i += 50) {
        scale = (sindf(i) / 2.0f) + 1.0f;
        HuSprScaleSet(mb6ev_After5GrpId[3], 0, scale, (sindf(i) / 3.0f) + 1.0f);
        if (i >= (2880 / 2 + 1)) {
            effectState = 1;
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x129);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateOut(0xB, 0x32);
    MBPlayerVibrateObjKill(vib);

    for (angle = 0.0f; WipeStatGet() != 0; angle += 0.1f) {
        HuSprScaleSet(mb6ev_After5GrpId[3], 0, angle, angle);
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    effectState = 2;
    for (i = 0; i < 4; i++) {
        HuSprGrpKill(mb6ev_After5GrpId[i]);
        HuSprKill(numSpr[i]);
    }

    WipeCreateIn(0xB, 0x5A);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBDlgResultWinExec(0x3A23);
    GwSystem.wackyWatchUsedState = 2;
}

// Shared junction logic: shows the choices for the space arrived from and moves the player.
void MB6Ev_BranchMain(SpaceTriple *masu, BranchPair *links, DecisionTreeNonLeafNode **trees) {
    GW_PLAYER *player;
    UnkEA790Struct *win;
    BranchLink *link;
    s32 fromMasu;
    s32 sel;
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s16 *choiceTbl;
    DecisionTreeNonLeafNode **tree;

    link = links[0];
    tree = trees;
    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB6_BranchHelpStart();
    player = MBPlayerGet(GwSystem.current_player_index);
    fromMasu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 2; col++) {
            if (masu[row][col] == fromMasu) {
                break;
            }
        }
        if (col == 2) {
            break;
        }
    }

    choiceTbl = masu[row];
    link += row * 2;
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, choiceTbl);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);

    if (MBPlayerComCheck(-1)) {
        count = MBComTreeExec(tree[row]);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, -2);
        }
        MBArrowSelMesgSend(win, -4);
    }

    sel = MBArrowSelWait(win);
    MBArrowSelKill(win);
    MB6_BranchHelpEnd();

    if (sel) {
        link++;
    }

    MBMoveNextMasuSet(-1, link->link, link->idx);
    switch (link->rev) {
        case 0:
            player->rev &= ~1;
            break;
        case 1:
            player->rev |= 1;
            break;
    }
}

// Removes one player's circling mushroom icon.
void MB6Ev_StatusMarkKill(s32 playerNo) {
    if (mb6ev_StatusMarkObj[playerNo] != NULL) {
        omDelObj(mb6ev_StatusMarkObj[playerNo]);
        mb6ev_StatusMarkObj[playerNo] = NULL;
    }
    if (mb6ev_StatusMarkModel[playerNo] != NULL) {
        MBModelKill(mb6ev_StatusMarkModel[playerNo]);
        mb6ev_StatusMarkModel[playerNo] = NULL;
    }
}

// Deletes the objects that move the mushroom icons.
void MB6_KinokoIconObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        omObjData *obj = mb6ev_StatusMarkObj[i];

        if (obj != NULL) {
            omDelObj(obj);
            mb6ev_StatusMarkObj[i] = NULL;
        }
    }
}

// Keeps a mushroom icon circling its player.
void MB6_KinokoIconUpdate(omObjData *obj) {
    s32 playerNo = obj->work[0];

    if (GwSystem.current_player_index == 4) {
        if (obj->work[2] == 0) {
            if (obj->work[1] != 0) {
                obj->work[1] -= 1;
                if (obj->work[1] != 0) {
                    return;
                }
                obj->work[2] = 1;
            } else {
                obj->work[1] = 40;
                return;
            }
        }
    }

    {
        GW_PLAYER *player = MBPlayerGet(playerNo);
        Object *model = mb6ev_StatusMarkModel[playerNo];

        HuVecCopy3F(&model->coords, &player->player_obj->coords);
        model->velocity.x = player->player_obj->velocity.x + 20.0f;
        HuVecCopy3F(&model->rot, &player->player_obj->rot);
        model->coords.x += sindf(obj->rot.x) * obj->trans.x;
        model->coords.z += cosdf(obj->rot.x) * obj->trans.x;
        obj->rot.x += 5.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
        if (obj->trans.x <= 5.0f) {
            obj->trans.x += 0.25f;
        }
        if (player->player_obj->flags & 8) {
            MBModelDispFlagOn(model);
        } else {
            MBModelDispOff(model);
        }
    }
}

// Creates or re-shows a player's mushroom icon of the given type.
void MB6Ev_StatusMarkModelCreate(s32 playerNo, s32 type) {
    GW_PLAYER *player = MBPlayerGet(playerNo);
    Object *obj;
    u8 modelId;

    if (mb6ev_StatusMarkModel[playerNo] == NULL) {
        switch (type) {
            case 0:
                modelId = 0x3F;
                break;
            case 1:
                modelId = 0x40;
                break;
            case 2:
                modelId = 0x41;
                break;
            default:
                modelId = 0x42;
                break;
        }

        obj = MBModelCreate(modelId, NULL);
        MBModelTempAllocFree(obj);
        mb6ev_StatusMarkModel[playerNo] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        MBModelDispFlagOn(mb6ev_StatusMarkModel[playerNo]);
    }
}

// Starts the circling movement for a player's icon.
void MB6_KinokoIconOrbitStart(s32 arg) {
    mb6ev_StatusMarkObj[arg] = omAddObj(0x3FFF, 0, 0, -1, MB6_KinokoIconUpdate);
    mb6ev_StatusMarkObj[arg]->work[0] = arg;
    mb6ev_StatusMarkObj[arg]->work[1] = 0;
    mb6ev_StatusMarkObj[arg]->work[2] = 0;
    mb6ev_StatusMarkObj[arg]->rot.x = (f32)MBRand(360.0f);
    mb6ev_StatusMarkObj[arg]->trans.x = 0;
}

// Recreates the icons from each player's status flags.
void MB6_KinokoIconInitAll(void) {
    s32 i;
    s32 type;

    for (i = 0; i < 4; i++) {
        mb6ev_StatusMarkObj[i] = NULL;
        mb6ev_StatusMarkModel[i] = NULL;
        type = -!(MBPlayerGet(i)->rev & 0x2);
        if (MBPlayerGet(i)->rev & 0x4) {
            type = 1;
        }
        if (MBPlayerGet(i)->rev & 0x20) {
            type = 2;
        }
        if (MBPlayerGet(i)->rev & 0x40) {
            type = 3;
        }
        if (type != -1) {
            MB6Ev_StatusMarkModelCreate(i, type);
            MB6_KinokoIconOrbitStart(i);
        }
    }
    func_800F8D54_shared_board(MB6_KinokoIconObjKillAll);
}

// At turn start, announces a pending poison mushroom effect and clears it.
void MB6Ev_NKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 *slowDiceFlags = &loc->slow_dice_flags;
    f32 scale;

    if ((((*slowDiceFlags >> loc->current_player_index) & 1))) {
        GWBoardFlagSet(0x10);
        *slowDiceFlags &= ~(1 << loc->current_player_index);
        if ((player->rev & 0x20) || ((player->rev & 8) && !(player->rev & 2))) {
            MBDlgWinExec(-1, 0x4219);
        } else {
            MBDlgWinExec(-1, 0x3A07);
        }

        if (player->rev & 2) {
            if (mb6ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb6ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB6Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 8) {
            if (mb6ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb6ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB6Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xD5;
    }
}

// If the player has status flag 8 (another slow dice effect), ends it with its message.
void MB6Ev_ItemKoopaNKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    s16 *slowDiceFlags = &loc->slow_dice_flags;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 8) {
        MBDiceBlockKill(loc->current_player_index);
        GWBoardFlagSet(0x10);
        *slowDiceFlags &= ~(1 << loc->current_player_index);
        MBDlgWinExec(-1, 0x4219);
        if (mb6ev_StatusMarkModel[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb6ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB6Ev_StatusMarkKill(loc->current_player_index);
        player->rev &= 0xD7;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Stops a controller rumble after one second.
void MB6_VibrateKillProc(void) {
    void *data;
    s32 i;

    i = 0x3C;
    data = HuPrcCurrentGet()->user_data;

    while (i != 0) {
        HuPrcVSleep();
        i--;
    }

    MBPlayerVibrateObjKill(data);
    omDelPrcObj(NULL);
}

// Poison Mushroom: gives a chosen player slow dice.
void MB6Ev_ItemNKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    UnkVibrateProcess *vib;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB6Ev_ChoiceGet(2, mb6_ComNKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    GwSystem.slow_dice_flags |= 1 << targetPlayer;
    player = MBPlayerGet(targetPlayer);

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB6Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 2;
    MB6Ev_StatusMarkModelCreate(targetPlayer, 0);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb6ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb6ev_StatusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    MB6_KinokoIconOrbitStart(targetPlayer);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    omAddPrcObj(MB6_VibrateKillProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (player->rev & 0x80) {
        MBDlgWinExec(-1, 0x3A09);
    }
    MBDlgWinExec(-1, 0x3A06);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        GWBoardFlagSet(0x10);
        MBDlgWinExec(-1, 0x3A07);
        for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
            HuVecCopyXYZ(&mb6ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&mb6ev_StatusMarkModel[targetPlayer]->scale, 0.0f, 0.0f, 0.0f);
        MB6Ev_StatusMarkKill(loc->current_player_index);
        MBDiceBlockKill(GwSystem.current_player_index);
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(GwSystem.current_player_index);
        HuPrcSleep(0xF);
        GwSystem.slow_dice_flags &= ~(1 << GwSystem.current_player_index);
        player->rev &= ~2;
    }
}

// At turn start, announces a pending reverse effect and clears it.
void MB6Ev_RKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x80) {
        if ((player->rev & 0x40) || ((player->rev & 0x10) && !(player->rev & 4))) {
            MBDlgWinExec(-1, 0x421C);
        } else {
            MBDlgWinExec(-1, 0x3A03);
        }
        if (player->rev & 4) {
            if (mb6ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb6ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB6Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 0x10) {
            if (mb6ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb6ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB6Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xAB;
    }
}

// If the player has status flag 0x10 (another reverse effect), ends it with its message.
void MB6Ev_ItemKoopaRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x10) {
        MBDiceBlockKill(loc->current_player_index);
        MBDlgWinExec(-1, 0x421C);
        if (mb6ev_StatusMarkModel[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb6ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB6Ev_StatusMarkKill(loc->current_player_index);
        player->rev &= 0xAF;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Reverse Mushroom: makes a chosen player walk backwards.
void MB6Ev_ItemRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;
    UnkVibrateProcess *vib;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB6Ev_ChoiceGet(2, mb6_ComRKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    player = MBPlayerGet(targetPlayer);
    player->rev |= 0x80;

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB6Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 4;
    MBPlayerVibrate(targetPlayer, 3);
    MB6Ev_StatusMarkModelCreate(targetPlayer, 1);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb6ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb6ev_StatusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    MB6_KinokoIconOrbitStart(targetPlayer);
    omAddPrcObj(MB6_VibrateKillProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (((previousPlayer == targetPlayer) && (MBDiceTypeGet(previousPlayer) == 3)) ||
        ((GwSystem.slow_dice_flags >> targetPlayer) & 1)) {
        MBDlgWinExec(-1, 0x3A05);
    }
    MBDlgWinExec(-1, 0x3A02);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        MB6Ev_RKinokoTurnStart();
    }
}

// Plunder Chest: takes a random item from a chosen player.
void MB6Ev_ItemRobBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Object *chest;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer = 0;
    s32 itemSlot;
    s32 i;
    f32 angle;
    u32 *motion;

    MB6Ev_ItemUseStart();
    chest = MBModelCreate(0x21, NULL);
    Hu3DModelScaleSet(chest->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&chest->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(chest->omObj1->model[0], 2, 1);
    chest->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (chest->velocity.x > 30.0f) {
        chest->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    if (targetPlayer != 0) {
        for (i = 0; i < 1081; i += 30) {
            angle = sindf((f32)i) / 2.0f + 1.0f;
            HuVecCopyXYZ(&chest->scale, angle, sindf((f32)i) / 2.0f + 1.0f,
                         sindf((f32)i) / 2.0f + 1.0f);
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x149);
    Hu3DMotionAttrChange(chest->omObj1->model[0], 1, 0);
    HuPrcSleep(20);

    for (i = 0; i < 4; i++) {
        if (GwSystem.current_player_index == i) {
            playerNames[i][0] = 1;
            choices[i] = 0;
        } else {
            playerNames[i][0] = 8;
            choices[i] = 1;
        }
        func_800E2260_shared_board(i, &playerNames[i][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB6Ev_ItemTargetChoiceGet(choices, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    if (GwPlayer[targetPlayer].itemNo[0] == -1) {
        MBPlayerMotionSet(-1, 3, 0);
        CharFXPlayPlayer(0x286, system->current_player_index);
        HuPrcSleep(60);
        func_800E2260_shared_board(targetPlayer, playerNames[0]);
        MBWinInsertOpen(0x3A0F, playerNames[0], 0, 0, 0, 0);
        MBWinWaitForPlayer(system->current_player_index);
        MBWinCloseKill();
        MBPlayerMotionShiftSet(-1, -1, 0, 10, 2);
        MBModelKill(chest);
        GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
        MBItemRemoveEmpty(system->current_player_index);
        return;
    }

    itemSlot = MBItemFindEmpty(targetPlayer);
    if (itemSlot == -1) {
        itemSlot = 3;
    }
    itemSlot = MBRand((f32)itemSlot);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] =
        GwPlayer[targetPlayer].itemNo[itemSlot];
    GwPlayer[targetPlayer].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(targetPlayer);
    MBPlayerVibrate((s16)targetPlayer, 3);
    if (MBItemSelNoGet() == itemSlot) {
        MBStatusItemTPLvlSet(targetPlayer, MBItemSelNoGet(), 0);
    }
    MBStatusItemSprKill(-1);
    MBStatusItemPosSet(system->current_player_index, MBItemSelNoGet(),
                       mb6ev_RobItemStartPos[system->current_player_index].x,
                       mb6ev_RobItemStartPos[system->current_player_index].y);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0x100);
    MBStatusItemTPLvlSet(targetPlayer, itemSlot, 0);
    MBStatusItemPriSet(system->current_player_index, MBItemSelNoGet(), 0x4786);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB6Ev_ItemMoveCreate(-1,
                                            mb6ev_RobItemStartPos[system->current_player_index].x,
                                            mb6ev_RobItemStartPos[system->current_player_index].y,
                                            mb6ev_RobItemEndPos[system->current_player_index].x,
                                            mb6ev_RobItemEndPos[system->current_player_index].y, 5));
    HuPrcChildWait();
    CharFXPlayPlayer(0x274, system->current_player_index);
    MBPlayerMotionLoad(system->current_player_index, 5, 0x31);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(50);
    MBPlayerMotionShiftSet(system->current_player_index, -1, 0, 10, 2);
    HuPrcSleep(11);
    motion = D_80101734_shared_board[0];
    for (i = 6; i != 0; i--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
    MBModelKill(chest);
    MBDlgWinInsertCreate(-1, 0x3A0D, GwPlayer[targetPlayer].chr + 0x1C00,
                         GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MB6Ev_ItemToStatus();
}

// Process that plays one explosion model, then removes it.
void MB6_BombBlast(void) {
    Object *obj = *(Object **)HuPrcCurrentGet()->user_data;

    Hu3DMotionAttrChange(obj->omObj1->model[0], 3, 0);
    MBModelMotionWait(obj);
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts that process for a model.
void MB6_BombBlastCreate(Object *model) {
    Process *proc = omAddPrcObj(MB6_BombBlast, 0, 0, 0x40);
    s32 *data = HuMemMemoryAlloc(proc->heap, 0x10);

    proc->user_data = data;
    *data = (s32)model;
}

// Bomb space: counts the bomb down. At zero, players on the listed spaces lose all their coins.
void MB6Ev_Bomb(void) {
    Vec camPos;
    Vec targetPos;
    Object *models[3];
    ModelIdTable animIds;
    void *data[4];
    s8 link;
    s8 index;
    s32 i;
    s32 j;
    s32 mask;
    s32 maxCoins;
    f32 scale;
    SpaceData *masu;
    GW_PLAYER *player;

    masu = MBMasuGet(0x94);
    player = MBPlayerGet(-1);
    animIds = mb6ev_BombBlastMdlTbl;
    MBBackDecodeSlow();
    if (GwSystem.boardData.halfWordBytes[1] == 1) {
        HuAudFXPlay(0x1BA);
    }
    HuVecCopy3F(&camPos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&camPos);
    HuVecCopy3F(&targetPos, &masu->coords);
    targetPos.z += 10.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&camPos, &targetPos, &camPos, 0x1E));
    HuPrcChildWait();
    HuPrcSleep(5);

    GwSystem.boardData.halfWordBytes[1]--;
    MB6_BombCountUpdate();
    if (GwSystem.boardData.halfWordBytes[1] != 0) {
        HuAudFXPlay(0x1B8);
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);

            for (j = 0; mb6ev_BombMasu[j] != -1; j++) {
                MBMasuLinkFind(mb6ev_BombMasu[j], &link, &index);
                if (player->clink == link && player->cidx == index) {
                    MBPlayerVibrate(i, 3);
                    break;
                }
            }
        }
    } else {
        HuAudFXPlay(0x1B9);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.0f));
        HuPrcChildWait();
    }
    HuPrcSleep(0x14);

    if (GwSystem.boardData.halfWordBytes[1] == 0) {
        mask = 0;
        MBStatusHideAll();
        D_800A12D8_main = 1;
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);

            for (j = 0; mb6ev_BombMasu[j] != -1; j++) {
                MBMasuLinkFind(mb6ev_BombMasu[j], &link, &index);
                if (player->clink == link && player->cidx == index) {
                    s32 bit = 1 << i;

                    mask |= bit;
                    data[i] = MBPlayerVibrateObjCreate(i, 4, 5);
                    break;
                }
            }
            if (mb6ev_BombMasu[j] == -1) {
                data[i] = MBPlayerVibrateObjCreate(i, 2, 5);
            }
        }
        HuAudFXPlay(0x1BB);
        for (i = 0; i < 3; i++) {
            scale = 25.0f;
            models[i] = MBModelFileCreate(animIds.entries[i], -1, 1.0f, 0, 0);
            Hu3DModelAttrChange(models[i]->omObj1->model[0], 0x180, 0);
            Hu3DModelTaskModeSet(models[i]->omObj1->model[0], 0x1800);
            Hu3DModelRemakeStatic(models[i]->omObj1->model[0]);
            MB6_BombBlastCreate(models[i]);
            MBModelTempAllocFree(models[i]);
            HuVecCopy3F(&models[i]->coords, &masu->coords);
            HuVecCopyXYZ(&models[i]->scale, scale, scale, scale);
            HuPrcSleep(0xC);
        }
        for (i = 0; i < 4; i++) {
            if ((mask & (1 << i)) != 0) {
                MBMotionSet(MBPlayerGet(i)->player_obj, 4, 2);
                CharFXPlayPlayer(0x286, i);
            }
        }
        HuPrcSleep(0x28);
        MBStatusShowAll();
        maxCoins = -1;
        D_800A12D8_main = 0;
        j = -1;
        for (i = 0; i < 4; i++) {
            MBPlayerVibrateObjKill(data[i]);
            if ((mask & (1 << i)) != 0 && maxCoins < GwPlayer[i].coin) {
                maxCoins = GwPlayer[i].coin;
                j = i;
            }
        }
        for (i = 0; i < 4; i++) {
            if ((mask & (1 << i)) != 0) {
                MBCoinChangeStatusCreate(i, -GwPlayer[i].coin);
                if (i == j) {
                    MBCoinTakeCreateSound(i, -GwPlayer[i].coin, 1);
                } else {
                    MBCoinTakeCreateSound(i, -GwPlayer[i].coin, 0);
                }
            }
        }
        HuPrcSleep(0x1E);
        GwSystem.boardData.halfWordBytes[1] = 5;
        MB6_BombCountUpdate();
    } else {
        MessageTable msgs;

        msgs = mb6ev_BombMesTbl;
        MBWinInsertOpen(0xF00, (char *)msgs.entries[GwSystem.boardData.halfWordBytes[1] - 1], 0, 0, 0, 0);
        MBWinTextWait(GwSystem.current_player_index);
        MBWinCloseKill();
    }

    if (MBKettouPlayerBitGet(0) == 0) {
        MBCameraFocusModeSet(3);
    } else {
        player = MBPlayerGet(-1);
        HuPrcChildLink(HuPrcCurrentGet(),
                       MBPlayerPosMoveCreate(&camPos, &player->player_obj->coords, &camPos, 0x14));
        HuPrcChildWait();
        MBCameraFocusModeSet(1);
    }
    MBBackDecodeFast();
}

// Switch space: flips the path switch and shows both ends changing.
void MB6Ev_PathSwitch(s32 masuId) {
    Vec cameraPos;
    s32 endMasu[2];
    s32 side;
    SpaceData *masu;
    GW_PLAYER *player;
    Process *process;
    Object *model;

    player = MBPlayerGet(-1);
    endMasu[0] = 0x75;
    endMasu[1] = 0x70;
    switch (masuId) {
        case 0x34:
        case 0x38:
            side = 0;
            break;
        default:
            side = 1;
            break;
    }

    masu = MBMasuGet(endMasu[side]);
    HuVecCopy3F(&cameraPos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&cameraPos);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBPlayerPosMoveCreate(&cameraPos, &masu->coords, &cameraPos, 0x1E));
    HuPrcChildWait();

    model = mb6_PathSwitchMdl[side];
    if (GwSystem.boardData.halfWordBytes[0] == side) {
        HuAudFXPlay(0x1BE);
        Hu3DMotionAttrChange(model->omObj1->model[0], 3, 4);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
    } else {
        HuAudFXPlay(0x1BF);
        Hu3DMotionAttrChange(model->omObj1->model[0], 7, 0);
        MBModelMotionWait(model);
    }

    WipeCreateOut(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    side ^= 1;
    masu = MBMasuGet(endMasu[side]);
    HuVecCopy3F(&cameraPos, &masu->coords);
    HuPrcSleep(2);
    WipeCreateIn(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    model = mb6_PathSwitchMdl[side];
    if (GwSystem.boardData.halfWordBytes[0] == side) {
        HuAudFXPlay(0x1BE);
        Hu3DMotionAttrChange(model->omObj1->model[0], 3, 4);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
    } else {
        HuAudFXPlay(0x1BF);
        Hu3DMotionAttrChange(model->omObj1->model[0], 7, 0);
        MBModelMotionWait(model);
    }

    MBDlgResultWinExec(0x1100);
    GwSystem.boardData.halfWordBytes[0] ^= 1;
    if (MBKettouPlayerBitGet(0) == 0) {
        MBCameraFocusModeSet(3);
    } else {
        WipeCreateOut(4, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        MBCameraFocusModeSet(1);
        HuPrcSleep(2);
        WipeCreateIn(4, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
    }
}

// The ? space event: the bomb on some spaces, the path switch on the others.
void MB6Ev_Hatena(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);

    HuPrcSleep(8);
    switch (masu) {
        case 1:
        case 4:
        case 6:
        case 8:
        case 0x37:
        case 0x4D:
            MB6Ev_Bomb();
            break;
        default:
            MB6Ev_PathSwitch(masu);
            break;
    }
    omDelPrcObj(0);
}

// Gives the listed spaces the space type currently drawn, leaving star spaces alone.
void MB6Ev_RandomMasuSet(void) {
    s32 i;

    for (i = 0; mb6ev_RandomMasu[i] != -1; i++) {
        if (MBMasuGet(mb6ev_RandomMasu[i])->space_type != 0xE) {
            MBMasuTypeSet(mb6ev_RandomMasu[i], mb6ev_RandomMasuTypeTbl[GwSystem.boardData.halfWordBytes[2]]);
        }
    }
    MBMasuTypeListCreate();
}

// Draws a new space type for those spaces, different from the last one.
void MB6Ev_RandomMasuPick(void) {
    s32 next;
    s32 prev;

    do {
        next = MBRand(10.0f);
        prev = GwSystem.boardData.halfWordBytes[2];
    } while (prev != -1 && mb6ev_RandomMasuTypeTbl[prev] == mb6ev_RandomMasuTypeTbl[next]);
    GwSystem.boardData.halfWordBytes[2] = next;
}

// Warp hole: the player drops in and comes out at the warp exit.
void MB6Ev_WarpHole(void) {
    MasuIdTable masuIds;
    Vec rotation;
    GW_PLAYER *player;
    SpaceData *masu;
    void *dialog;
    f32 scale;
    s32 playerIdx;
    s32 index;

    player = MBPlayerGet(-1);
    playerIdx = GwSystem.current_player_index;
    masuIds = mb6ev_WarpHoleDestMasu;
    MBDiceNumberKill(playerIdx);
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x84:
            index = 0;
            break;
        case 0x76:
            index = 1;
            break;
        case 0x85:
        default:
            index = 2;
            break;
    }
    masu = MBMasuGet(masuIds.entries[index]);
    MBVecDirGet(&player->player_obj->coords, &masu->coords, &player->player_obj->rot);
    MBPlayerMotionSet(-1, 2, 0);
    MBModelJumpSet(player->player_obj, 10.0f, -1.4f);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords,
                                                            &masu->coords,
                                                            &player->player_obj->coords, 10));
    HuPrcChildWait();
    player->player_obj->velocity.y = player->player_obj->velocity.z = 0.0f;
    MBPlayerMotionSet(-1, -1, 2);
    MBVecForwardSet(&rotation);
    HuPrcChildLink(HuPrcCurrentGet(),
                   MBVecTurnCreate(&player->player_obj->rot, &rotation,
                                                     &player->player_obj->rot, 10));
    HuAudFXPlay(0x1BC);
    dialog = MBPlayerVibrateObjCreate(-1, 2, 5);
    scale = 1.0f;
    player->stat |= 4;
    while (player->player_obj->velocity.x >= -3.0f) {
        player->player_obj->velocity.x -= 1.0f;
        HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
        scale -= 0.1f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuPrcVSleep();
    }
    scale = 0.0f;
    HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
    HuPrcChildWait();
    MBPlayerVibrateObjKill(dialog);
    WipeCreateOut(0, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuVecCopy3F(&player->player_obj->coords, &MBMasuGet(0x8B)->coords);
    HuPrcSleep(2);
    WipeCreateIn(0, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x1BC);
    while (player->player_obj->velocity.x <= 15.0f) {
        player->player_obj->velocity.x += 1.5f;
        HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
        scale += 0.08f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
    player->stat &= ~4;
    masu = MBMasuGet(0x8A);
    MBVecDirGet(&player->player_obj->coords, &masu->coords, &player->player_obj->rot);
    MBPlayerMotionSet(-1, 2, 0);
    MBModelJumpSet(player->player_obj, 10.0f, -1.5f);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords,
                                                            &masu->coords,
                                                            &player->player_obj->coords, 14));
    HuPrcChildWait();
    MBPlayerMotionSet(-1, -1, 2);
    MBVecForwardSet(&rotation);
    HuPrcChildLink(HuPrcCurrentGet(),
                   MBVecTurnCreate(&player->player_obj->rot, &rotation,
                                                     &player->player_obj->rot, 5));
    HuPrcChildWait();
    MBMoveMasuSet(-1, 1, 7);
    MBMoveBackMasuSet(-1, 1, 0);
    MBDiceNumberDisp(playerIdx);
    HuPrcSleep(10);
    MB6Ev_Branch17Rev();
}

// Entry point 4: loads the board for the opening star tour.
void MB6Ev_OpStarMapView(void) {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb6_OpScissorRect);
    MB6_ObjectSetup();
    MBStart(2);
    omAddPrcObj(MB6Ev_StarMapView, 0x1005, 0x1000, 0);
}

// Computer player: picks the best ranked rival to poison.
s32 MB6_ComNKinokoTargetGet(void) {
    s32 i;
    DecisionTreeNonLeafNode *data;
    GW_SYSTEM *loc = &GwSystem;

    data = mb6_ComNKinokoTargetTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    MBComTargetPlayerSet(loc->current_player_index);
    if (MBComTreeExec(mb6_ComNKinokoSelfTree) == 0) {
        return loc->current_player_index;
    }
    for (i = 0; i < 4; i++) {
        if (i != loc->current_player_index) {
            MBComTargetPlayerSet(i);
            if (MBComTreeExec(data) == 0) {
                return i;
            }
        }
    }
    MBRand(4.0f);
}

// Computer player: picks a rival (or itself) for the Reverse Mushroom.
s32 MB6_ComRKinokoTargetGet(void) {
    s32 i;
    DecisionTreeNonLeafNode *data1;
    DecisionTreeNonLeafNode *data2;
    GW_SYSTEM *loc = &GwSystem;

    data1 = mb6_ComRKinokoSelfTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    data2 = mb6_ComRKinokoTargetTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    MBComTargetPlayerSet(loc->current_player_index);
    if (MBComTreeExec(data1) == 0) {
        return loc->current_player_index;
    }
    for (i = 0; i < 4; i++) {
        if (i != loc->current_player_index) {
            MBComTargetPlayerSet(i);
            if (MBComTreeExec(data2) == 0) {
                return i;
            }
        }
    }
    MBRand(4.0f);
}

// Returns 1 if the player holds at least as many items as there are turns left.
s32 MB6_ComItemMustUseCheck(void) {
    s32 turnsLeft;
    s32 freeSlot;
    GW_SYSTEM *loc;
    loc = &GwSystem;

    turnsLeft = loc->total_turns - loc->current_turn + 1;

    freeSlot = MBItemFindEmpty(-1);
    if (freeSlot == -1) {
        freeSlot = 3;
    }

    return (freeSlot < turnsLeft) ? 0 : 1;
}

// Returns 0, by chance, if a rival holds a Plunder Chest or Barter Box, otherwise 1.
s32 MB6_ComThiefItemCheck(s32 basePct, s32 levelPct) {
    s32 result = 1;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 j;

        if (i == GwSystem.current_player_index) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (GwPlayer[i].itemNo[j] == ITEM_PLUNDER_CHEST || GwPlayer[i].itemNo[j] == ITEM_BARTER_BOX) {
                break;
            }
        }
        if (j < 3) {
            break;
        }
    }
    if (i < 4) {
        result &= -!MBRandCheck100((s8)(basePct + levelPct * GwPlayer[i].cpu_difficulty));
    }
    return result;
}

const ModelIdTable mb6ev_BombBlastMdlTbl = { { 0x000B0010, 0x000B0011, 0x000B001B } };

const MessageTable mb6ev_BombMesTbl = { { 0xF04, 0xF03, 0xF02, 0xF01 } };

const MasuIdTable mb6ev_WarpHoleDestMasu = { { 0x85, 0x78, 0x87 } };

// Computer player: chooses which item slot to use, or -1.
s32 MB6_ComItemDecide(void) {
    s32 curPlayer = MBPlayerTurnGet();
    GW_SYSTEM *loc = &GwSystem;
    s32 results[3];
    s32 item;
    s32 i;
    s32 j;
    s32 count;
    s32 best;
    s32 slot;

    if (GwSystem.cur_player_used_item & 1) {
        return -1;
    }
    for (slot = 0; slot < 3; slot++) {
        results[slot] = -1;
        item = GwPlayer[curPlayer].itemNo[slot];
        switch (item) {
            case ITEM_NONE:
                continue;
            case ITEM_SKELETON_KEY:
            case ITEM_BOO_REPELLENT:
            case ITEM_KOOPA_KARD:
                for (i = 0, count = 0; i < 3; i++) {
                    if (GwPlayer[curPlayer].itemNo[i] == item) {
                        count++;
                    }
                }
                if (count < 2) {
                    continue;
                }
                break;
            case ITEM_WACKY_WATCH:
                if (loc->total_turns == loc->current_turn) {
                    if (MBPlayerStealRankGet(loc->current_player_index) != 0) {
                        break;
                    }
                }
                if (loc->total_turns - loc->current_turn < 6) {
                    continue;
                }
                if (MBPlayerStealRankGet(loc->current_player_index) == 0) {
                    break;
                }
                continue;
            case ITEM_MUSHROOM:
            case ITEM_LUCKY_CHARM:
                if (MB6_ComItemMustUseCheck() != 0) {
                    break;
                }
                if (MBRandCheck100(80) == 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_PHONE:
                if (GwPlayer[curPlayer].coin == 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (i != curPlayer && GwPlayer[i].coin == 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    break;
                }
                if (MBRandCheck100(70) != 0 && MB6_ComItemMustUseCheck() == 0) {
                    continue;
                }
                break;
            case ITEM_GOLDEN_MUSHROOM:
                if (MB6_ComItemMustUseCheck() != 0) {
                    break;
                }
                if (MBComTreeExec(mb6_ComGoldKinokoTree) != 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_SUIT:
                if (MB6_ComItemMustUseCheck() != 0) {
                    break;
                }
                if (MBComTreeExec(mb6_ComKSuitTree) != 0) {
                    continue;
                }
                break;
            case ITEM_WARP_BLOCK:
                if (MBComTreeExec(mb6_ComWarpBlockTree) != 0) {
                    continue;
                }
                break;
            case ITEM_POISON_MUSHROOM:
                if (MBComTreeExec(mb6_ComNKinokoTree) == 0) {
                    s32 target = MB6_ComNKinokoTargetGet();

                    mb6_ComNKinokoTarget = target;
                    if ((GwSystem.slow_dice_flags >> target) & 1) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_REVERSE_MUSHROOM:
                if (MBComTreeExec(mb6_ComRKinokoTree) == 0) {
                    s32 target = MB6_ComRKinokoTargetGet();

                    mb6_ComRKinokoTarget = target;
                    if (GwPlayer[target].rev & 0x80) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_PLUNDER_CHEST:
                for (i = 0, best = 0, mb6_ComPlunderTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                if (best < D_80100FA8_shared_board[it]) {
                                    best = D_80100FA8_shared_board[it];
                                    mb6_ComPlunderTarget = i;
                                }
                            }
                        }
                    }
                }
                if (mb6_ComPlunderTarget == -1) {
                    continue;
                }
                if (best >= 4) {
                    break;
                }
                if (MBRandCheck100(5) == 0) {
                    continue;
                }
                break;
            case ITEM_BARTER_BOX:
                for (i = 0, best = 0; i < 3; i++) {
                    if (i != slot) {
                        s8 it = GwPlayer[loc->current_player_index].itemNo[i];

                        if (it != -1) {
                            best += D_80100FA8_shared_board[it];
                        }
                    }
                }
                for (i = 0, mb6_ComBarterTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        count = 0;
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                count += D_80100FA8_shared_board[it];
                            }
                        }
                        if (best < count) {
                            mb6_ComBarterTarget = i;
                            best = count;
                        }
                    }
                }
                if (mb6_ComBarterTarget == -1) {
                    continue;
                }
                break;
            case ITEM_BOO_BELL:
                if (MB6_ComThiefItemCheck(0x32, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_CELLULAR_SHOPPER:
                if (loc->total_turns == loc->current_turn) {
                    continue;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_MAGIC_LAMP:
                if (MB6_ComThiefItemCheck(0x3C, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 20) {
                    continue;
                }
                if (MBComTreeExec(mb6_ComMagicLampTree) != 0) {
                    continue;
                }
                break;
            case ITEM_DUEL_GLOVE:
                if (GwPlayer[curPlayer].coin < 10 && MB6_ComItemMustUseCheck() == 0) {
                    continue;
                }
                break;
            case ITEM_LUCKY_LAMP:
                if (MBComTreeExec(mb6_ComLuckyLampTree) != 0) {
                    continue;
                }
                break;
        }
        results[slot] = GwPlayer[curPlayer].itemNo[slot];
    }
    slot = 0;
    i = 0;
    for (j = 0; j < 3; j++) {
        item = results[j];
        if (item == -1) {
            continue;
        }
        if (loc->total_turns == loc->current_turn) {
            if (item == ITEM_WACKY_WATCH) {
                return j;
            }
        }
        if (slot < D_80100FF4_shared_board[results[j]]) {
            i = j;
            slot = D_80100FF4_shared_board[results[j]];
        }
    }
    if (slot == 0) {
        return -1;
    }
    return i;
}

// Computer player: chooses what to buy, as the number of menu presses plus one.
s32 MB6_ComShopItemCalc(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 found;
    s32 i;
    u32 flag = 1;

    for (i = 0; i < 16; i++) {
        u8 val = mb6_ComShopItemPrio[player->chr][i];

        found = MB6Ev_ShopItemIndexGet(val);
        if (found == -1) {
            continue;
        }
        if (D_80100F94_shared_board[val] + 20 > GwPlayer[loc->current_player_index].coin) {
            continue;
        }
        if (MBRandCheck100(mb6_ComShopItemOdds[player->chr][i]) != 0) {
            break;
        }
    }
    if (i == 16) {
        found = -1;
    }

    if (found != -1) {
        if (MB6Ev_ShopItemIndexGet(0xE) == found) {
            return found + 1;
        }
        if (MB6Ev_ShopItemIndexGet(0xB) == found && D_80100F94_shared_board[0xB] + 50 <= GwPlayer[loc->current_player_index].coin) {
            return found + 1;
        }
        if (MB6Ev_ShopItemIndexGet(0x4) == found && MBItemFind(loc->current_player_index, 0x4) != -1) {
            found = -1;
            flag = 0;
        }
    }

    if (MBComTreeExec(mb6_ComShopKeyTree[mb6ev_ShopSide]) == 0 && GwPlayer[loc->current_player_index].coin >= D_80100F94_shared_board[1]) {
        s32 route = MB6Ev_ShopItemIndexGet(1);

        if (route != -1) {
            return route + 1;
        }
    }
    if (found != -1) {
        return found + 1;
    }

    i = MBComTreeExec(mb6_ComShopExtraTree[mb6ev_ShopSide]);
    if (i == 0) {
        for (; i < 16; i++) {
            u8 val = mb6_ComShopItemPrio[player->chr][i];

            if (val == 4 && flag == 0) {
                continue;
            }
            found = MB6Ev_ShopItemIndexGet(val);
            if (found == -1) {
                continue;
            }
            if (D_80100F94_shared_board[val] > GwPlayer[loc->current_player_index].coin) {
                continue;
            }
            if (MBRandCheck100(mb6_ComShopItemOdds[player->chr][i]) != 0) {
                return found + 1;
            }
        }
    }

    found = MB6Ev_ShopItemIndexGet(0);
    if (found != -1) {
        return found + 1;
    }
    mb6_ComShopLeaveF = 1;
    return MB6_ShopItemNumGet() + 2;
}

// Computer player: answers the shop's first menu.
s32 MB6_ComShopEnterCalc(void) {
    if (mb6_ComShopLeaveF != 0) {
        mb6_ComShopLeaveF = 0;
        return 2;
    }
    return MBComTreeExec(mb6_ComShopEnterTree[mb6ev_ShopSide]) + 1;
}
