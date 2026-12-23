#include "common.h"
#include "ovl_81.h"

static void sMBDMusicFadeDownProc(void);

static void sMBDMusicFadeUpProc(void);

// Raise the music volume over time.
void sMBDMusicFadeUpProc(void) {
    f32 volume = 96.0f;

    HuAudSeqVolSet(0x60);

    while (volume < 127.0f) {
        HuPrcVSleep();
        volume += 1.9375f;
        if (volume >= 127.0f) {
            volume = 127.0f;
        }
        HuAudSeqVolSet(volume);
    }
    omDelPrcObj(NULL);
}

// Lower the music volume over time.
void sMBDMusicFadeDownProc(void) {
    f32 volume = 127.0f;

    HuAudSeqVolSet(0x7F);
    while (volume > 96.0f) {
        HuPrcVSleep();
        volume -= 1.9375f;
        if (volume <= 96.0f) {
            volume = 96.0f;
        }
        HuAudSeqVolSet(volume);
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
