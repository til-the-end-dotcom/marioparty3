#include "common.h"
#include "PR/sndp.h"

// Set a sound's voice priority.
void n_alSndpSetPriority(s16 id, u8 priority) {
    ALSoundState *sState = D_800A2884_main->sndp->sndState;

    sState[id].priority = priority;
}
