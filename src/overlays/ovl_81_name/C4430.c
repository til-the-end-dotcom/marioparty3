#include "common.h"
#include "ovl_81.h"

static void sMBDMusicFadeDownProc(void);

static void sMBDMusicFadeUpProc(void);

// Raise the music volume over time.
void sMBDMusicFadeUpProc(void) {
    f32 var_f20 = 96.0f;

    HuAudSeqVolSet(0x60);

    while (var_f20 < 127.0f) {
        HuPrcVSleep();
        var_f20 += 1.9375f;
        if (var_f20 >= 127.0f) {
            var_f20 = 127.0f;
        }
        HuAudSeqVolSet(var_f20);
    }
    omDelPrcObj(NULL);
}

// Lower the music volume over time.
void sMBDMusicFadeDownProc(void) {
    f32 var_f20 = 127.0f;

    HuAudSeqVolSet(0x7F);
    while (var_f20 > 96.0f) {
        HuPrcVSleep();
        var_f20 -= 1.9375f;
        if (var_f20 <= 96.0f) {
            var_f20 = 96.0f;
        }
        HuAudSeqVolSet(var_f20);
    }
    omDelPrcObj(NULL);
}

// Start lowering the music volume.
void MBDMusicFadeDown(void) {
    omAddPrcObj(sMBDMusicFadeDownProc, 0xEFFF, 0, 0);
}

// Start raising the music volume.
void MBDMusicFadeUp(void) {
    omAddPrcObj(sMBDMusicFadeUpProc, 0xEFFF, 0, 0);
}
