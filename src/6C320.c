#include "common.h"

// Audio library start-up and shut-down (the N_AUDIO driver).

extern s32 D_800A2880_main;
extern void *D_800A2884_main;
void n_alSynNew(s32);
void n_alSynDelete(void);

// Set up the global audio driver, once.
void n_alInit(s32 arg0, s32 arg1) {
    if (D_800A2880_main == 0) {
        D_800A2880_main = arg0;
        if (D_800A2884_main == NULL) {
            D_800A2884_main = (void *)arg0;
            n_alSynNew(arg1);
        }
    }
}

// Shut the global audio driver down.
void n_alClose(void) {
    if (D_800A2880_main != 0) {
        n_alSynDelete();
        D_800A2880_main = 0;
        D_800A2884_main = NULL;
    }
}
