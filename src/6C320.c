#include "common.h"

// Audio library start-up and shut-down (the N_AUDIO driver).

extern s32 n_alGlobals;
extern void *n_syn;
void n_alSynNew(s32);
void n_alSynDelete(void);

// Set up the global audio driver, once.
void n_alInit(s32 driver, s32 config) {
    if (n_alGlobals == 0) {
        n_alGlobals = driver;
        if (n_syn == NULL) {
            n_syn = (void *)driver;
            n_alSynNew(config);
        }
    }
}

// Shut the global audio driver down.
void n_alClose(void) {
    if (n_alGlobals != 0) {
        n_alSynDelete();
        n_alGlobals = 0;
        n_syn = NULL;
    }
}
